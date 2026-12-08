#include "BaseProjectiles.h"
#include <cmath>

BaseProjectiles::BaseProjectiles(const std::string& animation, const CollisionsData& hitbox)
	: Entity(0, hitbox)
{
	m_damage.amount = 25;
	createSprite(animation);
}

void BaseProjectiles::update(float dtSeconds)
{
	m_lifetimeSeconds -= dtSeconds;
	if (m_lifetimeSeconds <= 0.f)
	{
		destroy();
		return;
	}

	if (m_velocity.velocity.x != 0.f || m_velocity.velocity.y != 0.f)
	{
		m_angleRadians = std::atan2(m_velocity.velocity.y, m_velocity.velocity.x);
		setRotation(m_angleRadians * 180.f / 3.14159265f);
	}

	setPosition({ m_position.position.x + m_velocity.velocity.x * dtSeconds, m_position.position.y + m_velocity.velocity.y * dtSeconds });
}

CollisionsData BaseProjectiles::getHitbox(float x, float y) const
{
	const CollisionsData& h = m_hitbox.localHitbox;
	const float halfW = m_spriteWidth * 0.5f;
	const float halfH = m_spriteHeight * 0.5f;
	const float dx = h.m_posX + h.m_width * 0.5f - halfW;
	const float dy = h.m_posY + h.m_height * 0.5f - halfH;
	const float c = std::cos(m_angleRadians);
	const float s = std::sin(m_angleRadians);
	const float centerX = x + halfW + dx * c - dy * s;
	const float centerY = y + halfH + dx * s + dy * c;
	return CollisionsData(centerX - h.m_width * 0.5f, centerY - h.m_height * 0.5f, h.m_width, h.m_height, h.m_shape);
}
