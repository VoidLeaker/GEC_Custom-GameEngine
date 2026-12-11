#pragma once

#include "../src/InputManager/InputListener/IReceiveInput.h"
#include "../src/Graphics/GraphicsManager.h"
#include "../src/GameData/CollisionsData.h"
#include "../Entity.h"
#include <string>
#include <vector>

// Player entity. Can be controlled by the player and has a sprite and hitbox.
// The player can move around and collide with walls and other entities.

class Player : public Entity, public IReceiveInput
{
public:
    Player();
    ~Player();

    void handleInput(InputAction action) override;

    void update(float dtSeconds, const std::vector<CollisionsData>& blockingHitboxes);

    // Ignores damage while the player is briefly invulnerable after a hit.
    bool takeDamage(int amount) override;

    // Debug: while enabled, all damage is ignored.
    void setInvincible(bool invincible) { m_invincible = invincible; }

private:
    float m_speed = 100.f;

    bool m_invincible = false;

    bool m_mouseHeld = false;

    float m_invulnerableSeconds = 0.f;

    std::string m_currentAnimation = "idle";
};