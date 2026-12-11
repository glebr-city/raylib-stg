//
// Created by n on 11/12/2026.
//

#ifndef RAYLIB_STG_BOSS4BOUNCINGSPAWNER_H
#define RAYLIB_STG_BOSS4BOUNCINGSPAWNER_H
#include "Boss4SmallBullet1.h"
#include "SimpleBullet1.h"

class Boss4BouncingSpawner : public SimpleBullet1
{
private:
    static constexpr float speed = 1;
    static constexpr float interpolationSpeed = 0.01f;
    bool hasDespawned = false;
    Vector2 movementVector{0, 0};
    Vector2 interpolatedMovementVector{0, 0};
    int stepsSinceBounce = 1000;
    std::shared_ptr<PoolingVector<Boss4SmallBullet1>> bullet1Pool;
    float currentRotation = 0;

    void checkBounce()
    {
        if (position.x < 0)
        {
            position.x = 0;
            movementVector.x *= -1;
            stepsSinceBounce = 0;
            SoundHandler::PlaySound(THUMP_2);
        } else if (position.x > 120)
        {
            position.x = 120;
            movementVector.x *= -1;
            stepsSinceBounce = 0;
            SoundHandler::PlaySound(THUMP_2);
        }
        if (position.y < 0)
        {
            position.y = 0;
            movementVector.y *= -1;
            stepsSinceBounce = 0;
            SoundHandler::PlaySound(THUMP_2);
        } else if (position.y > 180)
        {
            position.y = 180;
            movementVector.y *= -1;
            stepsSinceBounce = 0;
            SoundHandler::PlaySound(THUMP_2);
        }
    }
public:
    void spawn(Vector2 _position) override {
        throw std::runtime_error("Boss4Spawner should not be spawned like this!");
    }
    void spawn(const Vector2 _position, unsigned int _scoreValue) override {
        throw std::runtime_error("Boss4Spawner should not be spawned like this!");
    }
    void spawn(const Vector2 pos, const Vector2 dir, const Color col) override {
        throw std::runtime_error("Boss4Spawner should not be spawned like this!");
    }
    void spawn(const std::shared_ptr<PoolingVector<Boss4SmallBullet1>>& _bullet1Pool, const Vector2 pos, const Vector2 dir, const Color col) {
        hasDespawned = false;
        SimpleBullet1::spawn(pos, dir, col);
        movementVector = dir * speed;
        interpolatedMovementVector = movementVector;
        stepsSinceBounce = 1000;
        bullet1Pool = _bullet1Pool;
        currentRotation = RNGHandler::GetSeed() % 500 * 0.002f;
    }
    bool doPhysics() override {
        position = Vector2Add(position, movementVector);
        interpolatedMovementVector = Vector2MoveTowards(interpolatedMovementVector, movementVector, interpolationSpeed);
        if (CheckCollisionRoundBullet(position, radius, PlayerHandler::GetPlayer().get()->GetPosition(), PlayerHandler::GetPlayer().get()->GetFinalPos(), grazeValue)) {
            DamageHandler::hitPlayer();
            hasDespawned = true;
            return false;
        }
        checkBounce();
        if (stepsSinceBounce++ == 0 || stepsSinceBounce == 5)
        {
            for (int j = -1; j <= 1; j += 2) {
                for (int i = 0; i < 4; i++) {
                    const Vector2 shotDirection = Vector2Rotate(
                        {0, 1}, currentRotation + stepsSinceBounce * 0.05f);
                    const Color shotColour = {
                        static_cast<unsigned char>(255 - i * 10), static_cast<unsigned char>(130 - i * 15), 0,255};
                    bullet1Pool->spawn().spawn(1.3f, position, shotDirection, shotColour);
                    currentRotation += 0.45f;
                }
            }
        }

        if (position.x < -5 || position.x > 125 || position.y < -1000 || position.y > 182) {
            hasDespawned = true;
            return false;
        }
        return true;
    }
    [[nodiscard]] bool GetHasDespawned() const {
        return hasDespawned;
    }

    Vector2 GetMovementVector() const
    {
        return movementVector;
    }

    Vector2 GetInterpolatedMovementVector() const
    {
        return interpolatedMovementVector;
    }

};
#endif //RAYLIB_STG_BOSS4BOUNCINGSPAWNER_H