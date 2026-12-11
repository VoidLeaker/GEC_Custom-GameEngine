#pragma once

enum class StatType
{
	Damage,
	Cooldown,
	Range,
	ProjectileCount,
	ProjectileSpeed,
	ProjectileSize,
};

enum class ModifierType
{
	Flat,
	Additive,
	Multiplicative,
};

// Represents a modifier to a stat. Can be flat, additive or multiplicative.
struct StatModifier
{
	StatType stat;
	ModifierType type;

	float value{ 0.f };
};