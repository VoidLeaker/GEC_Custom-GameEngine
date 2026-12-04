#include "Game.h"
#include <algorithm>
#include <cmath>
#include <SFML/Audio.hpp>

#include "../DebugTools/Collision/CollisionDebug.h"
#include "../GameData/SpritesRelated/AnimatedSetData.h"
#include "../Misc/ExternalHeaders.h"
#include "../Entities/Projectiles/BaseProjectiles.h"

namespace
{
	bool RegisterEnemyAnimation(const std::string& name, const std::string& filename, int frames, int frameWidth)
	{
		auto& gm = GraphicsManager::GetInstance();
		if (!gm.loadTexture(name, filename))
			return false;

		AnimatedSetData walkSet;
		walkSet.textureName = name;
		walkSet.numFrames = frames;
		walkSet.frameWidth = frameWidth;
		walkSet.frameHeight = 64;
		walkSet.frameSeconds = 0.10f;
		walkSet.isHorizontal = true;
		walkSet.isLoop = true;
		gm.addAnimationSet(name, walkSet);
		return true;
	}

	void DefineGUI(int fps, bool hitWall, bool collisionDebugEnabled, bool& paused, int playerHealth, int playerMaxHealth, float restartSeconds)
	{
		ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

		ImGui::Begin("GEC");
		ImGui::Text("Milestone 2 Testing");
		ImGui::Separator();
		ImGui::Text("Player Health: %d / %d", playerHealth, playerMaxHealth);
		const float healthRatio = playerMaxHealth > 0 ? static_cast<float>(playerHealth) / static_cast<float>(playerMaxHealth) : 0.f;
		ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(1.f - healthRatio, healthRatio, 0.2f, 1.f));
		ImGui::ProgressBar(healthRatio, ImVec2(-1.f, 0.f));
		ImGui::PopStyleColor();
		if (playerHealth <= 0)
		{
			ImGui::TextColored(ImVec4(1.f, 0.3f, 0.3f, 1.f), "YOU DIED - restarting in %.1f", restartSeconds);
		}
		ImGui::Separator();
		ImGui::Text("Stable FramePerSecond: %d", fps);

		if (ImGui::Button(paused ? "Resume (P)" : "Pause (P)"))
		{
			paused = !paused;
		}
		if (paused)
		{
			ImGui::SameLine();
			ImGui::TextColored(ImVec4(1.f, 0.8f, 0.2f, 1.f), "PAUSED");
		}

		if (collisionDebugEnabled && hitWall)
		{
			ImGui::TextColored(ImVec4(1.f, 0.3f, 0.3f, 1.f), "Wall hit: YES");
		}
		else if (collisionDebugEnabled)
		{
			ImGui::TextColored(ImVec4(0.3f, 1.f, 0.3f, 1.f), "Wall hit: NO");
		}

		ImGui::End();
	}
}

