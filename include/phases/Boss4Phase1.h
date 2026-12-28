//
// Created by n on 03/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE1_H
#define RAYLIB_STG_BOSS4PHASE1_H
#include "Boss4.h"
#include "PhaseHelper.h"
#include "SpawnedEnemies.h"
#include "Stage3Phase1.h"

class Boss4Phase1 : public PhaseHelper
{
    static constexpr int PHASE_1_HEALTH = 70;
    static constexpr int PHASE_1_TIME = 3300;
    static constexpr Boss4::BOSS_4_PHASES PHASE_1_BOSS_PHASE = Boss4::PHASE_1;
    Boss4::BOSS_4_PHASES preFightPhase = Boss4::PRE_FIGHT;
protected:
    int* bossHealth = nullptr;
    int maxHealth = 140;
    int maxTimer = 3000;
    int bossTimer = maxTimer;
    Boss4::BOSS_4_PHASES bossPhase = Boss4::PHASE_1;
    std::shared_ptr<Boss4> boss4 = nullptr;
    int phaseSpriteDamage = 0;
private:
    void attemptFindingBoss4()
    {

        for (const auto & _spawnedEnemy : *SpawnedEnemies::getSpawnedEnemies())
        {
            if (_spawnedEnemy->GetID() == 501)
            {
                boss4 = std::static_pointer_cast<Boss4>(_spawnedEnemy);
                return;
            }
        }
        boss4 = std::make_shared<Boss4>();
        boss4->spawn({.pos=Vector2(60, 30), .id = 501});
        boss4->SetPhase(preFightPhase);
        SpawnedEnemies::spawnEnemy(boss4);
    }
public:
    explicit Boss4Phase1(std::string _phaseName = "Boss4Phase1", const int _maxHealth = PHASE_1_HEALTH, const int _maxTimer = PHASE_1_TIME, const Boss4::BOSS_4_PHASES _bossPhase = PHASE_1_BOSS_PHASE, const int _spriteDamage = 0, const Boss4::BOSS_4_PHASES _preFightPhase = Boss4::PRE_FIGHT) : PhaseHelper(std::move(_phaseName), {0, -680}, Stage3Phase1::STAGE_3_DEFAULT_SCROLL, BACKGROUND_STAGE_3, SONG_BOSS_4)
    {
        maxHealth = _maxHealth;
        maxTimer = _maxTimer;
        bossPhase = _bossPhase;
        bossTimer = maxTimer;
        preFightPhase = _preFightPhase;
        phaseSpriteDamage = _spriteDamage;
    }

    void InitPhase() override
    {
        BackgroundHandler::SetScrollVector(defaultScrollVector);
        BackgroundHandler::SetBackgroundPosition(defaultBackgroundPosition);
        attemptFindingBoss4();
        bossHealth = boss4->GetHealth();
        boss4->SetPhase(preFightPhase);
        boss4->SetSpriteDamage(phaseSpriteDamage);

        boss4->SetHealth(maxHealth);
        boss4->SetPhase(bossPhase);
        HUDHandler::startBoss(maxHealth, maxTimer, &bossTimer,  bossHealth);
    }

    bool doPhysics() override
    {
        if (--bossTimer == 0)
        {
            SoundHandler::PlaySound(EXPLOSION_1);
            cancelBullets();
            GameHandler::NextPhase();
            return false;
        }
        if (*bossHealth <= 0)
        {
            SoundHandler::PlaySound(EXPLOSION_1);
            SpawnedEnemies::Clear();
            SpawnedEnemies::spawnEnemy(boss4);
            cancelBullets();
            ScoreHandler::AddScore(30000, false);
            GameHandler::NextPhase();
            return false;
        }
        return PhaseHelper::doPhysics();
    }

    void enemyKilled(unsigned int _id) override{};
    void enemyDespawned(unsigned int _id) override{};
};
#endif //RAYLIB_STG_BOSS4PHASE1_H