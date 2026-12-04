//
// Created by g on 04/12/2026.
//

#ifndef RAYLIB_STG_BOSS4SPAWNER_H
#define RAYLIB_STG_BOSS4SPAWNER_H
#include "SimpleBullet1.h"

class Boss4Spawner : public SimpleBullet1 {
private:
    static constexpr float speed = 1;
    bool hasDespawned = false;
    Vector2 currentRotation{0, 1};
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
    void spawn(const Vector2 pos, const Vector2 dir, const Color col, const Vector2 startingRotation) {
        currentRotation = {0, 1};
        hasDespawned = false;
        currentRotation = startingRotation;
        SimpleBullet1::spawn(pos, dir, col);
    }
    bool doPhysics() override {
        position = Vector2Add(position, direction * speed);
        if (CheckCollisionRoundBullet(position, radius, PlayerHandler::GetPlayer().get()->GetPosition(), PlayerHandler::GetPlayer().get()->GetFinalPos(), grazeValue)) {
            DamageHandler::hitPlayer();
            hasDespawned = true;
            return false;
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
    Vector2 Rotate() {
        currentRotation = Vector2Rotate(currentRotation, 0.8);
        return currentRotation;
    }

};
#endif //RAYLIB_STG_BOSS4SPAWNER_H