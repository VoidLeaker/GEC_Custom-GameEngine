#pragma once

// Weapon component for entities. Holds data related to the entity's weapon, such as damage, fire rate, range, and projectile speed.
struct WeaponComponent
{
	int weaponId{ 0 };
	int level{ 1 };
};

struct WeaponStatsComponent
{
	float damage{ 10.f };
	float cooldown{ 1.f };
	float range{ 100.f };

	int projectilecount{ 1 };

	float projectileSpeed{ 200.f };
	float projectileSize{ 1.f };
};

struct WeaponCooldownComponent
{
	float cooldownTimer{ 0.f };
};