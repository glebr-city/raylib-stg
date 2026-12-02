#include "MainLoopHandler.h"
//
// Created by n on 03/09/2026.
//
MAIN_LOOPS CurrentMainLoopHolder::currentMainLoop = DEFAULT_MAIN_LOOP;
MAIN_LOOPS CurrentMainLoopHolder::previousMainLoop = DEFAULT_MAIN_LOOP;
DefaultMainLoop MainLoopHandler::defaultMainLoop = DefaultMainLoop();
PausedMainLoop MainLoopHandler::pausedMainLoop = PausedMainLoop();
TitleCardMainLoop MainLoopHandler::titleCardMainLoop = TitleCardMainLoop();
ContinuePromptMainLoop MainLoopHandler::continuePromptMainLoop = ContinuePromptMainLoop();
DeadPlayerMainLoop MainLoopHandler::deadPlayerMainLoop = DeadPlayerMainLoop();
int* IMainLoop::zoomFactor = nullptr;
RenderTexture2D* IMainLoop::target = GlobalVariables::GetRenderTexture();
IMainLoop* MainLoopHandler::mainLoops[MAIN_LOOP_COUNT] {
    (&defaultMainLoop),
    (&pausedMainLoop),
    (&titleCardMainLoop),
    (&continuePromptMainLoop),
    (&deadPlayerMainLoop)
};