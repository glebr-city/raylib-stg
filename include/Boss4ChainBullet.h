//
// Created by n on 11/12/2026.
//

#ifndef RAYLIB_STG_BOSS4CHAINBULLET_H
#define RAYLIB_STG_BOSS4CHAINBULLET_H
#include "SimpleBullet2.h"

class Boss4ChainBullet : public SimpleBullet2
{
private:
    bool stepPassed = false;
    public:
    void spawn(const Vector2 _position) override
    {
        stepPassed = false;
        SimpleBullet::spawn(_position);
    }
    void spawn(const Vector2 _position, const unsigned int _scoreValue) override
    {
        stepPassed = false;
        Bullet::spawn(_position, _scoreValue);
    }
    void spawn(const Vector2 pos, const Vector2 dir, const Color col) override
    {
        stepPassed = false;
        SimpleBullet2::spawn(pos, dir, col);
    }
    bool doPhysics() override
    {
        if (stepPassed)
            return false;
        stepPassed = true;
        return SimpleBullet2::doPhysics();
    }

    int GetGrazeValue() override
    {
        return 1;
    }
};
#endif //RAYLIB_STG_BOSS4CHAINBULLET_H