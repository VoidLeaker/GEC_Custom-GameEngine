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

private:

};