void Game::run()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "GEC Vampire Survivor");

	if (!ImGui::SFML::Init(window))
	{
		return;
	}

	sf::Clock uiDeltaClock;
	sf::Clock updateClock;

	int fpsCounter = 0;
	int lastKnownFps = 0;
	sf::Clock fpsClock;

	// Register enemy animations
	if (!RegisterEnemyAnimation("bluegolem_walk", "Assets/Textures/Monster/BlueGolem-Walk.png", 10, 90) ||
		!RegisterEnemyAnimation("bat_walk", "Assets/Textures/Monster/Bat-Run.png", 8, 64) ||
		!RegisterEnemyAnimation("yellow_skeleton_walk", "Assets/Textures/Monster/Yellow_SwordSkeleton_Walk.png", 10, 96) ||
		!RegisterEnemyAnimation("white_skeleton_walk", "Assets/Textures/Monster/White_SwordSkeleton_Walk.png", 10, 96) ||
		!RegisterEnemyAnimation("mushroom_run", "Assets/Textures/Monster/Mushroom-Run.png", 8, 80) ||
		!RegisterEnemyAnimation("orangegolem_walk", "Assets/Textures/Monster/OrangeGolem-Walk.png", 10, 90))
	{
		ImGui::SFML::Shutdown();
		return;
	}

	// Fireball projectile: 5 frames of 64x32 in a 320x32 sheet
	{
		auto& gm = GraphicsManager::GetInstance();
		if (!gm.loadTexture("fireball", "Assets/Textures/Projectiles/Proj_Fireball/FireballSpritesheet.png"))
		{
			ImGui::SFML::Shutdown();
			return;
		}
		AnimatedSetData fireballSet;
		fireballSet.textureName = "fireball";
		fireballSet.numFrames = 5;
		fireballSet.frameWidth = 64;
		fireballSet.frameHeight = 32;
		fireballSet.frameSeconds = 0.10f;
		fireballSet.isHorizontal = true;
		fireballSet.isLoop = true;
		gm.addAnimationSet("fireball", fireballSet);
	}

	// Fireball firing sound (a missing file just means no sound)
	sf::SoundBuffer fireballSoundBuffer;
	const bool hasFireballSound = fireballSoundBuffer.loadFromFile("Assets/Sounds/SFX/701804__perduuus__fireball.wav");
	std::vector<std::unique_ptr<sf::Sound>> activeSounds;

	constexpr float restartDelaySeconds = 3.f;
	bool restartRequested = true;
	while (restartRequested && window.isOpen())
	{
	restartRequested = false;
	float deathTimer = 0.f;

	Player player;

	// Auto-fired fireballs: aimed at the closest enemy, removed on hit / timeout / wall
	const CollisionsData fireballHitbox{ 34.f, 6.f, 20.f, 20.f, CollisionsData::Shape::Circle };
	constexpr float fireballCooldownSeconds = 1.0f;
	constexpr float fireballSpeed = 300.f;
	constexpr float fireballLifetimeSeconds = 2.0f;
	float fireballCooldown = 0.f;
	std::vector<std::unique_ptr<BaseProjectiles>> projectiles;

	// Set up enemies with their respective hitboxes (x, y, width, height)
	Enemy golem("bluegolem_walk", { 26.f, 24.f, 36.f, 40.f });
	Enemy bat("bat_walk", { 20.f, 24.f, 24.f, 24.f, CollisionsData::Shape::Circle });
	Enemy yellowSkeleton("yellow_skeleton_walk", { 38.f, 20.f, 20.f, 44.f });
	Enemy whiteSkeleton("white_skeleton_walk", { 38.f, 20.f, 20.f, 44.f });
	Enemy mushroom("mushroom_run", { 22.f, 30.f, 36.f, 36.f });
	Enemy orangeGolem("orangegolem_walk", { 26.f, 24.f, 36.f, 40.f });

	golem.setPosition({ 350.f, 300.f });
	bat.setPosition({ 500.f, 120.f });
	yellowSkeleton.setPosition({ 400.f, 100.f });
	whiteSkeleton.setPosition({ 140.f, 150.f });
	mushroom.setPosition({ 600.f, 400.f });
	orangeGolem.setPosition({ 200.f, 400.f });

	sf::Texture backgroundTexture;
	std::unique_ptr<sf::Sprite> backgroundSprite;
	const bool hasBackground = backgroundTexture.loadFromFile("Assets/Textures/Misc/PH_grass.png");
	if (hasBackground)
	{
		backgroundSprite = std::make_unique<sf::Sprite>(backgroundTexture);

		const sf::Vector2u textureSize = backgroundTexture.getSize();
		if (textureSize.x > 0 && textureSize.y > 0)
		{
			const sf::Vector2u windowSize = window.getSize();
			backgroundSprite->setScale(
				sf::Vector2f{
					static_cast<float>(windowSize.x) / static_cast<float>(textureSize.x),
					static_cast<float>(windowSize.y) / static_cast<float>(textureSize.y)
				});
		}
	}

	std::vector<CollisionsData> walls;
	walls.emplace_back(300.f, 200.f, 40.f, 200.f);
	player.setWalls(&walls);
	std::vector<Enemy*> enemies{ &golem, &orangeGolem, &mushroom, &bat, &yellowSkeleton, &whiteSkeleton };
	for (auto* enemy : enemies)
	{
		enemy->setWalls(&walls);
	}
	CollisionDebug collisionDebug;
	bool paused = false;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			ImGui::SFML::ProcessEvent(window, event.value());
			collisionDebug.handleEvent(event.value());

			if (const auto* key = event->getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::P)
				{
					paused = !paused;
				}
			}

			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
		}

		ImGui::SFML::Update(window, uiDeltaClock.restart());

		if (fpsClock.getElapsedTime().asSeconds() >= 1)
		{
			lastKnownFps = fpsCounter;
			fpsCounter = 0;
			fpsClock.reset();
		}
		fpsCounter++;

		DefineGUI(lastKnownFps, player.isHittingWall(), collisionDebug.isEnabled(), paused, player.getHealth(), player.getMaxHealth(), std::max(0.f, restartDelaySeconds - deathTimer));

		const sf::Time dt = updateClock.restart();
		const bool playerDead = player.getHealth() <= 0;

		if (playerDead)
		{
			deathTimer += dt.asSeconds();
			if (deathTimer >= restartDelaySeconds)
			{
				restartRequested = true;
				ImGui::SFML::Render(window);
				break;
			}
		}

		if (!paused && !playerDead)
		{
		INPUT_MAN.Update();

		std::vector<CollisionsData> enemyHitboxes;
		for (const auto* enemy : enemies)
		{
			enemyHitboxes.push_back(enemy->getCurrentHitbox());
		}
		player.update(dt.asSeconds(), enemyHitboxes);

		for (auto* enemy : enemies)
		{
			std::vector<CollisionsData> blockingHitboxes{ player.getCurrentHitbox() };
			for (const auto* other : enemies)
			{
				if (other != enemy)
					blockingHitboxes.push_back(other->getCurrentHitbox());
			}
			enemy->update(dt.asSeconds(), player.getPosition(), blockingHitboxes);
		}
		// Enemies damage the player on contact (hitboxes are padded because enemies block the player)
		for (const auto* enemy : enemies)
		{
			const CollisionsData h = enemy->getCurrentHitbox();
			const CollisionsData padded(h.m_posX - 2.f, h.m_posY - 2.f, h.m_width + 4.f, h.m_height + 4.f, h.m_shape);
			if (player.collidesWith(padded))
				player.takeDamage(enemy->getDamageAmount());
		}

		// Fire at the closest enemy whenever the cooldown has elapsed
		fireballCooldown = std::max(0.f, fireballCooldown - dt.asSeconds());
		if (fireballCooldown <= 0.f && !enemies.empty())
		{
			const CollisionsData ph = player.getCurrentHitbox();
			const float originX = ph.m_posX + ph.m_width * 0.5f;
			const float originY = ph.m_posY + ph.m_height * 0.5f;

			const Enemy* target = nullptr;
			float bestDistSq = 0.f;
			float dirX = 0.f;
			float dirY = 0.f;
			for (const auto* enemy : enemies)
			{
				const CollisionsData eh = enemy->getCurrentHitbox();
				const float dx = eh.m_posX + eh.m_width * 0.5f - originX;
				const float dy = eh.m_posY + eh.m_height * 0.5f - originY;
				const float distSq = dx * dx + dy * dy;
				if (target == nullptr || distSq < bestDistSq)
				{
					target = enemy;
					bestDistSq = distSq;
					dirX = dx;
					dirY = dy;
				}
			}

			const float length = std::sqrt(bestDistSq);
			if (length > 0.f)
			{
				auto fireball = std::make_unique<BaseProjectiles>("fireball", fireballHitbox);
				// Centre the fireball hitbox on the player's centre
				fireball->setPosition({ originX - (fireballHitbox.m_posX + fireballHitbox.m_width * 0.5f), originY - (fireballHitbox.m_posY + fireballHitbox.m_height * 0.5f) });
				fireball->setVelocity({ dirX / length * fireballSpeed, dirY / length * fireballSpeed });
				fireball->setLifetime(fireballLifetimeSeconds);
				projectiles.push_back(std::move(fireball));
				fireballCooldown = fireballCooldownSeconds;

				if (hasFireballSound)
				{
					std::erase_if(activeSounds, [](const std::unique_ptr<sf::Sound>& s) { return s->getStatus() == sf::Sound::Status::Stopped; });
					activeSounds.push_back(std::make_unique<sf::Sound>(fireballSoundBuffer));
					activeSounds.back()->setVolume(60.f);
					activeSounds.back()->play();
				}
			}
		}

		for (auto& projectile : projectiles)
		{
			projectile->update(dt.asSeconds());
		}

		// Projectiles only damage enemies (never the player) and are destroyed on contact, timeout or wall hit
		std::erase_if(projectiles, [&enemies, &walls](const std::unique_ptr<BaseProjectiles>& projectile)
		{
			if (!projectile->isAlive())
				return true;
			for (const auto& wall : walls)
			{
				if (projectile->collidesWith(wall))
					return true;
			}
			for (auto* enemy : enemies)
			{
				if (projectile->collidesWith(enemy->getCurrentHitbox()))
				{
					enemy->takeDamage(projectile->getDamageAmount());
					return true;
				}
			}
			return false;
		});

		// Remove dead enemies from the simulation and hide their sprites
		for (auto* enemy : enemies)
		{
			if (!enemy->isAlive())
				enemy->releaseSprite();
		}
		std::erase_if(enemies, [](const Enemy* enemy) { return !enemy->isAlive(); });

		GraphicsManager::GetInstance().update(dt.asSeconds());
		}

		window.clear();
		if (backgroundSprite)
		{
			window.draw(*backgroundSprite);
		}
		player.draw();
		bat.draw();
		golem.draw();
		mushroom.draw();
		whiteSkeleton.draw();
		yellowSkeleton.draw();

		GraphicsManager::GetInstance().draw(window);

		for (const auto& wall : walls)
		{
			sf::RectangleShape wallShape({ wall.m_width, wall.m_height });
			wallShape.setPosition({ wall.m_posX, wall.m_posY });
			wallShape.setFillColor(sf::Color(150, 150, 150));
			window.draw(wallShape);
		}

		// Draw hitboxes for debugging
		collisionDebug.draw(window, player.getCurrentHitbox(), sf::Color::Green);
		for (const auto* enemy : enemies)
		{
			collisionDebug.draw(window, enemy->getCurrentHitbox(), sf::Color::Red);
		}
		for (const auto& projectile : projectiles)
		{
			collisionDebug.draw(window, projectile->getCurrentHitbox(), sf::Color::Yellow);
		}
		for (const auto& wall : walls)
		{
			collisionDebug.draw(window, wall, sf::Color::Red);
		}

		ImGui::SFML::Render(window);
		window.display();
	}
	}

	ImGui::SFML::Shutdown();
}
