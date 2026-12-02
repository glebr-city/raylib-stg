//
// Created by n on 03/09/2026.
//

#ifndef RAYLIB_STG_MAINLOOPHANDLER_H
#define RAYLIB_STG_MAINLOOPHANDLER_H
#include "CurrentMainLoopHolder.h"
#include "MainLoop.h"
#include "OtherMainLoops.h"


class MainLoopHandler
{
    static DefaultMainLoop defaultMainLoop;
    static PausedMainLoop pausedMainLoop;
    static TitleCardMainLoop titleCardMainLoop;
    static ContinuePromptMainLoop continuePromptMainLoop;
    static DeadPlayerMainLoop deadPlayerMainLoop;
    static IMainLoop* mainLoops[MAIN_LOOP_COUNT];

public:
    static void InitApplication()
    {
        MoreCompleteMainLoop::InitApplication();

    }
    static void DoMainLoop()
    {
       mainLoops[CurrentMainLoopHolder::GetCurrentMainLoopIndex()]->DoMainLoop();
    }
};
#endif //RAYLIB_STG_MAINLOOPHANDLER_H