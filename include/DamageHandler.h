//
// Created by g on 09/02/2026.
//

#ifndef RAYLIB_STG_DAMAGEHANDLER_H
#define RAYLIB_STG_DAMAGEHANDLER_H

#include "GlobalVariables.h"
#include "GrazeConstants.h"
#include "LifeHandler.h"
#include "PhaseHelper.h"
#include "Player.h"
#include "PlayerHandler.h"
#include "ScoreHandler.h"
#include "SoundHandler.h"

inline int hitsTaken = 0;
class DamageHandler {
public:
    static constexpr int mercyInvincibilityDuration = 100;
    static constexpr float mercyInvincibilityDurationInverse = 1.0f / mercyInvincibilityDuration;
private:
    static uint_fast32_t stepHit;
    public:

    static void hitPlayer() {
        if (Player::GetIsDead())
            return;
        if (GetStepsSinceHit() < mercyInvincibilityDuration)
            return;
        stepHit = GlobalVariables::currentStep();
        hitsTaken++;
        if (LifeHandler::GetCurrentLives() > 0)
            GlobalVariables::GetCurrentPhase()->hitPlayer();
        Player::getHit();
    }
    static void playerRespawn()
    {
        stepHit = GlobalVariables::currentStep();
        GlobalVariables::GetCurrentPhase()->hitPlayer();
    }

    static int GetHitsTaken() {
        return hitsTaken;
    }

    static void ResetHitsTaken()
    {
        hitsTaken = 0;
    }


    static void grazePlayer(int score) {
        if (Player::GetIsDead() || GetStepsSinceHit() <= mercyInvincibilityDuration)
            return;
        ScoreHandler::AddScore(static_cast<unsigned int>(score * 0.25 * ScoreHandler::getMultiplier()));
        if (PlayerHandler::GetPlayer()->GetHyperOn())
            score = static_cast<int>(score * 0.5f);
        else
            score = static_cast<int>(score * 1.2f);
        if (currentGrazeMetre >= maxGrazeMetre)
        {
            SoundHandler::PlayAnySound({PLAYER_GRAZE_1, PLAYER_GRAZE_2}, false, 0);
            return;
        }
        if (currentGrazeMetre + score < maxGrazeMetre)
        {
            SoundHandler::PlayAnySound({PLAYER_GRAZE_1, PLAYER_GRAZE_2}, false, 0);
            currentGrazeMetre = currentGrazeMetre + score;
            return;
        }
        currentGrazeMetre = maxGrazeMetre;
        SoundHandler::PlaySound(0, PLAYER_HYPER_3, false);
    }

    static void Reset()
    {
        ResetHitsTaken();
        stepHit = UINT_FAST32_MAX;
    }

    static unsigned long GetStepsSinceHit()
    {
        return GlobalVariables::currentStep() - stepHit;
    }
};
#endif //RAYLIB_STG_DAMAGEHANDLER_H