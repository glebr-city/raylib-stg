//
// Created by n on 03/12/2026.
//

#ifndef RAYLIB_STG_BOSS4_H
#define RAYLIB_STG_BOSS4_H
#include "AcceleratingBullet1.h"
#include "Boss.h"
#include "Boss4BouncingSpawner.h"
#include "Boss4ChainBullet.h"
#include "Boss4Laser.h"
#include "Boss4RadialBullet.h"
#include "Boss4SmallBullet1.h"
#include "Boss4Spawner.h"
#include "GravityBullet.h"
#include "HomingBullet.h"
#include "HomingBulletHelper.h"

class Boss4 : public Boss
{
public:
    typedef enum
    {
        BOSS_3_CUTSCENE = 0,
        PRE_FIGHT,
        PHASE_1,
        PHASE_2,
        PHASE_3,
        PHASE_4,
        PHASE_5,
        PHASE_6,
        PHASE_DEFEAT,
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
    static constexpr int phase3LaserAttackDelay = 81;
    static constexpr int phase3DashDelay = 60;
    static constexpr int phase4TimeAtCentre = 240;
    static constexpr int phase4DiveFireRate = 20;
    static constexpr int phase4DiveDuration = 480;
    static constexpr int phase5ChainBulletInterval = 20;
    static constexpr int phase6RadialBulletSpawnDelay = 40;
    static constexpr int phase6HomingBulletFireRate = 130;
    static constexpr int phase6LaserFireRate = 120;
    float currentPhase4Rotation = 0;
    int currentPhase1SwitchBackDelay = phase1SwitchBackDelay;
    int currentPhase1AttacksBeforeSwitching = phase1AttacksBeforeSwitching;
    int currentPhase1AttackDelay = 40;
    int currentPhase2AttackDelay = 40;
    int currentPhase3LaserAttackDelay = phase3LaserAttackDelay;
    int currentPhase3DashDelay = 40;
    int currentPhase4TimeAtCentre = phase4TimeAtCentre;
    int currentPhase4DiveDuration = phase4DiveDuration;
    int currentPhase5TimeSpawningSpawners = 0;
    float phase5CurrentRadialBulletRotation = 0;
    int currentPhase6RadialBulletSpawnDelay = phase6RadialBulletSpawnDelay;
    int currentPhase6HomingBulletDelay = phase6HomingBulletFireRate;
    int currentPhase6LaserDelay = phase6HomingBulletFireRate;
    float currentPhase6Bullet1Rotation = 0;
    typedef enum {
        MOVING_TO_CENTRE,
        AT_CENTRE,
        MOVING_TO_DIVE,
        DIVING,
    }PHASE_4_STATES;
    PHASE_4_STATES currentPhase4State = MOVING_TO_CENTRE;
    typedef enum {
        MOVING_TO_SPAWN_SPAWNERS,
        SPAWNING_SPAWNERS,
        DEFAULT,
    }PHASE_5_STATES;
    PHASE_5_STATES currentPhase5State = MOVING_TO_SPAWN_SPAWNERS;
    std::shared_ptr<PoolingVector<Boss4SmallBullet1>> bullet1Pool;
    std::shared_ptr<PoolingVector<Boss4RadialBullet>> radialBulletPool;
    std::shared_ptr<PoolingVector<AcceleratingBullet1>> acceleratingBulletPool;
    std::shared_ptr<PoolingVector<Boss4Spawner>> spawnerPool;
    std::shared_ptr<PoolingVector<Boss4Laser>> laserPool;
    std::shared_ptr<PoolingVector<GravityBullet>> gravityBulletPool;
    std::shared_ptr<PoolingVector<HomingBullet>> homingBulletPool;
    std::vector<Boss4Spawner*> spawnedSpawners;
    std::vector<int> spawnedSpawnerSteps;
    Vector2 phase3LaserSpawnPos{};
    std::shared_ptr<PoolingVector<Boss4BouncingSpawner>> bouncingSpawnerPool;
    std::vector<Boss4BouncingSpawner*> spawnedBouncingSpawners;
    std::shared_ptr<PoolingVector<Boss4ChainBullet>> chainBulletPool;
    std::vector<Boss4RadialBullet*> phase6SpawnedRadialBullets;

    Vector2 movementVector{};
    void initPhase(const BOSS_4_PHASES _newPhase) {
        stepsElapsed = -1;
        Boss4RadialBullet* radialBullet;
        switch (_newPhase) {
        case BOSS_3_CUTSCENE:
            position = {-80, -20};
            break;
            case PRE_FIGHT:
                break;
            case PHASE_1:
                currentPhase1AttackDelay = 40;
                position = {60, 30};
                break;
            case PHASE_2:
                currentPhase2AttackDelay = 40;
                movementVector = {1, std::copysignf(1.0f, 10 - position.y)};
                break;
            case PHASE_3:
                currentPhase3LaserAttackDelay = phase3LaserAttackDelay;
                currentPhase3DashDelay = 40;
                phase3LaserSpawnPos = {};
                break;
            case PHASE_4:
                currentPhase4State = MOVING_TO_CENTRE;
                currentPhase4TimeAtCentre = phase4TimeAtCentre;
                currentPhase4Rotation = 0;
                currentPhase4DiveDuration = phase4DiveDuration;
                break;
            case PHASE_5:
                currentPhase5State = MOVING_TO_SPAWN_SPAWNERS;
                currentPhase5TimeSpawningSpawners = 0;
                movementVector = Vector2Normalize(Vector2Subtract({60, 10}, position));
                break;
            case PHASE_6:
                movementVector = {0.4f, 0.3f};
                currentPhase6RadialBulletSpawnDelay = phase6RadialBulletSpawnDelay;
                currentPhase6HomingBulletDelay = phase6HomingBulletFireRate;
                currentPhase6LaserDelay = phase6LaserFireRate;
                currentPhase6Bullet1Rotation = 0;
            //position = {60, 10};
                spawnPhase6WarningShot();
            currentPhase6RadialBulletSpawnDelay = phase6RadialBulletSpawnDelay;
                break;
        case PHASE_DEFEAT:
            movementVector = {0, 0};
            default:
                break;
        }
    }
    void spawnPhase6WarningShot() {
        for (int x=-1; x<=1; x += 2)
        {
            for (int y=-1; y<=1; y += 2)
            {
                const Vector2 dir = Vector2Normalize({static_cast<float>(x), static_cast<float>(y)});
                acceleratingBulletPool->spawn().spawn(position, dir, ORANGE, 1.5f);
                acceleratingBulletPool->spawn().spawn(position, Vector2Rotate(dir, -0.1f), ORANGE, 1.5f);
                acceleratingBulletPool->spawn().spawn(position, Vector2Rotate(dir, 0.1f), ORANGE, 1.5f);
            }
        }
    }

    void spawnPhase6RadialBullets() {
        for (int x=-1; x<=1; x += 2)
        {
            for (int y=-1; y<=1; y += 2)
            {
                const Vector2 dir = Vector2Normalize({static_cast<float>(x), static_cast<float>(y)});
                Boss4RadialBullet *radialBullet = &radialBulletPool->spawn();
                radialBullet->spawn(0, 0.02f, position, dir, RED, 40);
                phase6SpawnedRadialBullets.emplace_back(radialBullet);
                Boss4RadialBullet *radialBullet2 = &radialBulletPool->spawn();
                radialBullet2->spawn(0, 0.01f, position, dir, RED, 90);
                phase6SpawnedRadialBullets.emplace_back(radialBullet2);
            }
        }
    }

    void createChain(const Vector2 targetPos, const float interval, const Vector2 bouncerMovementVector = {}, unsigned char blueValue = 70) const
    {
        const Vector2 direction = Vector2Normalize(Vector2Subtract(targetPos, position));
        const float totalDistance = Vector2Distance(position, targetPos);
        const float distanceMidpoint = totalDistance * 0.5f;
        float distanceCovered = interval;
        Vector2 currentSpawnPos = position;
        while (distanceCovered < totalDistance) {
            const auto distanceFromMidpoint = std::abs(distanceCovered - distanceMidpoint);
            const Color bulletColour = {static_cast<unsigned char>(100 + distanceCovered * 0.7f), static_cast<unsigned char>(255 - distanceCovered * 0.7f), blueValue, 255};
            for (int sign = -1; sign <= 1; sign += 2)
            {
                auto tempSpawnPos = Vector2Add(currentSpawnPos, Vector2Normalize(Vector2Subtract(currentSpawnPos, bouncerMovementVector)) * std::max(0.0f, (110 - distanceFromMidpoint) * 0.2f) * sign);
                tempSpawnPos += direction * sign * 2;
                tempSpawnPos += direction * std::max(0.0f, 110 - distanceFromMidpoint) * 0.1f;
                chainBulletPool->spawn().spawn(tempSpawnPos, direction, bulletColour);
            }
            currentSpawnPos += direction * interval;
            distanceCovered += interval;
        };
    }
public:
    explicit Boss4(const int _health = 1)
    : Boss(500, {0, 0, 15, 8}, _health), phase3LaserSpawnPos{} {
        bullet1Pool = std::make_shared<PoolingVector<Boss4SmallBullet1>>(300);
        radialBulletPool = std::make_shared<PoolingVector<Boss4RadialBullet>>(100);
        acceleratingBulletPool = std::make_shared<PoolingVector<AcceleratingBullet1>>(200);
        spawnerPool = std::make_shared<PoolingVector<Boss4Spawner>>(50);
        laserPool = std::make_shared<PoolingVector<Boss4Laser>>(50);
        gravityBulletPool = std::make_shared<PoolingVector<GravityBullet>>(500);
        bouncingSpawnerPool = std::make_shared<PoolingVector<Boss4BouncingSpawner>>(10);
        chainBulletPool = std::make_shared<PoolingVector<Boss4ChainBullet>>(100);
        homingBulletPool = std::make_shared<PoolingVector<HomingBullet>>(100);
        GlobalPools::AddPools({bullet1Pool, radialBulletPool, acceleratingBulletPool, spawnerPool, laserPool, gravityBulletPool, bouncingSpawnerPool, chainBulletPool, homingBulletPool});
    }

    void SetPhase(const BOSS_4_PHASES _newPhase)
    {
        bossPhase = _newPhase;
        initPhase(_newPhase);
    }
    void SetSpriteDamage(const unsigned char _damage) {}

    bool doPhysics() override {
        stepsElapsed++;
        position += movementVector;
        collider.x = position.x - (collider.width / 2);
        collider.y = position.y - (collider.height / 2);
        switch (bossPhase) {
            float cutsceneDistance;
        case BOSS_3_CUTSCENE:
            cutsceneDistance = Vector2DistanceSqr(position, {60, 30});
            if (cutsceneDistance < 0.3f)
            {
                movementVector = {};
                position = {60, 30};
                break;
            }
            else
                movementVector = 0.2f * (Vector2Normalize(Vector2Subtract({60, 30}, position))) *
                    std::clamp(cutsceneDistance * 0.005f, 1.5f, 3.0f);
            return true;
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
                            for (int k = 0; k < 3; k++) {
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
                movementVector = Vector2MoveTowards(movementVector, {}, 0.02f);
                if (position.x > 120 || position.x < 0)
                    movementVector.x *= -1;
                if (position.y > 30 || position.y < 0)
                    movementVector.y *= -1;
                position = Vector2Clamp(position + movementVector, {0, 0}, {120, 30});
                if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets())
                {
                    phase3LaserSpawnPos = {-1000, 0};
                    currentPhase3LaserAttackDelay = 40;
                }
                if (--currentPhase3DashDelay == 0) {
                    movementVector = Vector2Rotate({-1, 0}, RNGHandler::GetSeed() % 1024 * 0.00613592315154);
                    if (signbit(movementVector.x) == signbit(position.x - 60) && RNGHandler::GetSeed() % 1024 < 500)
                        movementVector.x *= -1;
                    currentPhase3DashDelay = phase3DashDelay;
                } else if (currentPhase3DashDelay > phase3DashDelay - 30 && currentPhase3DashDelay < phase3DashDelay - 20) {
                    if (currentPhase3DashDelay % 2 == 0)
                        bullet1Pool->spawn().spawn(1.1f, {position.x + RNGHandler::GetSeed() % 51 - 25, position.y + RNGHandler::GetSeed() % 31 - 60 + currentPhase3DashDelay}, {0, 1}, ORANGE);
                    else
                        bullet1Pool->spawn().spawn(0.8f, {position.x + RNGHandler::GetSeed() % 51 - 25, position.y + RNGHandler::GetSeed() % 31 - 60 + currentPhase3DashDelay}, {0, 1}, { 200, 121, 0, 255 } );
                }
                if (--currentPhase3LaserAttackDelay == 0)
                {
                    currentPhase3LaserAttackDelay = phase3LaserAttackDelay;
                    if (RNGHandler::GetSeed() % 400 >= 300)
                    {
                        phase3LaserSpawnPos.x = PlayerHandler::GetPlayer()->GetPosition().x;
                    } else
                        phase3LaserSpawnPos.x = RNGHandler::GetSeed() % 1201 * 0.1f;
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
                break;
            case PHASE_4:
                if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets()) {
                    currentPhase4State = MOVING_TO_CENTRE;
                    currentPhase4TimeAtCentre = phase4TimeAtCentre;
                    currentPhase4DiveDuration = phase4DiveDuration;
                }
                float distanceFromCentreSquared;
                switch (currentPhase4State)
                {
                    case MOVING_TO_CENTRE:
                        distanceFromCentreSquared = Vector2DistanceSqr(position, {60, 90});
                        if (distanceFromCentreSquared < 0.3f)
                        {
                            movementVector = {};
                            position = {60, 90};
                            currentPhase4State = AT_CENTRE;
                            currentPhase4TimeAtCentre = phase4TimeAtCentre;
                            break;
                        }
                        else
                            movementVector = 0.3f * (Vector2Normalize(Vector2Subtract({60, 90}, position))) *
                                std::clamp(distanceFromCentreSquared * 0.005f, 1.5f, 4.0f);
                        break;
                    case AT_CENTRE:
                        SpriteHandler::QueueMyAnimatedSprite({ENEMY_1_4_ORB, position, 0, LAYER_BULLET_LOW});
                        if (--currentPhase4TimeAtCentre <= 0)
                        {
                            currentPhase4State = MOVING_TO_DIVE;
                            break;
                        }
                        if (currentPhase4TimeAtCentre % 7 == 0)
                        {
                            SoundHandler::PlaySound(CLICK_1);
                        }
                        if (phase4TimeAtCentre - currentPhase4TimeAtCentre < 190 && currentPhase4TimeAtCentre % 30 == 0)
                        {
                            const auto shotDirection = Vector2Normalize(
                                Vector2Subtract(PlayerHandler::GetPlayer()->GetPosition(), position));
                            for (int j = -1; j <= 1; j += 2)
                            {
                                for (int i = 0; i < 4; i++)
                                {
                                    const Vector2 shotDirection2 = Vector2Rotate(
                                        shotDirection, (i) * 0.6 * -j - 0.05f * currentPhase4TimeAtCentre);
                                    const Color shotColour = {
                                        100, static_cast<unsigned char>(130 - i * 15),
                                        static_cast<unsigned char>(255 - i * 10), 255
                                    };
                                    acceleratingBulletPool->spawn().spawn(position, shotDirection2, shotColour, 0.15f);
                                }
                            }
                        }

                        currentPhase4Rotation += 0.13f;
                        if (currentPhase4Rotation > 0.7)
                            currentPhase4Rotation -= 0.7;
                        if (currentPhase4TimeAtCentre % 5 != 0)
                        {
                            gravityBulletPool->spawn().spawn(
                                1.2f + (phase4TimeAtCentre - currentPhase4TimeAtCentre) * 0.0017f, position,
                                Vector2Rotate(
                                    {0, -1},
                                    -0.35f + currentPhase4Rotation + (RNGHandler::GetSeed() % 200 - 100) * 0.0005f), BLUE);
                            gravityBulletPool->spawn().spawn(2 + (phase4TimeAtCentre - currentPhase4TimeAtCentre) * 0.0023f,
                                                             position,
                                                             Vector2Rotate(
                                                                 {0, -1},
                                                                 -0.175f + (0.5f * currentPhase4Rotation + (
                                                                     RNGHandler::GetSeed() % 200 - 100) * 0.0005f)), BLUE);
                        }
                        break;
                    case MOVING_TO_DIVE:
                        movementVector = 0.01f * Vector2Rotate({0.3f, 0.95394f},
                                                               static_cast<float>(RNGHandler::GetSeed() % 1024) *
                                                               0.000595117188f);
                        currentPhase4State = DIVING;
                    case DIVING:
                        if (--currentPhase4DiveDuration % phase4DiveFireRate == 0)
                        {
                            SoundHandler::PlaySound(THUMP_2);
                            for (int i = -1; i <= 1; i += 2)
                            {
                                for (int j = 0; j < 4; j++)
                                {
                                    bullet1Pool->spawn().spawn(0.3f + j * 0.05f, position, {static_cast<float>(i), 0}, {
                                                                   static_cast<unsigned char>(253 - j * 20),
                                                                   static_cast<unsigned char>(249 - j * 20), 0, 255
                                                               });
                                }
                            }
                        }
                        if (currentPhase4DiveDuration <= 0 && position.y < 30)
                        {
                            currentPhase4DiveDuration = phase4DiveDuration;
                            currentPhase4State = MOVING_TO_CENTRE;
                        }
                        if (Vector2LengthSqr(movementVector) < 2.5f)
                        {
                            movementVector = Vector2Add(Vector2Normalize(movementVector) * 0.02f, movementVector);
                            movementVector.x = std::copysign(std::min(std::abs(movementVector.x), 0.5f), movementVector.x);
                        }
                        if (position.x > 128)
                        {
                            position.x = -7;
                            position.y = -7;
                        }
                        else if (position.x < -8)
                        {
                            position.x = 127;
                            position.y = -7;
                        }
                        if (position.y > 188)
                        {
                            if (position.x < 10)
                                position.x = 127;
                            else if (position.x > 110)
                                position.x = -7;
                            position.y = -7;
                        }
                        else if (position.y < -8)
                        {
                            if (position.x < 13)
                                position.x = 127;
                            else if (position.x > 107)
                                position.x = -7;
                            position.y = 187;
                        }
                        break;
                }
                break;
            case PHASE_5:
                //Fire bullets at the top of the screen.
                if (stepsElapsed % 10 == 0)
                {
                    Vector2 tempPos = Vector2Add(position, {0, sin(stepsElapsed * 0.03f) * 10});
                    for (int i = -1; i <= 2; i += 2)
                    {
                        acceleratingBulletPool->spawn().spawn(tempPos, {static_cast<float>(i), 0}, ORANGE, 1);
                    }
                }
                phase5CurrentRadialBulletRotation += 0.01f;
                if (phase5CurrentRadialBulletRotation > PI)
                {
                    phase5CurrentRadialBulletRotation -= PI;
                }
                Boss4BouncingSpawner* newBouncer;
                Vector2 bouncerShotDirection;
                if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets())
                {
                    currentPhase5TimeSpawningSpawners = 0;
                    currentPhase5State = MOVING_TO_SPAWN_SPAWNERS;
                    spawnedBouncingSpawners.clear();
                    break;
                }
                for (int i=0; i < spawnedBouncingSpawners.size(); i++)
                {
                    const auto bouncer = spawnedBouncingSpawners.at(i);
                    if (bouncer->GetHasDespawned())
                    {
                        spawnedBouncingSpawners.erase(spawnedBouncingSpawners.begin() + i);
                        i--;
                        continue;
                    }
                    Vector2 bouncerPos = bouncer->GetPosition();
                    Vector2 direction = Vector2Normalize(Vector2Subtract(bouncerPos, position));
                    float totalDistance = Vector2Distance(position, bouncerPos);
                    createChain(bouncerPos, phase5ChainBulletInterval);
                    for (int extraBullet = 0; extraBullet < 2; extraBullet++) {
                        for (int sign = -1; sign <= 1; sign += 2)
                        {
                            Vector2 radialBulletDirection = Vector2Rotate(direction, sign * phase5CurrentRadialBulletRotation + extraBullet * 0.02f);
                            for (int j=0; j < 3; j++)
                            {
                                Vector2 radialBulletPosition = bouncerPos - radialBulletDirection * j * 15;
                                chainBulletPool->spawn().spawn(radialBulletPosition, direction, RED);
                                radialBulletPosition = bouncerPos + radialBulletDirection * j * 15;
                                chainBulletPool->spawn().spawn(radialBulletPosition, direction, RED);
                            }
                        }
                    }

                }
                switch (currentPhase5State)
                {
                    case MOVING_TO_SPAWN_SPAWNERS:
                        distanceFromCentreSquared = Vector2DistanceSqr(position, {60, 10});
                        if (distanceFromCentreSquared < 0.3f)
                        {
                            movementVector = {};
                            position = {60, 10};
                            currentPhase5TimeSpawningSpawners = 0;
                            currentPhase5State = SPAWNING_SPAWNERS;
                            break;
                        }
                        else
                            movementVector = 0.3f * (Vector2Normalize(Vector2Subtract({60, 10}, position))) *
                                std::clamp(distanceFromCentreSquared * 0.005f, 1.5f, 4.0f);
                        break;
                    case SPAWNING_SPAWNERS:
                        if (++currentPhase5TimeSpawningSpawners > 120)
                        {
                            currentPhase5State = DEFAULT;
                            movementVector = {0.4f, 0};
                            currentPhase5TimeSpawningSpawners = 0;
                            break;
                        }
                        if (currentPhase5TimeSpawningSpawners == 1)
                        {
                            SoundHandler::PlaySound(THUMP_1);
                            newBouncer = &bouncingSpawnerPool->spawn();
                            bouncerShotDirection = Vector2Rotate({0.707107, 0.707107}, -0.3f + RNGHandler::GetSeed() % 300 * 0.001f);
                            newBouncer->spawn(bullet1Pool, position, bouncerShotDirection, YELLOW);
                            spawnedBouncingSpawners.emplace_back(newBouncer);
                            break;
                        }
                        if (currentPhase5TimeSpawningSpawners == 60)
                        {
                            SoundHandler::PlaySound(THUMP_1);
                            newBouncer = &bouncingSpawnerPool->spawn();
                            bouncerShotDirection = Vector2Rotate({-0.707107, 0.707107}, -0.3f + RNGHandler::GetSeed() % 300 * 0.001f);
                            newBouncer->spawn(bullet1Pool, position, bouncerShotDirection, YELLOW);
                            spawnedBouncingSpawners.emplace_back(newBouncer);
                            break;
                        }
                        break;
                    case DEFAULT:
                        if (position.x < 0)
                        {
                            position.x = 0;
                            movementVector.x *= -1;
                        } else if (position.x > 120)
                        {
                            position.x = 120;
                            movementVector.x *= -1;
                        }
                        if (position.y < 0)
                        {
                            position.y = 0;
                            movementVector.y *= -1;
                        } else if (position.y > 180)
                        {
                            position.y = 180;
                            movementVector.y *= -1;
                        }
                    default:
                        break;
                }
                break;
            case PHASE_6:
                if (--currentPhase6RadialBulletSpawnDelay == 0) {
                    spawnPhase6RadialBullets();
                } else if (currentPhase6RadialBulletSpawnDelay > -11 && currentPhase6RadialBulletSpawnDelay % 10 == 0) {
                    spawnPhase6WarningShot();
        } else {
            if (stepsElapsed % 30 == 0) {
                for (int i=0; i < 4; i++) {
                    acceleratingBulletPool->spawn().spawn(position, Vector2Rotate({0, 1}, currentPhase6Bullet1Rotation + i * 0.1f), YELLOW, 0.1f);
                }
                currentPhase6Bullet1Rotation += 0.3f;
            }
            if (currentPhase6HomingBulletDelay-- <= 0) {
                currentPhase6HomingBulletDelay = phase6HomingBulletFireRate;
                SoundHandler::PlaySound(MAGIC_1);
                auto newHomingBulletHelper = std::make_shared<HomingBulletHelper>(homingBulletPool);
                newHomingBulletHelper->spawn({.pos={position.x, position.y}}, 0);
                SpawnedEnemies::spawnEnemy(std::move(newHomingBulletHelper));
            }
            if (currentPhase6LaserDelay-- <= 0) {
                currentPhase6LaserDelay = phase6LaserFireRate;
                SoundHandler::PlaySound(LASER);
                laserPool->spawn().spawn(PlayerHandler::GetPlayer()->GetPosition());
            }
        }
                if (position.x > 120 || position.x < 0)
                    movementVector.x *= -1;
                if (position.y > 110 || position.y < 0)
                    movementVector.y *= -1;
                position = Vector2Clamp(position, {}, {120, 110});
                if (!GlobalVariables::GetCurrentPhase()->CanSpawnBullets()) {
                    phase6SpawnedRadialBullets.clear();
                    spawnPhase6WarningShot();
                    currentPhase6RadialBulletSpawnDelay = phase6RadialBulletSpawnDelay;
                }
            for (int i=0; i < phase6SpawnedRadialBullets.size(); i++)
            {
                const auto radialBullet = phase6SpawnedRadialBullets.at(i);
                if (radialBullet->GetHasDespawned())
                {
                    phase6SpawnedRadialBullets.erase(phase6SpawnedRadialBullets.begin() + i);
                    i--;
                    continue;
                }
                radialBullet->SetPivotPosition(position);
                Vector2 bulletPos = radialBullet->GetPosition();
                createChain(bulletPos, phase5ChainBulletInterval, {}, 70 + i % 2 * 100);

            }
                break;
        case PHASE_DEFEAT:
            GlobalVariables::GetCurrentPhase()->cancelBullets();
            default:
            break;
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