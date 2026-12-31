//
// Created by g on 05/02/2026.
//

#ifndef RAYLIB_STG_GLOBALVARIABLES_H
#define RAYLIB_STG_GLOBALVARIABLES_H
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>

#include "MenuList.h"
#include "PhaseHelper.h"
#include "raylib.h"
#include "Stage.h"


class PhaseHelper;
struct PhaseRef;
inline int currentGrazeMetre = 0;
inline constexpr int gameWidth = 120;
inline constexpr int gameHeight = 180;
inline constexpr int bulletSealRadius = 22; //Grounded enemies may not fire from this distance to the player.
inline constexpr int bulletSealRadiusSQ = bulletSealRadius * bulletSealRadius; //Grounded enemies may not fire from this distance to the player.

class GlobalVariables {
protected:
    static RenderTexture2D renderTexture;
    static int renderTextureFilter;
    static int effectVolume;
    static int musicVolume;
    static int screenRotation;
    static int zoomFactor;
    static int titleCardStepsRemaining;
    static int continuePromptStepsRemaining;
    static std::unique_ptr<PhaseHelper> currentPhase;
    static int currentStageIndex;
    static int currentPhaseIndex; //Within the current stage!
    static unsigned char lastStartingStageIndex;
    static unsigned char lastStartingPhaseIndex;

    static unsigned char continuesUsed;
    static unsigned char continuesUsedReplay;
    static unsigned char endingReached;
    static int deadPlayerStepsRemaining;
    static constexpr int maxDeadPlayerStepsRemaining = 120;
    static bool isWatchingReplay;
    static bool isInGame;
    static bool isArcade;
    static size_t selectedMenu;
    static std::array<std::string, PHASE_COUNT> phaseNames;

    static unsigned char currentReplayInputs;

    static const std::array<std::shared_ptr<Stage>, 4> stages;

    static void setCurrentPhase(const PHASES _desiredPhase)
    {
        PhaseHelper* newPhase = GetPhase(_desiredPhase).initPhase();
        currentPhase = std::unique_ptr<PhaseHelper>(newPhase);
    }
#if DEBUG_BUILD
    static unsigned int maxBullets;
#endif


public:
    static const std::array<PhaseRef, PHASE_COUNT> phases;
    //static std::array<PhaseRef, 2> getPhaseList(){return {};};

    //Hacky! We create every single phase just to extract its name, then delete it again.
    static void InitPhaseNames()
    {
        for (size_t i = 0; i < phases.size(); i++)
        {
            auto [initPhase] = phases.at(i);
            const auto phase = initPhase();
            phaseNames.at(i) = phase->GetPhaseName();
            delete phase;
        }
    }


    static void SetCurrentPhase(const unsigned char _desiredPhaseIndex)
    {
        size_t i = _desiredPhaseIndex;
        int j = 0;
        while (i >= stages.at(j)->GetPhaseCount())
        {
            i -= stages.at(j)->GetPhaseCount();
            j++;
        }
        currentPhaseIndex = static_cast<int>(i);
        setCurrentPhase(stages.at(currentStageIndex)->GetPhase(static_cast<int>(i)));
    }


    static void NextPhase()
    {
        currentPhaseIndex++;
        setCurrentPhase(stages.at(currentStageIndex)->GetPhase(currentPhaseIndex));
    }

    static PhaseHelper *GetCurrentPhase() {
        return currentPhase.get();
    }

    static int GetCurrentPhaseIndex()
    {
        return currentPhaseIndex;
    }

    static void SetLastStartingPhaseIndex(const unsigned char _desiredPhaseIndex) {
        lastStartingPhaseIndex = _desiredPhaseIndex;
    }
    static unsigned char GetLastStartingPhaseIndex() {
        return lastStartingPhaseIndex;
    }

    static void DestroyCurrentPhase()
    {
        delete currentPhase.get();
        currentPhase.release();
    }

    static void SetCurrentStage(const int _desiredStageIndex)
    {
        currentStageIndex = _desiredStageIndex;
    }

    static int GetCurrentStageIndex()
    {
        return currentStageIndex;
    }

