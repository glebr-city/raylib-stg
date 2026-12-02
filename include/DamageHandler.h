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
private:
    static constexpr int mercyInvincibilityDuration = 60;
    static uint_fast32_t stepHit;
    public:

    static void hitPlayer() {
        if (Player::GetIsDead())
            return;
        if (GlobalVariables::currentStep() - stepHit < mercyInvincibilityDuration)
            return;
        stepHit = GlobalVariables::currentStep();
        hitsTaken++;
        if (LifeHandler::getCurrentLives() > 0)
            GlobalVariables::GetCurrentPhase()->hitPlayer();
        Player::getHit();
    }
    static void playerRespawn()
    {
        stepHit = GlobalVariables::currentStep();
        GlobalVariables::GetCurrentPhase()->hitPlayer();
    }

    static int getHitsTaken() {
        return hitsTaken;
    }


    static void grazePlayer(int i) {
        if (Player::GetIsDead())
            return;
        ScoreHandler::AddScore(static_cast<unsigned int>(i * 0.25 * ScoreHandler::getMultiplier()));
        if (PlayerHandler::GetPlayer()->GetHyperOn())
            i = static_cast<int>(i * 0.5f);
        if (currentGrazeMetre >= maxGrazeMetre)
        {
            SoundHandler::PlayAnySound({PLAYER_GRAZE_1, PLAYER_GRAZE_2}, false, 0);
            return;
        }
        if (currentGrazeMetre + i < maxGrazeMetre)
        {
            SoundHandler::PlayAnySound({PLAYER_GRAZE_1, PLAYER_GRAZE_2}, false, 0);
            currentGrazeMetre = currentGrazeMetre + i;
            return;
        }
        currentGrazeMetre = maxGrazeMetre;
        SoundHandler::PlaySound(0, PLAYER_HYPER_3, false);
    }

    static void Reset()
    {
        stepHit = UINT_FAST32_MAX;
    }
};
#endif //RAYLIB_STG_DAMAGEHANDLER_H