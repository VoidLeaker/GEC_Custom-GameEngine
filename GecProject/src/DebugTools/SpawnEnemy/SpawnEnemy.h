#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "../../AISystem/EnemySpawner.h"
#include "../../Entities/Enemy/Enemy.h"
#include "../../GameData/CollisionsData.h"

// Debug tool: pick an enemy type and a count in ImGui, arm the tool, then left click in the world to spawn them
// at the cursor. The "armed" toggle prevents accidental spawns while the tool isn't being used.
class SpawnEnemy
{
public:
	// Draws the tool's widgets. Must be called between ImGui::Begin / ImGui::End.
	void drawGui(EnemySpawner& spawner, std::vector<Enemy*>& enemies);

	// Spawns the selected enemies at the cursor on a left click while armed (ignores clicks on ImGui windows).
	// Escape or right click disarms the tool.
	void handleEvent(const sf::Event& event, const sf::RenderWindow& window, EnemySpawner& spawner,
		std::vector<Enemy*>& enemies, const std::vector<CollisionsData>& walls);

	bool isArmed() const { return m_armed; }

private:
	bool m_armed = false;
	EnemySpawner::EnemyType m_selectedType = EnemySpawner::EnemyType::BlueGolem;
	int m_count = 1;
	std::string m_status;
};
