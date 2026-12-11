#include "DeveloperMode.h"
#include "imgui.h"

void DeveloperMode::drawGui(EnemySpawner& spawner, std::vector<Enemy*>& enemies)
{
	ImGui::Checkbox("God Mode", &m_godMode);
	ImGui::Separator();
	m_spawnEnemy.drawGui(spawner, enemies);
}

void DeveloperMode::handleEvent(const sf::Event& event, const sf::RenderWindow& window, EnemySpawner& spawner,
	std::vector<Enemy*>& enemies, const std::vector<CollisionsData>& walls)
{
	m_spawnEnemy.handleEvent(event, window, spawner, enemies, walls);
}
