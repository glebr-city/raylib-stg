//
// Created by g on 08/02/2026.
//

#ifndef RAYLIB_STG_PHASEHELPER_H
#define RAYLIB_STG_PHASEHELPER_H
#include <utility>

#include "Background.h"
#include "GlobalPools.h"
#include "PoolingVector.h"
#include "ScoreItemHandler.h"
#include "SongList.h"
#include "StepThinker.h"


typedef enum {
    DIAGONAL_TANKS = 0,
    PHASE_2,
    BOSS_1_PHASE_1,
    BOSS_1_PHASE_2,
    BOSS_1_PHASE_3,
    BOSS_1_PHASE_4,
    STAGE_2_PHASE_1,
    STAGE_2_PHASE_2,
    STAGE_2_PHASE_3,
    STAGE_2_PHASE_4,
    STAGE_2_PHASE_5,
    BOSS_2_PHASE_1,
    BOSS_2_PHASE_2,
    BOSS_2_PHASE_3,
    BOSS_2_PHASE_4,
    BOSS_2_PHASE_5,
    STAGE_3_PHASE_1,
    STAGE_3_PHASE_2,
    STAGE_3_PHASE_3,
    STAGE_3_PHASE_4,
    STAGE_3_PHASE_5,
    BOSS_3_PHASE_1,
    BOSS_3_PHASE_2,
    BOSS_3_PHASE_3,
    BOSS_3_PHASE_4,
    BOSS_3_PHASE_5,
    BOSS_4_PHASE_1,
    BOSS_4_PHASE_2,
    BOSS_4_PHASE_3,
    BOSS_4_PHASE_4,
    BOSS_4_PHASE_5,
    BOSS_4_PHASE_6,

    PHASE_COUNT
} PHASES;

class PhaseHelper : public StepThinker {
    protected:
        const std::string phaseName; //Phase name. For debug purposes?
        bool playerHit = false;
        int currentWaitSteps = 0; //Don't spawn bullets for a while after a hyper.
        BACKGROUNDS background = BACKGROUNDS::BACKGROUND_STAGE_1;
        STATIC_SPRITES defaultBackgroundSprite = DEFAULT_BACKGROUND; //Used when starting from a specific stage.
        Vector2 defaultBackgroundPosition{}; //Scrolling for the background and grounded enemies!
        Vector2 defaultScrollVector{}; //Scrolling for the background and grounded enemies!
    SONGS phaseSong{};

        unsigned int stepsElapsed = 0;

    public:
        PhaseHelper(std::string _phaseName = "Unnamed Phase", const Vector2 _defaultBackgroundPosition = {}, const Vector2 _defaultScrollVector = {}, const BACKGROUNDS _background = BACKGROUND_STAGE_1, const SONGS _song = SONG_NULL) : phaseName(std::move(_phaseName)), background(_background), defaultBackgroundPosition(_defaultBackgroundPosition), defaultScrollVector(_defaultScrollVector), phaseSong(_song)
        {}

        virtual void InitPhase(){} //Called late into switching phases / restarting the game.

        void doPreStep() override {
            /*for (auto& pool : phasePools) {
                pool->doPreStep();
            }*/
            //MyStaticSprite* backgroundSprite = SpriteHandler::getStaticSprite(background);
            //DrawTextureRec(backgroundSprite->spriteTexture, Rectangle{currentBackgroundPosition.x, backgroundSprite->spriteSize.y - 180 - currentBackgroundPosition.y, 120, 180}, Vector2(0, 0), WHITE);
            //SpriteHandler::QueueMyStaticSprite({background, Vector2Add(currentBackgroundPosition, Vector2(0, 0))});
        }

        bool doPhysics() override {
            if (playerHit) {
                clearBullets();
                playerHit = false;
                return true;
            }
            if (--currentWaitSteps > 0) {
                for (const auto& pool : *GlobalPools::GetPools()) {
                    pool->setNumActive(0);
                }
                return true;
            }
            return true;
    }

        [[nodiscard]] bool CanSpawnBullets() const
        {
            return (currentWaitSteps <= 0);
        }

    void hitPlayer() {
        playerHit = true;
    }

    [[nodiscard]] static int getNumActive()
    {
        int i = 0;
        for (const auto& pooling_vector : *GlobalPools::GetPools()) {
            i += pooling_vector->getNumActive();
        }
        return i;
    }

    void clearBullets() { //Clear bullets and set cooldown timer on spawning more.
        for (const auto& pooling_vector : *GlobalPools::GetPools()) {
            pooling_vector->setNumActive(0);
        }
        currentWaitSteps = 90;
    }

    void cancelBullets() { //Clear bullets AND spawn score items.
        for (const auto& pooling_vector : *GlobalPools::GetPools()) {
            const int value = pooling_vector->getValue();
            for (const auto& pos : pooling_vector->getActivePositions()) {
                if (pos.x < -2 || pos.x > 122 || pos.y < -2 || pos.y > 182)
                    continue;
                ScoreItemHandler::spawn(pos, value);
            }
            pooling_vector->setNumActive(0);
        }
        currentWaitSteps = 60;
    }

    std::string GetPhaseName() const
    {
        return phaseName;
    }


    unsigned int getStepsElapsed() const
    {
        return stepsElapsed;
    }

    virtual void enemyKilled(unsigned int _id) = 0;
    virtual void enemyDespawned(unsigned int _id) = 0;
    virtual void tickStep()
    {
        stepsElapsed++;
    }

    [[nodiscard]] BACKGROUNDS GetBackground() const
    {
        return background;
    }

    [[nodiscard]] STATIC_SPRITES getDefaultBackgroundSprite() const
    {
        return defaultBackgroundSprite;
    }

    [[nodiscard]] Vector2 getDefaultBackgroundPosition() const
    {
        return defaultBackgroundPosition;
    }

    [[nodiscard]] Vector2 getDefaultScrollVector() const
    {
        return defaultScrollVector;
    }

    [[nodiscard]] SONGS GetSong() const
    {
        return phaseSong;
    }


};

struct PhaseRef //Used to list PhaseHelpers without loading them in their entirety.
{
    PhaseHelper* (*initPhase)();
};


#endif //RAYLIB_STG_PHASEHELPER_H