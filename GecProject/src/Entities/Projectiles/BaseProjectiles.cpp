#include "BaseProjectiles.h"

BaseProjectiles::BaseProjectiles(const std::string& animation, const CollisionsData& hitbox)
	: Entity(0, hitbox)
{
	m_damage.amount = 25;
	createSprite(animation);
}