    static void SetLastStartingStageIndex(const unsigned char _desiredStageIndex) {
        lastStartingStageIndex = _desiredStageIndex;
    }
    static unsigned char GetLastStartingStageIndex() {
        return lastStartingStageIndex;
    }

    static std::shared_ptr<Stage> GetStage(const size_t index) {
        return stages.at(index);
    }

    static constexpr size_t GetStageCount()
    {
        return stages.size();
    }

    static std::shared_ptr<Stage> GetCurrentStage() {
        return stages.at(currentStageIndex);
    }

    static void NextStage() //Increments current stage and switches to its first phase.
    {
        currentStageIndex = (currentStageIndex + 1) % stages.size();
        currentPhaseIndex = 0;
        DestroyCurrentPhase();
        setCurrentPhase(stages.at(currentStageIndex)->GetPhase(0));
    }
    static PhaseRef GetPhase(const PHASES _index)
    {
        return phases[_index];
    }

    static std::string& GetPhaseName(const PHASES _index)
    {
        return phaseNames.at(_index);
    }

    static unsigned int& currentStep();

    static int GetGrazeMetre() {
        return currentGrazeMetre;
    }

    static void SetGrazeMetre(int i) {
        currentGrazeMetre = i;
    }

    static RenderTexture2D* GetRenderTexture()
    {
        return &renderTexture;
    }

    static int GetTextureFilter()
    {
        return renderTextureFilter;
    }

    static void SetRenderTextureFilter(const int _filter)
    {
        if (_filter == 1)
        {
            renderTextureFilter = 1;
            SetTextureFilter(renderTexture.texture, TEXTURE_FILTER_BILINEAR);
        }
        else
        {
            renderTextureFilter = 0;
            SetTextureFilter(renderTexture.texture, TEXTURE_FILTER_POINT);
        }
    }

    static void InitRenderTexture(const int _width, const int _height)
    {
        SetTextureWrap(renderTexture.texture, TEXTURE_WRAP_MIRROR_CLAMP);
        renderTexture = LoadRenderTexture(_width, _height);
    }

    static void SetEffectVolume(const int _volume)
    {
        effectVolume = _volume;
        SetMasterVolume(std::clamp(static_cast<float>(effectVolume) / 100, 0.0f, 1.0f));
    }

    static int GetEffectVolume()
    {
        return effectVolume;
    }

    static void SetMusicVolume(const int _volume)
    {
        musicVolume = std::clamp(_volume, 0, 100);
    }

    static int GetMusicVolume()
    {
        return musicVolume;
    }

    static int GetScreenRotation()
    {
        return screenRotation;
    }

    static void SetScreenRotation(const int _screenRotation)
    {
        if (_screenRotation < 0)
            screenRotation = 3;
        else if (_screenRotation > 3)
            screenRotation = 0;
        else
        screenRotation = _screenRotation;
        AdjustLetterbox();
    }

    static std::array<int, 3> AdjustLetterbox() {
        zoomFactor = 1;
        Vector2 letterboxSize = {0, 0};
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        float aspectRatio = static_cast<float>(screenHeight) / static_cast<float>(screenWidth);
        int _screenRotation = GetScreenRotation();
        if (_screenRotation == 1 || _screenRotation == 3)
        {
            aspectRatio = 1.0f / aspectRatio;
            SetWindowMinSize(gameHeight, gameWidth);
            if (screenWidth < gameHeight)
            {
                SetWindowSize(gameHeight, gameWidth);
            }
        } else
        {
            SetWindowMinSize(gameWidth, gameHeight);
            if (screenHeight < gameHeight)
            {
                SetWindowSize(gameWidth, gameHeight);
            }
        }
        if (aspectRatio < 1.5f) {
            if (_screenRotation == 0 || _screenRotation == 2)
                zoomFactor = std::fmaxf(1.0f, floor(screenHeight / gameHeight / 2) * 2);
            else
                zoomFactor = std::fmaxf(1.0f, floor(screenWidth / gameHeight / 2) * 2);
        } else {
            if (_screenRotation == 0 || _screenRotation == 2)
                zoomFactor = std::fmaxf(1.0f, floor(screenWidth / gameWidth / 2) * 2);
            else
                zoomFactor = std::fmaxf(1.0f, floor(screenHeight / gameWidth / 2) * 2);
        }
        //ppzoomFactor = std::max(static_cast<uint> (1), std::bit_floor(zoomFactor));
        //zoomFactor = even
        letterboxSize.x = ((screenWidth) - (gameWidth * zoomFactor)) / 2;
        letterboxSize.y = ((screenHeight) - (gameHeight * zoomFactor)) / 2;
        const int x = round(letterboxSize.x);
        const int y = round(letterboxSize.y);
        return {(zoomFactor), x, y};
    }

