#include "SpawnEnemy.h"
#include <cmath>
#include "imgui.h"

void SpawnEnemy::drawGui(EnemySpawner& spawner, std::vector<Enemy*>& enemies)
{
	ImGui::Checkbox("Armed (left click in the world to spawn)", &m_armed);
	if (m_armed)
		ImGui::TextColored(ImVec4(1.f, 0.8f, 0.2f, 1.f), "ARMED - Esc / right click to disarm");

	ImGui::Text("Enemy type:");
	for (int i = 0; i < EnemySpawner::enemyTypeCount; ++i)
	{
		const auto type = static_cast<EnemySpawner::EnemyType>(i);
		const bool selected = type == m_selectedType;

		ImGui::PushID(i);
		if (selected)
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.55f, 0.9f, 1.f));
		if (ImGui::Button(EnemySpawner::getEnemyTypeName(type)))
			m_selectedType = type;
		if (selected)
			ImGui::PopStyleColor();
		ImGui::PopID();

		// Three buttons per row
		if ((i % 3) != 2 && i != EnemySpawner::enemyTypeCount - 1)
			ImGui::SameLine();
	}

	ImGui::SliderInt("Spawn count", &m_count, 1, 50);
	ImGui::Text("Selected: %s x%d", EnemySpawner::getEnemyTypeName(m_selectedType), m_count);
	ImGui::Text("Enemies alive: %d", static_cast<int>(enemies.size()));

	if (ImGui::Button("Clear all enemies"))
	{
		spawner.clearAll(enemies);
		m_status = "Cleared all enemies";
	}

	if (!m_status.empty())
		ImGui::TextUnformatted(m_status.c_str());
}

void SpawnEnemy::handleEvent(const sf::Event& event, const sf::RenderWindow& window, EnemySpawner& spawner,
	std::vector<Enemy*>& enemies, const std::vector<CollisionsData>& walls)
{
	if (!m_armed)
		return;

	if (const auto* key = event.getIf<sf::Event::KeyPressed>())
	{
		if (key->code == sf::Keyboard::Key::Escape)
			m_armed = false;
		return;
	}

	const auto* click = event.getIf<sf::Event::MouseButtonPressed>();
	if (!click)
		return;

	if (click->button == sf::Mouse::Button::Right)
	{
		m_armed = false;
		return;
	}

	if (click->button != sf::Mouse::Button::Left || ImGui::GetIO().WantCaptureMouse)
		return;

	const sf::Vector2f cursor = window.mapPixelToCoords(click->position);
	const sf::Vector2u windowSize = window.getSize();

	// Fan multiple enemies out in a grid centred on the cursor so they don't spawn stacked on each other
	constexpr float spacing = 48.f;
	const int columns = static_cast<int>(std::ceil(std::sqrt(static_cast<float>(m_count))));
	const float half = (static_cast<float>(columns) - 1.f) * 0.5f;

	int spawned = 0;
	for (int i = 0; i < m_count; ++i)
	{
		const GraphicsManager::Vec2 centre{
			cursor.x + (static_cast<float>(i % columns) - half) * spacing,
			cursor.y + (static_cast<float>(i / columns) - half) * spacing };

		if (centre.x < 0.f || centre.y < 0.f || centre.x > static_cast<float>(windowSize.x) || centre.y > static_cast<float>(windowSize.y))
			continue;

		if (spawner.spawnEnemyAt(m_selectedType, centre, enemies, &walls))
			++spawned;
	}

	m_status = "Spawned " + std::to_string(spawned) + "/" + std::to_string(m_count) + " " + EnemySpawner::getEnemyTypeName(m_selectedType);
	if (spawned < m_count)
		m_status += " (rest blocked by a wall or outside the map)";
}
