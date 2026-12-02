//
// Created by n on 12/08/2026.
//

#ifndef RAYLIB_STG_PAUSEHANDLER_H
#define RAYLIB_STG_PAUSEHANDLER_H
#include "ConfigHandler.h"
#include "CurrentMainLoopHolder.h"
#include "InputHandler.h"
#include "MusicHandler.h"
#include "SoundHandler.h"


class PauseHandler {
private:
    static bool isPaused;
public:

    static void SetPause(const bool _p)
    {
        InputHandler::ClearInputsMenu();
        if (isPaused && _p)
        {
            ConfigHandler::WriteFile();
        }
        isPaused = _p;
        MusicHandler::SetPause(_p);
        SoundHandler::SetAllSoundPause(_p);
        if (!_p) {
            auto previousMainLoop = CurrentMainLoopHolder::GetPreviousMainLoopIndex();
            if (previousMainLoop == PAUSED_MAIN_LOOP)
                CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
            else
                CurrentMainLoopHolder::SetMainLoop(CurrentMainLoopHolder::GetPreviousMainLoopIndex());
        }
        else
            CurrentMainLoopHolder::SetMainLoop(PAUSED_MAIN_LOOP);
    }

    static void TogglePause()
    {
        SetPause(!isPaused);
    }

    static bool GetPaused()
    {
        return isPaused;
    }



};

#endif //RAYLIB_STG_PAUSEHANDLER_H