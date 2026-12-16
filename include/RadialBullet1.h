//
// Created by n on 05/11/2026.
//

#ifndef RAYLIB_STG_RADIALBULLET1_H
#define RAYLIB_STG_RADIALBULLET1_H
#include "SimpleBullet1VariableSpeed.h"

class RadialBullet1 : public SimpleBullet1VariableSpeed
{
    protected:
    float angularSpeed = 0;
    unsigned int stepsElapsed = 0;
    Vector2 pivotPosition{};
    float extraOffset = 0;
    bool hasDespawned = false;

    virtual bool checkOutOfBounds() {
        if (position.x < -10 || position.x > 130 || position.y < -100 || position.y > 190)
        {
            return true;
        }
        return false;
    }
    public:
    RadialBullet1() {
        grazeValue = 60;
    }
    virtual void spawn(const float _speed, const float _angularSpeed, const Vector2 pos, const Vector2 dir, const Color col, const float _extraOffset = 0)
    {
        SimpleBullet1VariableSpeed::spawn(_speed, pos, dir, col);
        stepsElapsed = 0;
        extraOffset = _extraOffset;
        angularSpeed = _angularSpeed;
        pivotPosition = pos;
        hasDespawned = false;
    }

    bool doPhysics() override
    {
        stepsElapsed++;
        direction = Vector2Rotate(direction, angularSpeed);
        position = pivotPosition + direction * speed * stepsElapsed + direction * extraOffset;
        if (CheckCollisionRoundBullet(position, radius, PlayerHandler::GetPlayer()->GetPosition(), Player::GetFinalPos(), grazeValue)) {
            DamageHandler::hitPlayer();
            hasDespawned = true;
            return false;
        }
        if (checkOutOfBounds())
        {
            hasDespawned = true;
            return false;
        }
        return true;
    }
    void SetPivotPosition(const Vector2 _newPos) {
        pivotPosition = _newPos;
    }
    [[nodiscard]] bool GetHasDespawned() const
    {
        return hasDespawned;
    }
};
#endif //RAYLIB_STG_RADIALBULLET1_H