//
// Created by n on 03/12/2026.
//

#ifndef RAYLIB_STG_BOSS4_H
#define RAYLIB_STG_BOSS4_H
#include "AcceleratingBullet1.h"
#include "Boss.h"
#include "Boss4Laser.h"
#include "Boss4SmallBullet1.h"
#include "Boss4Spawner.h"

class Boss4 : public Boss
{
public:
    typedef enum
    {
        PRE_FIGHT = 0,
        PHASE_1,
        PHASE_2,
        PHASE_3,
    } BOSS_4_PHASES;
private:
    BOSS_4_PHASES bossPhase = PRE_FIGHT;
    Color drawnColour = WHITE;
    unsigned int stepsElapsed = 0;
    static constexpr int phase1AttackDelay = 80;
    static constexpr int phase1AttackDelayMultiplier = 30;
    static constexpr int phase1AttacksBeforeSwitching = 5;
    static constexpr int phase1SwitchBackDelay = 60;
    static constexpr int phase2AttackDelay = 81;
    static constexpr int phase3LaserAttackDelay = 80;
    int currentPhase1SwitchBackDelay = phase1SwitchBackDelay;
    int currentPhase1AttacksBeforeSwitching = phase1AttacksBeforeSwitching;
    int currentPhase1AttackDelay = 40;
    int currentPhase2AttackDelay = 40;
    int currentPhase3LaserAttackDelay = phase3LaserAttackDelay;
    std::shared_ptr<PoolingVector<Boss4SmallBullet1>> bullet1Pool;
    std::shared_ptr<PoolingVector<RadialBullet1>> radialBulletPool;
    std::shared_ptr<PoolingVector<AcceleratingBullet1>> acceleratingBulletPool;
    std::shared_ptr<PoolingVector<Boss4Spawner>> spawnerPool;
    std::shared_ptr<PoolingVector<Boss4Laser>> laserPool;
    std::vector<Boss4Spawner*> spawnedSpawners;
    std::vector<int> spawnedSpawnerSteps;
    Vector2 phase3LaserSpawnPos{};

    Vector2 movementVector{};
    void initPhase(const BOSS_4_PHASES _newPhase) {
        stepsElapsed = -1;
        switch (_newPhase)
        {
        case PRE_FIGHT:
            break;
        case PHASE_1:
            position = {60, 30};
            break;
        case PHASE_2:
            movementVector = {1, std::copysignf(1.0f, 10 - position.y)};
            break;
        case PHASE_3:
            phase3LaserSpawnPos = {};
            break;
        }

    }
public:
    explicit Boss4(const int _health = 1)
    : Boss(500, {0, 0, 15, 8}, _health), phase3LaserSpawnPos{} {
        bullet1Pool = std::make_shared<PoolingVector<Boss4SmallBullet1>>(300);
        radialBulletPool = std::make_shared<PoolingVector<RadialBullet1>>(100);
        acceleratingBulletPool = std::make_shared<PoolingVector<AcceleratingBullet1>>(200);
        spawnerPool = std::make_shared<PoolingVector<Boss4Spawner>>(50);
        laserPool = std::make_shared<PoolingVector<Boss4Laser>>(50);
        GlobalPools::AddPools({bullet1Pool, radialBulletPool, acceleratingBulletPool, spawnerPool, laserPool});
    }

    void SetPhase(const BOSS_4_PHASES _newPhase)
    {
        bossPhase = _newPhase;
        initPhase(_newPhase);
    }
    void SetSpriteDamage(const uint_fast8_t _damage) {}

