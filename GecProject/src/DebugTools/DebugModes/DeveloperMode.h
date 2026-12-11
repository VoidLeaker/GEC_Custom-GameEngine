#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "../SpawnEnemy/SpawnEnemy.h"

// Developer tools: God Mode, enemy spawner and clear-all.
class DeveloperMode
{
public:
	void drawGui(EnemySpawner& spawner, std::vector<Enemy*>& enemies);

	void handleEvent(const sf::Event& event, const sf::RenderWindow& window, EnemySpawner& spawner,
		std::vector<Enemy*>& enemies, const std::vector<CollisionsData>& walls);

	bool isGodModeEnabled() const { return m_godMode; }

private:
	bool m_godMode = false;
	SpawnEnemy m_spawnEnemy;
};

