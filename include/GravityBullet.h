//
// Created by g on 08/12/2026.
//

#ifndef RAYLIB_STG_GRAVITYBULLET_H
#define RAYLIB_STG_GRAVITYBULLET_H
#include "Bullet.h"

class GravityBullet : public Bullet {
    static constexpr float radius = 1.5f;
    float speed = 1;
    Vector2 movementVector{};
    Color color{};
    int grazeValue = 15;
public:
    void spawn(const float _speed, const Vector2 pos, const Vector2 dir, const Color col)
    {
        hasBeenGrazed = false;
        speed = _speed;
        position = pos;
        movementVector = dir * speed;
        color = col;
        SetStartOfTickPos();
    };

    bool doPhysics() override
    {
        movementVector.y = std::min(movementVector.y + 0.01f, 1.0f);
        if (std::abs(movementVector.x) > 0.3f)
            movementVector.x = std::copysign(std::abs(movementVector.x) - 0.01f, movementVector.x);
        position = Vector2Add(position, movementVector);
        if (CheckCollisionRoundBullet(position, radius, PlayerHandler::GetPlayer()->GetPosition(), Player::GetFinalPos(), grazeValue)) {
            DamageHandler::hitPlayer();
            return false;
        }
        if (position.x < -6 || position.x > 126 || position.y < -1000 || position.y > 186)
            return false;
        return true;
    }

    void doPostStep() override {
        SpriteHandler::QueueMyAnimatedSprite({.i = SPINNING_OVAL_MONOCHROME, .pos = position, .l = LAYER_BULLET_LOW, .col = color});
    }
};
#endif //RAYLIB_STG_GRAVITYBULLET_H