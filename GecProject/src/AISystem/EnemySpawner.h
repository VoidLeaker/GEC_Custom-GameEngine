#pragma once
#include <memory>
#include <random>
#include <vector>
#include "../Entities/Enemy/Enemy.h"
#include "../GameData/CollisionsData.h"

// Spawns enemies in waves on a cooldown. Each wave contains a random number of enemies
// (minBatch..maxBatch) and is never allowed to push the alive count above maxAlive.
// The spawner owns every enemy it creates; the game only keeps non-owning pointers.
class EnemySpawner
{
public:
	// Configuration for the spawner. All values have defaults.
	struct SpawnConfig
	{
		float cooldownSeconds = 3.f;
		int minBatch = 1;
		int maxBatch = 5;
		int maxAlive = 20;
		float areaWidth = 800.f;
		float areaHeight = 600.f;
		float edgeMargin = 40.f;
	};

	EnemySpawner() : EnemySpawner(SpawnConfig{}) {}
	explicit EnemySpawner(const SpawnConfig& config);

	// Ticks the cooldown. When it elapses, spawns a random batch and appends the new
	// (non-owning) pointers to 'enemies'.
	void update(float dtSeconds, std::vector<Enemy*>& enemies, const std::vector<CollisionsData>* walls);

	// Frees enemies that are no longer alive. Call after the game released their sprites
	// and removed them from its own pointer list.
	void removeDead();

	void reset();

private:
	std::unique_ptr<Enemy> createRandomEnemy();
	GraphicsManager::Vec2 randomEdgePosition();
	int randomInt(int minValue, int maxValue);

	SpawnConfig m_config;
	float m_timer = 0.f;
	std::mt19937 m_rng;
	std::vector<std::unique_ptr<Enemy>> m_owned;
};
