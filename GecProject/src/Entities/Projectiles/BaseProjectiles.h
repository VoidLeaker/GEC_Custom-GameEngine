#pragma once
#include "../src/Graphics/GraphicsManager.h"
#include "../src/GameData/CollisionsData.h"
#include "../Entity.h"
#include <string>

class BaseProjectiles : public Entity
{
public:
	BaseProjectiles(const std::string& animation, const CollisionsData& hitbox);
	~BaseProjectiles() override = default;

	void SetDamage(int damage) { m_damage.amount = damage; }
	void setVelocity(const GraphicsManager::Vec2& velocity) { m_velocity.velocity = velocity; }

	void setLifetime(float seconds) { m_lifetimeSeconds = seconds; }

	// Moves by velocity * dt and destroys itself once its lifetime has run out.
	void update(float dtSeconds);

	// Hitbox follows the sprite rotation (rotated around the sprite centre).
	CollisionsData getHitbox(float x, float y) const override;

private:
	// Sprite frame size, used as the rotation pivot (fireball: 64x32)
	float m_spriteWidth = 64.f;
	float m_spriteHeight = 32.f;
	float m_angleRadians = 0.f;
	float m_lifetimeSeconds = 3.f;
};