    bool doPhysics() override {
        stepsElapsed++;
        position += movementVector;
        collider.x = position.x - (collider.width / 2);
        collider.y = position.y - (collider.height / 2);
        switch (bossPhase) {
            case PRE_FIGHT:
                return true;
            case PHASE_1:
                if (currentPhase1AttacksBeforeSwitching > 2) {
                    movementVector = Vector2MoveTowards(movementVector, {}, 0.02f);
                    if (position.x > 120 || position.x < 0)
                        movementVector.x *= -1;
                    if (position.y > 30 || position.y < 0)
                        movementVector.y *= -1;
                }
                position = Vector2Clamp(position, {}, {120, 30});
                if (currentPhase1AttacksBeforeSwitching == 0) {
                    if (currentPhase1SwitchBackDelay < phase1SwitchBackDelay) {
                        if (--currentPhase1SwitchBackDelay == 0) {
                            currentPhase1AttacksBeforeSwitching = phase1AttacksBeforeSwitching;
                            currentPhase1SwitchBackDelay = phase1SwitchBackDelay;
                        }
                    } else {
                        if (position.x == 120 || position.x == 0)
                            currentPhase1SwitchBackDelay -= 1;
                        if (stepsElapsed % 10 == 0) {
                            const auto shotDirection = Vector2Normalize(
                                Vector2Subtract(PlayerHandler::GetPlayer()->GetPosition(), position));
                            SoundHandler::PlaySound(CLICK_1);
                            for (int i = 0; i < 3; i++) {
                                Color shotColour = {
                                    static_cast<unsigned char>(255 - i * 10), static_cast<unsigned char>(161 - i * 20),
                                    0, 255
                                };
                                bullet1Pool->spawn().spawn(1.5f + 0.25f * i, position, shotDirection, shotColour);
                                bullet1Pool->spawn().spawn(1.5f + 0.25f * i,
                                                           position + Vector2Rotate(shotDirection, 1.7079632679) * 20,
                                                           Vector2Rotate(shotDirection, 0.1f * i), shotColour);
                                bullet1Pool->spawn().spawn(1.5f + 0.25f * i,
                                                           position + Vector2Rotate(shotDirection, -1.7079632679) * 20,
                                                           Vector2Rotate(shotDirection, -0.1f * i), shotColour);

                                shotColour.g *= 0.7f;
                                bullet1Pool->spawn().spawn(1.5f + 0.25f * i,
                                                           position + Vector2Rotate(shotDirection, -0.7f) * 20,
                                                           Vector2Rotate(shotDirection, -0.7f), shotColour);
                                bullet1Pool->spawn().spawn(1.5f + 0.25f * i,
                                                           position + Vector2Rotate(shotDirection, 0.7f) * 20,
                                                           Vector2Rotate(shotDirection, 0.7f), shotColour);
                            }
                        }
                    }
                } else if (--currentPhase1AttackDelay <= 0) {
                    movementVector = Vector2Rotate({-1, 0}, RNGHandler::GetSeed() % 1024 * 0.00613592315154);
                    if (currentPhase1AttacksBeforeSwitching-- == 2) {
                        movementVector = {std::copysignf(2, position.x - 60), -1};
                    } else if (currentPhase1AttacksBeforeSwitching == 0) {
                        movementVector = {std::copysignf(1, 60 - position.x), -1};
                        position += movementVector;
                    } else {
                        SoundHandler::PlaySound(THUMP_1);
                        const auto shotDirection = Vector2Normalize(
                            Vector2Subtract(PlayerHandler::GetPlayer()->GetPosition(), position));
                        for (int j = -1; j <= 1; j += 2) {
                            float currentExtraRotation = 0;
                            for (int i = 0; i < 7; i++) {
                                const Vector2 shotDirection2 = Vector2Rotate(
                                    shotDirection, -j * 1.88495559215 + currentExtraRotation);
                                const Color shotColour = {
                                    static_cast<unsigned char>(255 - i * 10), static_cast<unsigned char>(130 - i * 20),
                                    0, 255
                                };
                                radialBulletPool->spawn().spawn((1 + 0.15f * i), j * (0.01f - i * 0.0005f), position,
                                                                shotDirection2, shotColour);
                                currentExtraRotation += j * 0.2f;
                            }
                        }

                        currentPhase1AttackDelay =
                                phase1AttackDelay + phase1AttackDelayMultiplier * (RNGHandler::GetSeed() % 2434 - 1217)
                                * 0.000410846343;
                        for (int i = 0; i < 4; i++) {
                            const Color shotColour = {
                                static_cast<unsigned char>(255 - i * 10), static_cast<unsigned char>(161 - i * 20), 0,
                                255
                            };
                            bullet1Pool->spawn().spawn(1.5f + 0.25f * i, position, shotDirection, shotColour);
                            bullet1Pool->spawn().spawn(1.5f + 0.25f * i, position,
                                                       Vector2Rotate(shotDirection, 0.1f * i), shotColour);
                            bullet1Pool->spawn().spawn(1.5f + 0.25f * i, position,
                                                       Vector2Rotate(shotDirection, -0.1f * i), shotColour);
                        }
                    }
                }
                break;
            case PHASE_2:
                if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets()) {
                    spawnedSpawners.clear();
                    spawnedSpawnerSteps.clear();
                }
                if (!spawnedSpawners.empty()) {
                    for (int i = 0; i < spawnedSpawners.size(); i++) {
                        auto& spawner = spawnedSpawners.at(i);
                        if (spawner->GetHasDespawned()) {
                            spawnedSpawners.erase(spawnedSpawners.begin() + i);
                            spawnedSpawnerSteps.erase(spawnedSpawnerSteps.begin() + i);
                            i--;
                            continue;
                        }
                        if (--spawnedSpawnerSteps.at(i) <= 0) {
                            Vector2 shotDirection = {-1, 0};
                            spawnedSpawnerSteps.at(i) = 40;
                            for (int i = 0; i < 3; i++) {
                                auto pos = spawner->GetPosition();
                                for (int j = -1; j <= 1; j++)
                                {
                                    bullet1Pool->spawn().spawn(1.1f, pos + shotDirection * j * 3, shotDirection, RED);
                                }
                                shotDirection = Vector2Rotate(shotDirection, 1.57079632679);
                            }
                        }
                    }
                }
                if (position.x < 0 || position.x > 120)
                    movementVector.x *= -1;
                position = Vector2Clamp(position, {0, 10}, {120, 30});
                if (--currentPhase2AttackDelay <= 0) {
                    auto& newSpawner = spawnerPool->spawn();
                    newSpawner.spawn(position, {0, 1}, YELLOW, {copysignf(1, position.x), 0});
                    spawnedSpawners.emplace_back(&newSpawner);
                    spawnedSpawnerSteps.emplace_back(RNGHandler::GetSeed()%63);
                    currentPhase2AttackDelay = phase2AttackDelay - RNGHandler::GetSeed() % 7;
                } else if (currentPhase2AttackDelay < 20 && currentPhase2AttackDelay % 4 == 0) {
                    SoundHandler::PlaySound(THUMP_1);
                    const auto shotDirection = Vector2Normalize(
                        Vector2Subtract(PlayerHandler::GetPlayer()->GetPosition(), position));
                    const auto stepThing = currentPhase2AttackDelay % 20;
                    const int movementDirection = std::copysign(1, movementVector.x);
                    for (int j = -1; j <= 1; j += 2) {
                        for (int i = 0; i < 8; i++) {
                            const Vector2 shotDirection2 = Vector2Rotate(
                                shotDirection, (i) * 0.423598775598 * -j - 0.05f * stepThing * movementDirection);
                            const Color shotColour = {
                                static_cast<unsigned char>(255 - i * 10), static_cast<unsigned char>(130 - i * 15), 0,255};
                            acceleratingBulletPool->spawn().spawn({position.x + movementDirection * (20 - stepThing), position.y}, shotDirection2, shotColour, 0.3f + 0.05f * stepThing);
                        }
                    }
                }
                break;
        case PHASE_3:
            if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets())
            {
                phase3LaserSpawnPos = {-1000, 0};
                currentPhase3LaserAttackDelay = 40;
            }
            if (--currentPhase3LaserAttackDelay == 0)
            {
                currentPhase3LaserAttackDelay = phase3LaserAttackDelay;
                if (RNGHandler::GetSeed() % 400 >= 300)
                {
                    phase3LaserSpawnPos.x = PlayerHandler::GetPlayer()->GetPosition().x;
                } else
                    phase3LaserSpawnPos.x = RNGHandler::GetSeed() % 122;
                laserPool->spawn().spawn(phase3LaserSpawnPos);
            } else if (currentPhase3LaserAttackDelay == phase3LaserAttackDelay - 14)
            {
                SoundHandler::PlaySound(LASER);
                for (int i = -1; i <= 1; i+=2)
                {
                    laserPool->spawn().spawn({phase3LaserSpawnPos.x + i * 6, phase3LaserSpawnPos.y}, true);
                }
            }  else if (currentPhase3LaserAttackDelay == phase3LaserAttackDelay - 28)
            {
                SoundHandler::PlaySound(LASER);
                for (int i = -1; i <= 1; i+=2)
                {
                    laserPool->spawn().spawn({phase3LaserSpawnPos.x + i * 12, phase3LaserSpawnPos.y}, true);
                }
            }
        }
        CheckPlayerCollision();
        if (checkPlayerBulletCollision())
            takeDamage();
        return true;
    }

    void doPostStep() override
    {
        drawnColour = WHITE;
        int yOffset = 2;
        if (movementVector.x < -0.2f)
            yOffset = 1;
        else if (movementVector.x > 0.2f)
            yOffset = 0;
        if (--currentFlashDuration > 0 && GlobalVariables::currentStep() % 61 > 45)
            drawnColour = RED;
        SpriteHandler::QueueMyAnimatedSprite({.i=BOSS_4_BASE, .pos=position, .yOffset=yOffset, .l = LAYER_ENEMY, .col = drawnColour});
    }

};
#endif //RAYLIB_STG_BOSS4_H