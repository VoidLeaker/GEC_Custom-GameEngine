#pragma once
#include <memory>
#include <random>
#include <vector>
#include "../Entities/Enemy/Enemy.h"
#include "../GameData/CollisionsData.h"

// Spawns enemies in waves on a cooldown. Each wave contains a random number of enemies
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

	enum class EnemyType { BlueGolem, Bat, YellowSkeleton, WhiteSkeleton, Mushroom, OrangeGolem, Count };
	static constexpr int enemyTypeCount = static_cast<int>(EnemyType::Count);
	static const char* getEnemyTypeName(EnemyType type);

	EnemySpawner() : EnemySpawner(SpawnConfig{}) {}
	explicit EnemySpawner(const SpawnConfig& config);

	void update(float dtSeconds, std::vector<Enemy*>& enemies, const std::vector<CollisionsData>* walls);
	void removeDead();

	// Spawns one enemy of the given type with its hitbox centred on 'hitboxCentre' (bypasses the wave cooldown and maxAlive).
	// Returns nullptr when the spot overlaps a wall.
	Enemy* spawnEnemyAt(EnemyType type, const GraphicsManager::Vec2& hitboxCentre, std::vector<Enemy*>& enemies, const std::vector<CollisionsData>* walls);

	void clearAll(std::vector<Enemy*>& enemies);

	void reset();

private:
	std::unique_ptr<Enemy> createEnemy(EnemyType type);
	std::unique_ptr<Enemy> createRandomEnemy();
	GraphicsManager::Vec2 randomEdgePosition();
	int randomInt(int minValue, int maxValue);

	SpawnConfig m_config;
	float m_timer = 0.f;
	std::mt19937 m_rng;
	std::vector<std::unique_ptr<Enemy>> m_owned;
};
