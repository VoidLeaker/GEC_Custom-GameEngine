#pragma once

struct ProjectileComponent
{
	int ownerEntityId{ -1 };

	float lifetimeSeconds{ 3.f };

	bool destroyOnHit{ true };
};