//
// Created by g on 04/12/2026.
//

#ifndef RAYLIB_STG_BOSS4SMALLBULLET1_H
#define RAYLIB_STG_BOSS4SMALLBULLET1_H
#include "SimpleBullet2.h"
#include "SimpleBullet2VariableSpeed.h"

class Boss4SmallBullet1 : public SimpleBullet2VariableSpeed {
    public:
    bool doPhysics() override
    {
        position = Vector2Add(position, direction * speed);
        if (CheckCollisionRoundBullet(position, radius, PlayerHandler::GetPlayer()->GetPosition(), PlayerHandler::GetPlayer()->GetFinalPos(), grazeValue)) {
            DamageHandler::hitPlayer();
            return false;
        }
        if (position.x < -6 || position.x > 126 || position.y < -100 || position.y > 186)
            return false;
        SpriteHandler::QueueMyAnimatedSprite({.i = sprite, .pos = position, .l = LAYER_BULLET_HIGH, .col = color});
        return true;
    }
};
#endif //RAYLIB_STG_BOSS4SMALLBULLET1_H