    static int* GetZoomFactor()
    {
        return &zoomFactor;
    }

    static int GetTitleCardStepsRemaining()
    {
        return titleCardStepsRemaining;
    }

    static void DecrementTitleCardStepsRemaining()
    {
        titleCardStepsRemaining--;
    }

    static void SetTitleCardStepsRemaining(const int _stepsRemaining)
    {
        titleCardStepsRemaining = _stepsRemaining;
    }

    static int GetContinuePromptStepsRemaining()
    {
        return continuePromptStepsRemaining;
    }

    static void DecrementContinuePromptStepsRemaining()
    {
        continuePromptStepsRemaining--;
    }

    static void SetContinuePromptStepsRemaining(const int _stepsRemaining)
    {
        continuePromptStepsRemaining = _stepsRemaining;
    }
    static void DeclineContinue()
    {
        continuePromptStepsRemaining = std::max(0, continuePromptStepsRemaining - 120);
    }

    static void IncrementContinues()
    {
        if (continuesUsed < 255)
            continuesUsed++;
    }

    static int GetContinues()
    {
        return continuesUsed;
    }

    static void ResetContinues()
    {
        continuesUsed = 0;
    }

    static unsigned char GetEndingReached() {
        return endingReached;
    }

    static void SetEndingReached(const unsigned char _endingReached = 0) {
        endingReached = std::min(_endingReached, static_cast<unsigned char>(3));
    }

    static int GetContinuesReplay() {
        return continuesUsedReplay;
    }

    static void SetContinuesReplay(const unsigned char _continues) {
        continuesUsedReplay = _continues;
    }

    static int GetDeadPlayerStepsRemaining()
    {
        return deadPlayerStepsRemaining;
    }

    static void DecrementDeadPlayerStepsRemaining()
    {
        deadPlayerStepsRemaining--;
    }

    static void ResetDeadPlayerStepsRemaining()
    {
        deadPlayerStepsRemaining = maxDeadPlayerStepsRemaining;
    }

    static bool GetIsWatchingReplay()
    {
        return isWatchingReplay;
    }

    static void SetIsWatchingReplay(const bool _isWatchingReplay)
    {
        isWatchingReplay = _isWatchingReplay;
    }

    static unsigned char GetCurrentReplayInputs() {
        return currentReplayInputs;
    }

    static void SetCurrentReplayInputs(const unsigned char _newInputs) {
        currentReplayInputs = (_newInputs) & ~(1 << 7);
    }

    static bool GetIsInGame() {
        return isInGame;
    }
    static void SetIsInGame(const bool _isInGame) {
        isInGame = _isInGame;
    }
    static void SetIsArcade(const bool _isArcade) {
        isArcade = _isArcade;
    }
    static bool GetIsArcade() {
        return isArcade;
    }

    static size_t GetSelectedMenu() {
        return selectedMenu;
    }

    static void SwitchMenu(const MENUS _menu)
    {
        /*if (_menu == selectedMenu)
            return;*/
        selectedMenu = _menu;
        return;
    }

#if DEBUG_BUILD
    static unsigned int GetMaxBullets()
    {
        return maxBullets;
    }
    static void SetMaxBullets(const unsigned int _maxBullets)
    {
        maxBullets = _maxBullets;
    }
#endif

};

#endif //RAYLIB_STG_GLOBALVARIABLES_H