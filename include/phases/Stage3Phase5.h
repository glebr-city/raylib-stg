//
// Created by n on 24/10/2026.
//

#ifndef RAYLIB_STG_STAGE3PHASE5_H
#define RAYLIB_STG_STAGE3PHASE5_H
#include "PhaseHelper.h"

class Stage3Phase5 : public PhaseHelper
{
private:
    static constexpr unsigned int Enemy2_2Wave1SpawnDelay = 75; //How many frames shall pass between every enemy?
    static constexpr unsigned int wave2Delay = 600;
    static constexpr unsigned int wave3Delay = wave2Delay + 1000;
    static constexpr unsigned int Enemy2Wave3SpawnDelay = 300; //How many frames shall pass between every enemy?
    std::shared_ptr<PoolingVector<SimpleBullet1VariableSpeed>> enemy2_2Bullet1Pool;
    std::shared_ptr<PoolingVector<SimpleBullet2Fast>> enemy1_3Bullet1Pool;
    std::shared_ptr<PoolingVector<SimpleBullet2>> enemy1Bullet1Pool;
    std::shared_ptr<PoolingVector<Enemy2Bullet1>> enemy2Bullet1Pool;
    void spawnEnemy1_3Wave1()
    {
        const std::vector<Enemy1State> newEnemy1StateVector{
            {.desiredPos={130, 40}, .speed=100, .duration=40, .slowAtDesiredPos=false},
            {.desiredPos={130, 40}, .speed=100, .fireRate=30, .despawn=true, .slowAtDesiredPos=false}};
        Enemy1_3 newEnemy1_3{enemy1_3Bullet1Pool, newEnemy1StateVector};
        newEnemy1_3.spawn({.pos={80, -6}});
        SpawnedEnemies::spawnEnemy(std::make_shared<Enemy1_3>(std::move(newEnemy1_3)));
    }
    void spawnEnemy2_2Wave1() {
        for (int right=0; right<=1; right++)
            for (int j=1; j<21; j++)
            {
                const int i = std::min(j, 10);
                const int extraDelay = std::max((j - 10) * 3, 0);
                const auto spawnPos = Vector2(-15+150*right, 10+15*right);
                const std::vector newEnemy2_2StateVector{Enemy2State{.duration=j*Enemy2_2Wave1SpawnDelay+extraDelay+1}, {.desiredPos=Vector2(8 + i +(104 - 2*i) * right, 10+15*right), .speed=static_cast<float>(100+20*i), .shotCount=3, .burstWaitTime=30-2*i, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(60+i-2*i*right, 10+15*right), .speed=static_cast<float>(70+20*i), .shotCount=3, .burstWaitTime=40, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .duration=30, .shotCount=1, .burstWaitTime=20-i, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .shotCount=3, .burstWaitTime=40, .despawn=true, .slowAtDesiredPos=false},};
                Enemy2_2 newEnemy2_2{enemy2_2Bullet1Pool, newEnemy2_2StateVector};
                newEnemy2_2.spawn({.pos=spawnPos});
                SpawnedEnemies::spawnEnemy(std::make_unique<Enemy2_2>(std::move(newEnemy2_2)));
            }
    }
    void spawnEnemy1Wave2()
    {
        for (int right=0; right<=1; right++)
            for (int j=1; j<15; j+=3)
            {
                const int i = std::min(j, 10);
                const auto spawnPos = Vector2(-15+150*right, 10+15*right);
                const std::vector newEnemy1_3StateVector{Enemy1State{.duration=j*Enemy2_2Wave1SpawnDelay+1+wave2Delay+Enemy2_2Wave1SpawnDelay*right*1}, {.desiredPos=Vector2(15 + (90) * right, 10+15*right), .speed=static_cast<float>(100+20*i), .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(60, 10+15*right), .speed=static_cast<float>(70+20*i), .fireRate=120, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .duration=30, .fireRate=120, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .fireRate=120, .despawn=true, .slowAtDesiredPos=false},};
                Enemy1 newEnemy1{enemy1Bullet1Pool, newEnemy1_3StateVector};
                newEnemy1.spawn({.pos=spawnPos});
                SpawnedEnemies::spawnEnemy(std::make_unique<Enemy1>(std::move(newEnemy1)));
            }
    }

