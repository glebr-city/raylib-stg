//
// Created by g on 15/02/2026.
//

#ifndef RAYLIB_STG_GAMEHANDLER_H
#define RAYLIB_STG_GAMEHANDLER_H
#include "BackgroundHandler.h"
#include "HUDHandler.h"
#include "LifeHandler.h"
#include "MusicHandler.h"
#include "PauseHandler.h"
#include "PlayerHandler.h"
#include "ReplayHandler.h"
#include "RNGHandler.h"
#include "SoundHandler.h"
#include "SpawnedEnemies.h"

// Generic name, but this is what loads levels and such!
class GameHandler {
    static bool shouldRestartGame;
    static bool shouldSwitchPhase;
    static PHASES desiredPhase;
    static unsigned int desiredStage;
private:
    static void actuallyRestartGame() {
        shouldRestartGame = false;
        GlobalVariables::currentStep() = 0;
        RNGHandler::InitSeed();
        ReplayHandler::Init();
        PlayerHandler::SetPlayer(std::make_shared<Player>(Vector2{60, 140}));
        PlayerBullets::clearPlayerBullets();
        LifeHandler::resetLives();
        DamageHandler::Reset();
        GlobalVariables::ResetDeadPlayerStepsRemaining();
        GlobalVariables::SetContinuePromptStepsRemaining(1200);
        SoundHandler::StopAllSounds();
        GlobalVariables::ResetContinues();
        GlobalPools::Clear();
        Player::reset(Vector2 {60, 140}, true);
        hitsTaken = 0;
        SpawnedEnemies::Clear();
        GlobalVariables::SetGrazeMetre(0);
        ScoreItemHandler::clear();
        EphemeraHandler::Clear();
        ScoreHandler::resetScore();
        HUDHandler::endBoss();
        GlobalVariables::SetCurrentPhase(desiredPhase);
        BackgroundHandler::SetBackgroundPosition(GlobalVariables::GetCurrentPhase()->getDefaultBackgroundPosition());
        BackgroundHandler::SetBackground(GlobalVariables::GetCurrentPhase()->GetBackground());
        BackgroundHandler::SetScrollVector(GlobalVariables::GetCurrentPhase()->getDefaultScrollVector());
        MusicHandler::StopMusic();
        MusicHandler::PlaySong(GlobalVariables::GetCurrentPhase()->GetSong());
        GlobalVariables::GetCurrentPhase()->InitPhase();
        InputHandler::Reset();
        CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
        CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
    }
    static void actuallySwitchPhase()
    {
        shouldSwitchPhase = false;
        HUDHandler::RemoveBossTimer();
        HUDHandler::RemoveBossHealth();
        const std::vector<std::shared_ptr<IPoolingVector>>* pools = GlobalPools::GetPools();
        GlobalVariables::DestroyCurrentPhase();
        for (unsigned int i = 0; i < pools->size(); i++)
        {
            if (pools->at(i).use_count() <= 1 && pools->at(i)->getNumActive() == 0)
                GlobalPools::RemoveAt(i);
        }
        GlobalVariables::SetCurrentPhase(desiredPhase);
        MusicHandler::PlaySong(GlobalVariables::GetCurrentPhase()->GetSong());
        GlobalVariables::GetCurrentPhase()->InitPhase();
    }
public:
    static void RestartGame(const unsigned int _desiredStage = 0, const unsigned int _desiredPhaseIndex = 0) {
        GlobalVariables::SetIsInGame(true);
        GlobalVariables::SetIsWatchingReplay(false);
        GlobalVariables::SetEndingReached(0);
        GlobalVariables::SetLastStartingStageIndex(_desiredStage);
        GlobalVariables::SetLastStartingPhaseIndex(_desiredPhaseIndex);
        desiredStage = _desiredStage;
        GlobalVariables::SetCurrentStage(_desiredStage);
        desiredPhase = GlobalVariables::GetCurrentStage()->GetPhase(_desiredPhaseIndex);
        PauseHandler::SetPause(false);
        shouldRestartGame = true;
    }

    static void SwitchPhase(const unsigned char _desiredStage, const unsigned char _desiredPhaseIndex)
    {
        shouldSwitchPhase = true;
        GlobalVariables::SetCurrentStage(_desiredStage);
        desiredPhase = GlobalVariables::GetCurrentStage()->GetPhase(_desiredPhaseIndex);
        desiredStage = _desiredStage;
    }

