#include "EnemySpawner.h"
#include <algorithm>

EnemySpawner::EnemySpawner(const SpawnConfig& config)
	: m_config(config), m_rng(std::random_device{}())
{
}

int EnemySpawner::randomInt(int minValue, int maxValue)
{
	return std::uniform_int_distribution<int>(minValue, maxValue)(m_rng);
}

GraphicsManager::Vec2 EnemySpawner::randomEdgePosition()
{
	std::uniform_real_distribution<float> unit(0.f, 1.f);
	const float m = m_config.edgeMargin;
	const float w = m_config.areaWidth;
	const float h = m_config.areaHeight;

	switch (randomInt(0, 3))
	{
	case 0:  return { unit(m_rng) * w, m };
	case 1:  return { unit(m_rng) * w, h - m };
	case 2:  return { m, unit(m_rng) * h };
	default: return { w - m, unit(m_rng) * h };
	}
}

std::unique_ptr<Enemy> EnemySpawner::createRandomEnemy()
{
	std::unique_ptr<Enemy> enemy;
	switch (randomInt(0, 5))
	{
	case 0: enemy = std::make_unique<Enemy>("bluegolem_walk", CollisionsData{ 26.f, 24.f, 36.f, 40.f }); break;
	case 1: enemy = std::make_unique<Enemy>("bat_walk", CollisionsData{ 20.f, 24.f, 24.f, 24.f, CollisionsData::Shape::Circle }); break;
	case 2: enemy = std::make_unique<Enemy>("yellow_skeleton_walk", CollisionsData{ 38.f, 20.f, 20.f, 44.f }); break;
	case 3: enemy = std::make_unique<Enemy>("white_skeleton_walk", CollisionsData{ 38.f, 20.f, 20.f, 44.f }); break;
	case 4: enemy = std::make_unique<Enemy>("mushroom_run", CollisionsData{ 22.f, 30.f, 36.f, 36.f }); break;
	default: enemy = std::make_unique<Enemy>("orangegolem_walk", CollisionsData{ 26.f, 24.f, 36.f, 40.f }); break;
	}
	enemy->setPosition(randomEdgePosition());
	return enemy;
}

void EnemySpawner::update(float dtSeconds, std::vector<Enemy*>& enemies, const std::vector<CollisionsData>* walls)
{
	m_timer += dtSeconds;
	if (m_timer < m_config.cooldownSeconds)
		return;
	m_timer = 0.f;

	const int room = m_config.maxAlive - static_cast<int>(m_owned.size());
	if (room <= 0)
		return;

	const int batch = std::min(randomInt(m_config.minBatch, m_config.maxBatch), room);
	for (int i = 0; i < batch; ++i)
	{
		auto enemy = createRandomEnemy();
		enemy->setWalls(walls);
		enemies.push_back(enemy.get());
		m_owned.push_back(std::move(enemy));
	}
}

void EnemySpawner::removeDead()
{
	std::erase_if(m_owned, [](const std::unique_ptr<Enemy>& e) { return !e->isAlive(); });
}

void EnemySpawner::reset()
{
	m_owned.clear();
	m_timer = 0.f;
}
