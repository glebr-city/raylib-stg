//
// Created by n on 06/12/2026.
//

#ifndef RAYLIB_STG_BOSS4LASER_H
#define RAYLIB_STG_BOSS4LASER_H
#include "CheckPlayerCollision.h"
#include "Spawnable.h"

class Boss4Laser : public Spawnable
{
private:
    static constexpr Vector2 SPRITE_SIZE = {14, 180};
    static constexpr int STEP_FACTOR = 3;
    static constexpr int DEACTIVATION_STEP = 19 * STEP_FACTOR;
    static constexpr int DISAPPEARANCE_STEP = 23 * STEP_FACTOR;
    int stepsElapsed = 0;
    bool isActive = false;
    bool hasBeenGrazed = false;
    Rectangle collider{};
public:
    static constexpr int ACTIVATION_STEP = 16 * STEP_FACTOR;
private:
    virtual void checkLaserCollision()
    {
        if (isActive)
        {
            const float currentWidth = 2 + std::min(stepsElapsed - ACTIVATION_STEP, 12 * STEP_FACTOR)*0.5666667f;
            collider = {position.x - (currentWidth * 0.5f), position.y, currentWidth, 180};
            auto playerX = PlayerHandler::GetPlayer()->GetPosition().x;
            if (std::abs(playerX - position.x) <= grazeRadius)
            {
                if (!hasBeenGrazed)
                {
                    hasBeenGrazed = true;
                    DamageHandler::grazePlayer(20);
                }
                if (std::abs(playerX - position.x) <= currentWidth)
                    DamageHandler::hitPlayer();
            }
        }
    }
    public:
    void doPostStep() override
    {
        const float xOffset = stepsElapsed / STEP_FACTOR * SPRITE_SIZE.x;
        const Rectangle rect = {xOffset, 0, SPRITE_SIZE.x, SPRITE_SIZE.y};
        const SpriteParametres opts = {.i = BOSS_4_LASER, .pos = {position.x, 90}, .yOffset = 0, .l = LAYER_GROUNDED, .col = WHITE, .corner = false, .rect = rect};
        SpriteHandler::QueueMyStaticSprite(opts);
    }
    bool doPhysics() override
    {
        stepsElapsed++;
        if (stepsElapsed >= ACTIVATION_STEP && stepsElapsed < DEACTIVATION_STEP)
            isActive = true;
        else
            isActive = false;
        checkLaserCollision();
        return (stepsElapsed < DISAPPEARANCE_STEP);
    }
    void spawn(const Vector2 _position, const bool _silent = false)
    {
        if (!_silent)
            SoundHandler::PlaySound(LASER);
        stepsElapsed = 0;
        position = {_position.x, 0};
        collider = {position.x - 1, position.y, 2, 180};
        hasBeenGrazed = false;
    }

    void spawn(const Vector2 _position, unsigned int _scoreValue) override
    {
        spawn(_position);
    }
};
#endif //RAYLIB_STG_BOSS4LASER_H