    void spawnEnemy1_3Wave3()
    {
        for (int right=0; right<=1; right++)
            for (int j=1; j<23; j+=1)
            {
                const int i = std::min(j, 10);
                const auto spawnPos = Vector2(-15+150*right, 60);
                const std::vector newEnemy1_3StateVector{Enemy1State{.duration=j*Enemy2_2Wave1SpawnDelay+1+wave3Delay}, {.desiredPos=Vector2(15 + (90) * right, 10+15*right), .speed=static_cast<float>(100+20*i), .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(60+i-2*i*right, 10+15*right), .speed=static_cast<float>(70+20*i), .fireRate=60, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .duration=30, .fireRate=60, .despawn=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10+15*right), .speed=static_cast<float>(70+20*i), .fireRate=60, .despawn=true, .slowAtDesiredPos=false},};
                Enemy1_3 newEnemy1_3{enemy1_3Bullet1Pool, newEnemy1_3StateVector};
                newEnemy1_3.spawn({.pos=spawnPos});
                SpawnedEnemies::spawnEnemy(std::make_unique<Enemy1_3>(std::move(newEnemy1_3)));
            }
    }

    void spawnEnemy2Wave3()
    {
        for (int row = 0; row < 7; row++)
        {
            for (int i = -1; i <= 1; i += 2)
            {
                auto newEnemy2StateVector1 = std::vector{Enemy2State{.duration = wave3Delay+1+row * 180},{.desiredPos = {static_cast<float>(60 + (i * 50)), 150}, .speed = 40, .shotCount=1, .shotWaitTime=5, .burstWaitTime=90, .despawn = false, .slowAtDesiredPos = false},
                {.desiredPos = {static_cast<float>(60 + (i * 50)), 160}, .speed = 40, .slowAtDesiredPos = false},
                {.desiredPos = {static_cast<float>(60 + (i * 50)), 190}, .speed = 40, .shotCount=50, .shotWaitTime=5, .burstWaitTime=90, .despawn = true, .slowAtDesiredPos = false},};
                auto newEnemy2 = std::make_unique<Enemy2>(enemy2Bullet1Pool, newEnemy2StateVector1);
                newEnemy2->spawn(Vector2(60 + i * 50, -20));
                SpawnedEnemies::spawnEnemy(std::move(newEnemy2));
            }
        }
    }
    void spawnEnemy2Wave3_2()
    {
        for (int right=0; right<=1; right++)
            for (int j=1; j<5; j++)
            {
                const int i = j;//std::min(j, 10);
                const auto spawnPos = Vector2(-15+150*right, 10*right);
                const std::vector newEnemy2StateVector{Enemy2State{.duration=j*Enemy2Wave3SpawnDelay+1+wave3Delay},
                    {.desiredPos=Vector2(8 + i +(104 - 2*i) * right, 10*right), .speed=static_cast<float>(50), .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(9 + i +(103 - 2*i) * right, 10*right), .speed=static_cast<float>(100+5*i), .shotCount=1, .burstWaitTime=60-2*i, .lockAngle=false, .slowAtDesiredPos=false},
                    {.desiredPos=Vector2(130-140*right, 10*right), .speed=static_cast<float>(70+20*i), .shotCount=1, .burstWaitTime=40, .lockAngle=false, .despawn=true, .slowAtDesiredPos=false},};
                Enemy2 newEnemy2{enemy2Bullet1Pool, newEnemy2StateVector};
                newEnemy2.spawn({.pos=spawnPos});
                SpawnedEnemies::spawnEnemy(std::make_unique<Enemy2>(std::move(newEnemy2)));
            }
    }
public:
    Stage3Phase5() : PhaseHelper("Stage3Phase5", {}, Stage3Phase1::STAGE_3_DEFAULT_SCROLL, BACKGROUND_STAGE_3, SONG_STAGE_3)
    {
        enemy2_2Bullet1Pool = std::make_shared<PoolingVector<SimpleBullet1VariableSpeed>>(400);
        enemy1Bullet1Pool = std::make_shared<PoolingVector<SimpleBullet2>>(15);
        enemy1_3Bullet1Pool = std::make_shared<PoolingVector<SimpleBullet2Fast>>(127);
        enemy2Bullet1Pool = std::make_shared<PoolingVector<Enemy2Bullet1>>(400);
        GlobalPools::AddPools({enemy2_2Bullet1Pool, enemy1Bullet1Pool, enemy1_3Bullet1Pool, enemy2Bullet1Pool});
    }
    void InitPhase() override
    {
        spawnEnemy1_3Wave1();
        spawnEnemy2_2Wave1();
        spawnEnemy1Wave2();
        spawnEnemy2Wave3();
        spawnEnemy2Wave3_2();
        spawnEnemy1_3Wave3();
    };
    bool doPhysics() override
    {
        if (stepsElapsed == 3400)
        {
            SpawnedEnemies::Clear();
            GlobalPools::Clear();
            GameHandler::NextPhase();
            return false;
        }
        return PhaseHelper::doPhysics();
    };

    void enemyKilled(unsigned int _id) override{};
    void enemyDespawned(unsigned int _id) override{};
};
#endif //RAYLIB_STG_STAGE3PHASE5_H