    static void doPreStep() {
        if (shouldRestartGame)
            actuallyRestartGame();
        BackgroundHandler::ScrollBackground();
        BackgroundHandler::DoPreStep();
        RNGHandler::StepSeed();
        ScoreItemHandler::doPreStep();
        EphemeraHandler::doPreStep();
        PlayerBullets::getPlayerBullets()->doPreStep();
        PlayerHandler::GetPlayer().get()->doPreStep();
        SpawnedEnemies::doPreStep();
        GlobalPools::doPreStep();
        GlobalVariables::GetCurrentPhase()->doPreStep();
    }

    static void HandleHUD() //Hacky for this to be here, but it's fine.
    {
        HUDHandler::HandleHud(PlayerHandler::GetPlayer().get()->GetPosition()); //Hacky for this to be here, but it's fine.
    }

    static void doPhysics() {
        if (shouldSwitchPhase)
            actuallySwitchPhase();
        GlobalPools::SetStartOfTickPos();
        ScoreItemHandler::doPhysics();
        PlayerBullets::getPlayerBullets()->doPhysics();
        SpawnedEnemies::doPhysics();
        EphemeraHandler::doPhysics();
        if (GlobalVariables::GetCurrentPhase()->CanSpawnBullets()) {
            GlobalPools::doPhysics();
        }
        GlobalVariables::GetCurrentPhase()->doPhysics();
        GlobalVariables::GetCurrentPhase()->tickStep();
        PlayerHandler::GetPlayer().get()->doPhysics();
    }

    static void doPostStep()
    {
        GlobalPools::DoPostStep();
        PlayerHandler::GetPlayer().get()->doPostStep();
        SpawnedEnemies::doPostStep();
        unsigned int score = ScoreHandler::GetScore();
        const unsigned int newScore = score + ScoreHandler::GetAdditionalScore();
        if (score < ScoreHandler::ExtraLifeThreshold && newScore >= ScoreHandler::ExtraLifeThreshold)
        {
            LifeHandler::AddLife();
            SoundHandler::PlaySound(PLAYER_RESURRECTION);
            if (!LifeHandler::GetHasEXShield())
                EphemeraHandler::Spawn(PlayerHandler::GetPlayer()->GetPosition(), EphemeraHandler::ONE_UP, LAYER_PLAYER);
        }
        ScoreHandler::UpdateScore();
    }

    static void NextPhase(const bool _restart = false)
    {
        int nextPhaseIndex = GlobalVariables::GetCurrentPhaseIndex() + 1;
        auto currentStage = GlobalVariables::GetCurrentStage();
        if (nextPhaseIndex >= currentStage->GetPhaseCount()) //Time to switch to the next stage!
        {
            GlobalVariables::NextStage();
            nextPhaseIndex = 0;
            desiredPhase = GlobalVariables::GetCurrentStage()->GetPhase(nextPhaseIndex);
            if (_restart)
                RestartGame(GlobalVariables::GetCurrentStageIndex(), nextPhaseIndex);
            else
            {
                GlobalVariables::SetTitleCardStepsRemaining(180);
                SoundHandler::SetAllSoundPause(true);
                MusicHandler::SetPause(true);
                CurrentMainLoopHolder::SetMainLoop(TITLE_CARD_MAIN_LOOP);
                SwitchPhase(GlobalVariables::GetCurrentStageIndex(), nextPhaseIndex);
            }
            return;
        }
        if (_restart)
            RestartGame(GlobalVariables::GetCurrentStageIndex(), nextPhaseIndex);
        else
            SwitchPhase(GlobalVariables::GetCurrentStageIndex(), nextPhaseIndex);
    }

    static void EndGame(const bool showResults = true) {
        MusicHandler::StopMusic();
        GlobalVariables::SetIsInGame(false);
        BackgroundHandler::SetBackground(BACKGROUND_BLANK);
        SpriteHandler::ClearQueues();
        SpriteHandler::DrawSprites();
        CurrentMainLoopHolder::SetMainLoop(PAUSED_MAIN_LOOP);
        ScoreHandler::AddScore(std::max(LifeHandler::GetCurrentLives(), 0) * 50000);
        if (showResults) {
            GlobalVariables::SwitchMenu(MENU_RESULT_SCREEN);
        } else {
            GlobalVariables::SetCurrentStage(0);
            GlobalVariables::SetIsWatchingReplay(false);
        }
    }

    static void EndReplay(const bool showResults = false) {
        MusicHandler::StopMusic();
        ReplayHandler::StopReadingFromFile();
        InputHandler::SetInputHandler(DEFAULT_INPUT_HANDLER);
        //RestartGame();
        PauseHandler::SetPause(true);
        SpriteHandler::ClearQueues();
        GlobalVariables::SetIsWatchingReplay(false);
        GlobalVariables::SetIsArcade(false);
        EndGame(showResults);
    }
};
#endif //RAYLIB_STG_GAMEHANDLER_H