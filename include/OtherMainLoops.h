//
// Created by n on 03/09/2026.
//

#ifndef RAYLIB_STG_OTHERMAINLOOPS_H
#define RAYLIB_STG_OTHERMAINLOOPS_H
#include "GameHandler.h"
#include "InputHandler.h"
#include "MainLoop.h"
#include "MenuHandler.h"
#include "SpriteHandler.h"

class MoreCompleteMainLoop : public IMainLoop
{
protected:
    static void doStep()
    {
        InputHandler::UpdateInputs();
        ReplayHandler::DoStep();
        SpriteHandler::ClearQueues();
        GameHandler::doPreStep();
        GameHandler::doPhysics();
        GameHandler::doPostStep();
        GlobalVariables::currentStep()++;
        SpriteHandler::AdvanceAnimation();
    }

#if DEBUG_BUILD
    static void DrawDebugInfo()
    {
        const auto backgroundPos = BackgroundHandler::GetBackgroundPosition();
        const auto playerPos = PlayerHandler::GetPlayer()->GetFinalPos();
        const auto absolutePos = BackgroundHandler::GetAbsolutePos(playerPos);
        std::stringstream ss;
        unsigned int currentBullets = GlobalVariables::GetCurrentPhase()->getNumActive();
        unsigned int maxBullets = GlobalVariables::GetMaxBullets();
        GlobalVariables::SetMaxBullets(std::max(maxBullets, currentBullets));

        ss << GlobalVariables::GetCurrentPhase()->getPhaseName()
        << "\nFPS: " << GetFPS()
        << "\nBullet Count: " << GlobalVariables::GetCurrentPhase()->getNumActive()
        << "\nMax.   Count: " << GlobalVariables::GetMaxBullets()
        << " \nSteps Elapsed: " << GlobalVariables::GetCurrentPhase()->getStepsElapsed()
        << "\nCurrent Graze: \n"
        << GlobalVariables::GetGrazeMetre()
        << "\n Current RNG Seed: \n" << RNGHandler::GetSeed()
        << " \nStage Coordinates: (" <<
            std::fixed << std::setprecision(2)
        << backgroundPos.x << "," << backgroundPos.y << ")"
            <<"\nPlayer Pos:\n"
           << "(" << playerPos.x << ", " << playerPos.y << ")"
           << "\n("
           << absolutePos.x << ", " << absolutePos.y
           << ")";
        DrawText(ss.str().c_str(), 0, 100, 30, RAYWHITE);
    }
#endif

    virtual void doDrawing() const
    {
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        SpriteHandler::DrawSprites();
        GameHandler::HandleHUD();
        InputHandler::UpdateInputsMenu();
        if (PauseHandler::GetPaused())
        {
            MenuHandler::HandleMenus();
        }
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    static void InitApplication()
    {
        ChangeDirectory(GetApplicationDirectory());
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        InitWindow(1280, 1280, "raylib");
        SetWindowMinSize(gameWidth, gameHeight);
        InitAudioDevice();
        InputHandler::Init();
        SpriteHandler::InitSprites(); //Need to initialise this after the window.
        SoundHandler::InitSounds();
        GlobalVariables::InitRenderTexture(gameWidth, gameHeight);
        SetTargetFPS(120);
        zoomFactor = GlobalVariables::GetZoomFactor();
        ConfigHandler::ReadFile();
        MenuHandler::InitMenus();
        BackgroundHandler::InitBackground();
        //letterboxSize.x = static_cast<float>(resizeValues[1]);
        //letterboxSize.y = static_cast<float>(resizeValues[2]);

        GameHandler::RestartGame();
        doStep();
        GameHandler::EndGame();
    }
};

class DefaultMainLoop : public MoreCompleteMainLoop
{
protected:
    void doDrawing() const override
    {
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        SpriteHandler::DrawSprites();
        GameHandler::HandleHUD();
        InputHandler::UpdateInputsMenu();
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
    public:
    void DoMainLoop() const final
    {
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            if (GetFPS() > 122)
            {
                SetTargetFPS(120);
            } else
            {
                SetTargetFPS(360);
            }
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();
        if (IsKeyPressed(KEY_PAGE_DOWN))
            GameHandler::NextPhase(true);
        doDrawing();
        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            PauseHandler::SetPause(true);
            MenuHandler::OpenMenu();
        } else
        {
            doStep();
        }
    }
};
class PausedMainLoop : public MoreCompleteMainLoop
{
protected:

    void doDrawing() const override
    {
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        if (GlobalVariables::GetIsInGame()) {
            SpriteHandler::DrawSprites();
            GameHandler::HandleHUD();
        }
        InputHandler::UpdateInputsMenu();
        MenuHandler::HandleMenus();
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    void DoMainLoop() const final
    {
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            ///DEBUG_highFramerate = !DEBUG_highFramerate;
            //DEBUG_highFramerate ? SetTargetFPS(360) : SetTargetFPS(120);
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();
        if (IsKeyPressed(KEY_PAGE_DOWN))
            GameHandler::NextPhase(true);
        doDrawing();
    };
};

class TitleCardMainLoop : public MoreCompleteMainLoop
{
protected:
    void doDrawing() const override
    {
        InputHandler::UpdateInputsMenu();
        SpriteHandler::ClearQueues();
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        DrawText(GlobalVariables::GetCurrentStage()->GetName().data(), 0, 0, 0, WHITE);
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    void DoMainLoop() const final
    {
        SpriteHandler::ClearQueues();
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            PauseHandler::SetPause(true);
            MenuHandler::OpenMenu();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            ///DEBUG_highFramerate = !DEBUG_highFramerate;
            //DEBUG_highFramerate ? SetTargetFPS(360) : SetTargetFPS(120);
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();
        if (IsKeyPressed(KEY_PAGE_DOWN))
        {
            CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
            GameHandler::NextPhase(true);
        }

        if (GlobalVariables::GetTitleCardStepsRemaining() <= 0)
        {
            SoundHandler::SetAllSoundPause(false);
            if (Player::GetIsDead())
                CurrentMainLoopHolder::SetMainLoop(CONTINUE_PROMPT_MAIN_LOOP);
            else
                CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
            return;
        }
        GlobalVariables::DecrementTitleCardStepsRemaining();
        doDrawing();
    };
};

class ContinuePromptMainLoop : public MoreCompleteMainLoop
{
protected:
    void doDrawing() const override
    {

        InputHandler::UpdateInputsMenu();
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        SpriteHandler::DrawSprites();
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        DrawText("continue ?", 33, 30, 0, WHITE);
        std::string countdownText = std::to_string(GlobalVariables::GetContinuePromptStepsRemaining() * 100 / 120);
        if (countdownText.length() > 2)
            countdownText.insert(countdownText.length() - 2, ".");
        else
            countdownText.insert(0, "0.");
        DrawText(countdownText.c_str(), 41, 130, 20, WHITE);
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    void DoMainLoop() const final
    {
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (GlobalVariables::GetIsWatchingReplay())
        {
            if (GlobalVariables::GetContinuesReplay() <= GlobalVariables::GetContinues())
            {
                GameHandler::EndReplay();
                return;
            }
        }
        if (GlobalVariables::GetIsWatchingReplay() || InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            ScoreHandler::resetScore();
            LifeHandler::resetLives();
            Player::respawn(PlayerHandler::GetPlayer()->GetPosition());
            GlobalVariables::SetContinuePromptStepsRemaining(1200);
            GlobalVariables::IncrementContinues();
            CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
            return;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_HYPER)) {
            SoundHandler::PlaySound(EXPLOSION_1_SHORT);
            GlobalVariables::DeclineContinue();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            ///DEBUG_highFramerate = !DEBUG_highFramerate;
            //DEBUG_highFramerate ? SetTargetFPS(360) : SetTargetFPS(120);
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();

        if (GlobalVariables::GetContinuePromptStepsRemaining() <= 0)
        {
            SoundHandler::SetAllSoundPause(false);
            CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP);
            CurrentMainLoopHolder::SetMainLoop(DEFAULT_MAIN_LOOP); //Doing it twice to set both the current and the previous loop. It makes sense!!
            GameHandler::RestartGame();
            return;
        }
        GlobalVariables::DecrementContinuePromptStepsRemaining();
        doDrawing();
    };
};

class DeadPlayerMainLoop : public MoreCompleteMainLoop
{
protected:
    void doDrawing() const override
    {

        InputHandler::UpdateInputsMenu();
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        SpriteHandler::DrawSprites();
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    void DoMainLoop() const final
    {
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            PauseHandler::SetPause(true);
            MenuHandler::OpenMenu();
        } else
        {
            doStep();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            ///DEBUG_highFramerate = !DEBUG_highFramerate;
            //DEBUG_highFramerate ? SetTargetFPS(360) : SetTargetFPS(120);
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();

        if (GlobalVariables::GetDeadPlayerStepsRemaining() <= 0)
        {
            SoundHandler::SetAllSoundPause(false);
            GlobalVariables::ResetDeadPlayerStepsRemaining();
            CurrentMainLoopHolder::SetMainLoop(CONTINUE_PROMPT_MAIN_LOOP);
            return;
        }
        GlobalVariables::DecrementDeadPlayerStepsRemaining();
        doDrawing();
    };
};


class GameOverMainLoop : public MoreCompleteMainLoop
{
protected:

    void doDrawing() const override
    {
        BeginTextureMode(*target);
        BeginScissorMode(0, 0, gameWidth, gameHeight); //To fix bleed in the bilinear filter...
        ClearBackground(BLACK);
        SpriteHandler::DrawSprites();
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        DrawText("game over", 33, 30, 0, WHITE);
        GameHandler::HandleHUD();
        InputHandler::UpdateInputsMenu();
        MenuHandler::HandleMenus();
        EndScissorMode();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        Vector2 realScreenSize = {static_cast<float>(gameWidth * *zoomFactor), static_cast<float>(gameHeight * *zoomFactor)};
        Vector2 realScreenCentre = {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2)};
        const int screenRotation = GlobalVariables::GetScreenRotation();
        if (screenRotation == 0 || screenRotation == 2)
            DrawRectangleLines(realScreenCentre.x-realScreenSize.x / 2 - 1, realScreenCentre.y-realScreenSize.y / 2 - 1, realScreenSize.x + 2, realScreenSize.y + 2, DARKGRAY);
        else
            DrawRectangleLines(realScreenCentre.x-realScreenSize.y / 2 - 1, realScreenCentre.y-realScreenSize.x / 2 - 1, realScreenSize.y + 2, realScreenSize.x + 2, DARKGRAY);
        DrawTexturePro(target->texture,
            {0, 0, static_cast<float>(target->texture.width), static_cast<float>(-target->texture.height)},
            {static_cast<float>(GetScreenWidth() / 2), static_cast<float>(GetScreenHeight() / 2), realScreenSize.x, realScreenSize.y},
            {static_cast<float>(target->texture.width * *zoomFactor / 2), static_cast<float>(target->texture.height * *zoomFactor / 2)},
            screenRotation * 90, WHITE);

#if DEBUG_BUILD
        DrawDebugInfo();
#endif
        EndDrawing();
    }
public:
    void DoMainLoop() const final
    {
        if (IsWindowResized())
            GlobalVariables::AdjustLetterbox();
        if (InputHandler::CheckInputsPressedMenu(INPUT_RESTART)) {
            GameHandler::RestartGame();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            ///DEBUG_highFramerate = !DEBUG_highFramerate;
            //DEBUG_highFramerate ? SetTargetFPS(360) : SetTargetFPS(120);
        }
        if (IsKeyPressed(KEY_ESCAPE))
            CloseWindow();
        if (IsKeyPressed(KEY_PAGE_DOWN))
            GameHandler::NextPhase(true);
        doDrawing();
    };
};

#endif //RAYLIB_STG_OTHERMAINLOOPS_H