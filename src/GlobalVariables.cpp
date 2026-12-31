//
// Created by g on 10/02/2026.
//

#include "GlobalVariables.h"

#include "../include/phases/Boss1Phase1.h"
#include "phases/Boss1Phase2.h"
#include "phases/Boss1Phase3.h"
#include "phases/Boss1Phase4.h"
#include "phases/DiagonalTankPhase1.h"
#include "../include/phases/Phase2.h"
#include "PhaseHelper.h"
#include "phases/Boss2Phase1.h"
#include "phases/Boss2Phase2.h"
#include "phases/Boss2Phase3.h"
#include "phases/Boss2Phase4.h"
#include "phases/Boss2Phase5.h"
#include "phases/Boss3Phase1.h"
#include "phases/Boss3Phase2.h"
#include "phases/Boss3Phase3.h"
#include "phases/Boss3Phase4.h"
#include "phases/Boss3Phase5.h"
#include "phases/Boss4Phase1.h"
#include "phases/Boss4Phase2.h"
#include "phases/Boss4Phase3.h"
#include "phases/Boss4Phase4.h"
#include "phases/Boss4Phase5.h"
#include "phases/Boss4Phase6.h"
#include "phases/Stage2Phase1.h"
#include "phases/Stage2Phase2.h"
#include "phases/Stage2Phase3.h"
#include "phases/Stage2Phase4.h"
#include "phases/Stage2Phase5.h"
#include "phases/Stage3Phase1.h"
#include "phases/Stage3Phase2.h"
#include "phases/Stage3Phase3.h"
#include "phases/Stage3Phase4.h"
#include "phases/Stage3Phase5.h"

#if DEBUG_BUILD
unsigned int GlobalVariables::maxBullets = 0;
#endif

std::unique_ptr<PhaseHelper> GlobalVariables::currentPhase = nullptr;
RenderTexture2D GlobalVariables::renderTexture = {};
int GlobalVariables::renderTextureFilter = 0;
int GlobalVariables::effectVolume = 100;
int GlobalVariables::musicVolume = 100;
int GlobalVariables::screenRotation = 0;
int GlobalVariables::zoomFactor = 1;
int GlobalVariables::currentStageIndex = 0;
int GlobalVariables::currentPhaseIndex = 0;
unsigned char GlobalVariables::lastStartingStageIndex = 0;
unsigned char GlobalVariables::lastStartingPhaseIndex = 0;
int GlobalVariables::titleCardStepsRemaining = 0;
int GlobalVariables::continuePromptStepsRemaining = 0;
int GlobalVariables::deadPlayerStepsRemaining = 0;
bool GlobalVariables::isWatchingReplay = false;
bool GlobalVariables::isInGame = false;
bool GlobalVariables::isArcade = false;
unsigned char GlobalVariables::continuesUsed = 0;
unsigned char GlobalVariables::continuesUsedReplay = 0;
unsigned char GlobalVariables::endingReached = 0;
unsigned char GlobalVariables::currentReplayInputs = 0;

size_t GlobalVariables::selectedMenu = 0;
const std::array<PhaseRef, PHASE_COUNT> GlobalVariables::phases = {{
    {[]() -> PhaseHelper* { return new DiagonalTankPhase1(); }},
    {[]() -> PhaseHelper* { return new Phase2(); }},
    {[]() -> PhaseHelper* { return new Boss1Phase1(); }},
    {[]() -> PhaseHelper* { return new Boss1Phase2(); }},
    {[]() -> PhaseHelper* { return new Boss1Phase3(); }},
    {[]() -> PhaseHelper* { return new Boss1Phase4(); }},
{[]() -> PhaseHelper* { return new Stage2Phase1(); }},
{[]() -> PhaseHelper* { return new Stage2Phase2(); }},
{[]() -> PhaseHelper* { return new Stage2Phase3(); }},
{[]() -> PhaseHelper* { return new Stage2Phase4(); }},
{[]() -> PhaseHelper* { return new Stage2Phase5(); }},
{[]() -> PhaseHelper* { return new Boss2Phase1(); }},
{[]() -> PhaseHelper* { return new Boss2Phase2(); }},
{[]() -> PhaseHelper* { return new Boss2Phase3(); }},
{[]() -> PhaseHelper* { return new Boss2Phase4(); }},
{[]() -> PhaseHelper* { return new Boss2Phase5(); }},
{[]() -> PhaseHelper* { return new Stage3Phase1(); }},
{[]() -> PhaseHelper* { return new Stage3Phase2(); }},
{[]() -> PhaseHelper* { return new Stage3Phase3(); }},
{[]() -> PhaseHelper* { return new Stage3Phase4(); }},
{[]() -> PhaseHelper* { return new Stage3Phase5(); }},
{[]() -> PhaseHelper* { return new Boss3Phase1(); }},
{[]() -> PhaseHelper* { return new Boss3Phase2(); }},
{[]() -> PhaseHelper* { return new Boss3Phase3(); }},
{[]() -> PhaseHelper* { return new Boss3Phase4(); }},
{[]() -> PhaseHelper* { return new Boss3Phase5(); }},
{[]() -> PhaseHelper* { return new Boss4Phase1(); }},
{[]() -> PhaseHelper* { return new Boss4Phase2(); }},
{[]() -> PhaseHelper* { return new Boss4Phase3(); }},
{[]() -> PhaseHelper* { return new Boss4Phase4(); }},
{[]() -> PhaseHelper* { return new Boss4Phase5(); }},
{[]() -> PhaseHelper* { return new Boss4Phase6(); }},
    }};

const std::array<std::shared_ptr<Stage>, 4> GlobalVariables::stages = {{
    std::make_shared<Stage>("stage 1", std::vector{DIAGONAL_TANKS, PHASE_2, BOSS_1_PHASE_1, BOSS_1_PHASE_2, BOSS_1_PHASE_3, BOSS_1_PHASE_4}),
    std::make_shared<Stage>("stage 2", std::vector{STAGE_2_PHASE_1, STAGE_2_PHASE_2, STAGE_2_PHASE_3, STAGE_2_PHASE_4, STAGE_2_PHASE_5, BOSS_2_PHASE_1, BOSS_2_PHASE_2, BOSS_2_PHASE_3, BOSS_2_PHASE_4, BOSS_2_PHASE_5}),
    std::make_shared<Stage>("stage 3", std::vector{STAGE_3_PHASE_1, STAGE_3_PHASE_2, STAGE_3_PHASE_3, STAGE_3_PHASE_4, STAGE_3_PHASE_5, BOSS_3_PHASE_1, BOSS_3_PHASE_2, BOSS_3_PHASE_3, BOSS_3_PHASE_4, BOSS_3_PHASE_5}),
    std::make_shared<Stage>("stage 4", std::vector{BOSS_4_PHASE_1, BOSS_4_PHASE_2, BOSS_4_PHASE_3, BOSS_4_PHASE_4, BOSS_4_PHASE_5, BOSS_4_PHASE_6}),
    }};

std::array<std::string, PHASE_COUNT> GlobalVariables::phaseNames{};



unsigned int& GlobalVariables::currentStep() {
    static unsigned int currentStep = 0;
    return currentStep;
}



 /*void GlobalVariables::setCurrentPhase(std::unique_ptr<PhaseHelper> newPhase) {
    currentPhase = std::move(newPhase);
}*/


