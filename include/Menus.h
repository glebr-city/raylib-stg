//
// Created by n on 14/08/2026.
//

#ifndef RAYLIB_STG_MENUS_H
#define RAYLIB_STG_MENUS_H
#include "MenuOptions.h"

class Menu
{
protected:
    std::vector<std::unique_ptr<MenuOption>> menuOptions;
    size_t selectedOption = 0;
    MENUS desiredMenu = MENU_MAIN;
    Menu() = default;
public:
    virtual ~Menu() = default;
    virtual void InitMenu() = 0;
    virtual bool HandleMenu() { return true; }; //Return false to return to the main menu.
    virtual void OpenMenu(){};
    virtual MENUS GetDesiredMenu()
    {
        return desiredMenu;
    }
};

class MainMenu : public Menu
{

public:
    void InitMenu() override
    {
        OpenMenu();
        /*
        menuOptions.emplace_back(std::make_unique<ResumeOption>());
        menuOptions.emplace_back(std::make_unique<RestartOption>());
        menuOptions.emplace_back(std::make_unique<ReplayOption>());
        menuOptions.emplace_back(std::make_unique<ReplayOption>());
        menuOptions.emplace_back(std::make_unique<ControlMenuEnterOption>());
        menuOptions.emplace_back(std::make_unique<SoundVolumeOption>());
        menuOptions.emplace_back(std::make_unique<ScreenFilterOption>());
        menuOptions.emplace_back(std::make_unique<ScreenRotationOption>());
        menuOptions.emplace_back(std::make_unique<QuitOption>());
        */
    }

    bool HandleMenu() override
    {
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        for (int i = 0; i < menuOptions.size(); i++)
        {
            if (i == selectedOption)
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*10, 10, WHITE);
            else
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*10, 10, {255, 255, 255, 100});
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            selectedOption = 0;
            if (GlobalVariables::GetIsInGame())
                PauseHandler::SetPause(false);
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption++ >= menuOptions.size() - 1)
                selectedOption = 0;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption-- == 0)
                selectedOption = menuOptions.size() - 1;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            if (menuOptions.at(selectedOption)->PressOK())
            {
                desiredMenu = menuOptions.at(selectedOption)->GetDesiredMenu();
                return false;
            }
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_LEFT))
        {
            menuOptions.at(selectedOption)->PressLeft();
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_RIGHT))
        {
            menuOptions.at(selectedOption)->PressRight();
        }
        return true;
    }

    void OpenMenu() override
    {
        menuOptions.clear();
        selectedOption = 0;
        if (GlobalVariables::GetIsInGame()) {
            menuOptions.emplace_back(std::make_unique<ResumeOption>());
            if (!GlobalVariables::GetIsWatchingReplay())
                menuOptions.emplace_back(std::make_unique<RestartOption>());
        } else {
            menuOptions.emplace_back(std::make_unique<StartOption>());
        }
        menuOptions.emplace_back(std::make_unique<PracticeModeMenuEnterOption>());
        if (GlobalVariables::GetIsInGame() && !GlobalVariables::GetIsWatchingReplay())
            menuOptions.emplace_back(std::make_unique<EndRunOption>());
        menuOptions.emplace_back(std::make_unique<ReplayOption>());
        if (GlobalVariables::GetIsWatchingReplay()) {
            menuOptions.emplace_back(std::make_unique<EndReplayOption>());
        }
        else {
            if (GlobalVariables::GetIsInGame())
                menuOptions.emplace_back(std::make_unique<SaveReplayOption>());
        }
        menuOptions.emplace_back(std::make_unique<ControlMenuEnterOption>());
        menuOptions.emplace_back(std::make_unique<SoundVolumeOption>());
        menuOptions.emplace_back(std::make_unique<MusicVolumeOption>());
        menuOptions.emplace_back(std::make_unique<ScreenFilterOption>());
        menuOptions.emplace_back(std::make_unique<ScreenRotationOption>());
        menuOptions.emplace_back(std::make_unique<ToggleFullscreenOption>());
        menuOptions.emplace_back(std::make_unique<QuitOption>());
    }
};

class ReplayMenu : public Menu {
public:
    void InitMenu() override{};
    void OpenMenu() override {
        menuOptions.clear();
        ReplayHandler::FindReplayFiles();
        const auto replayFilePaths = ReplayHandler::GetReplayFilePaths();
        if (replayFilePaths->empty())
            return;
        unsigned short int i = 0;
        for (auto replayFilePath : *replayFilePaths) {
            auto replayMetadata = ReplayHandler::ReadReplayMetadata(i);
            std::stringstream ss;
            if (!replayMetadata.GetIsArcade())
                ss << "(p)";
            ss << GetScoreString(replayMetadata.GetScore()) << '\n';
            const auto endingReached = replayMetadata.GetEnding();
            std::string stageReachedText;
            if (endingReached > 0)
                stageReachedText = " end" + std::to_string(endingReached);
            else
                stageReachedText = " st" + std::to_string(replayMetadata.GetStage() + 1);
            std::string continueCountText;
            if (const auto continuesUsed = replayMetadata.GetContinuesUsed(); continuesUsed == 0) {
                if (endingReached == 0)
                    continueCountText = "0c";
                else
                    continueCountText = "0c!";
            }
            else if (continuesUsed < 255)
                continueCountText = std::to_string(continuesUsed) + "c";
            else
                continueCountText = ">254c";

            ss << continueCountText << stageReachedText;
            menuOptions.emplace_back(std::make_unique<ReplayFileOption>(i, ss.str()));
            i++;
        }
    }

    bool HandleMenu() override{
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        if (menuOptions.empty())
            DrawText("no replays found", 0, 10, 10, {255, 255, 255, 100});
        for (int i = 0; i < menuOptions.size(); i++)
        {
            if (i == selectedOption)
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*25 - static_cast<int>(selectedOption)*25, 10, WHITE);
            else
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*25 - static_cast<int>(selectedOption)*25, 10, {255, 255, 255, 100});
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption++ >= menuOptions.size() - 1)
                selectedOption = 0;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP)) {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption-- == 0)
                selectedOption = menuOptions.size() - 1;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            if (menuOptions.empty())
                return true;
            menuOptions.at(selectedOption)->PressOK();
            desiredMenu = menuOptions.at(selectedOption)->GetDesiredMenu();
            return false;
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_HYPER) || InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            return false;
        }
        return true;
    };
};

class ControlDeviceSelectionMenu : public Menu
{
    void InitMenu() override
    {
        menuOptions.emplace_back(std::make_unique<ControlDeviceSelectionMenuOptionKeyboard>());
        menuOptions.emplace_back(std::make_unique<ControlDeviceSelectionMenuOptionGamepad>());
    };
    bool HandleMenu() override
    {
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        for (int i = 0; i < menuOptions.size(); i++)
        {
            if (i == selectedOption)
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*10, 10, WHITE);
            else
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*10, 10, {255, 255, 255, 100});
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
            return false;
        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            if (menuOptions.at(selectedOption)->PressOK())
            {
                desiredMenu = menuOptions.at(selectedOption)->GetDesiredMenu();
                return false;
            }
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption++ >= menuOptions.size() - 1)
                selectedOption = 0;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption-- == 0)
                selectedOption = menuOptions.size() - 1;
        }
        return true;
    }
};


class ControlMenu : public Menu
{
protected:
    std::vector<std::unique_ptr<ControlRebindOption>> menuOptions;
    bool isFocused = false;
    bool isRebinding = false;
public:
    void InitMenu() override
    {
        int yPos = 0;
        for (auto& i : *InputHandler::GetGameInputList())
        {
            menuOptions.emplace_back(std::make_unique<ControlRebindOption>(i));
            yPos += 10;
        }
    }

        bool HandleMenu() override
    {
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});
        int yCount = 0;
        for (size_t i = selectedOption; i < menuOptions.size(); i++)
        {
            const size_t real_i = i % menuOptions.size(); //To draw an infinite menu~
            int xOffset = 0;
            auto binds  = menuOptions.at(real_i)->GetBinds();
            Color colour = {255, 255, 255, 100};
            if (real_i == selectedOption)
            {
                colour = WHITE;
            }
            DrawText(menuOptions.at(real_i)->GetText().c_str(), 0, 10 + yCount*30, 10, colour);
            if (isFocused)
            {
                for (int j = 0; j < binds.size(); j++)
                {
                    if (real_i == selectedOption && j == menuOptions.at(real_i)->GetSelectedBind())
                    {
                        if (isRebinding)
                            DrawText("?", xOffset, 10 + yCount*30 + 10, 10, WHITE);
                        else
                            DrawText(binds.at(j).data(), xOffset, 10 + yCount*30 + 10, 10, WHITE);
                    }
                    else
                        DrawText(binds.at(j).data(), xOffset, 10 + yCount*30 + 10, 10, {255, 255, 255, 100});
                    xOffset += 5 + MeasureText(binds.at(j).data(), 10);
                }
            } else
            {
                for (auto bind : binds)
                {
                    DrawText(bind.data(), xOffset, 10 + yCount*30 + 10, 10, {255, 255, 255, 100});
                    xOffset += 5 + MeasureText(bind.data(), 10);
                }
            }
            yCount++;
        }

        if (isRebinding)
        {
            if (menuOptions.at(selectedOption)->HandleRebinding())
                isRebinding = false;
            return true;
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            if (isFocused)
            {
                isFocused = false;
                isRebinding = false;
                return true;
            }
            ConfigHandler::WriteFile();
            return false;
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            if (!isFocused)
            {
                SoundHandler::PlaySound(THUMP_1);
                if (selectedOption++ >= menuOptions.size() - 1)
                    selectedOption = 0;
            }
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP))
        {
            if (!isFocused)
            {
                SoundHandler::PlaySound(THUMP_1);
                if (selectedOption-- == 0)
                    selectedOption = menuOptions.size() - 1;
            }
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            if (!isFocused)
            {
                isFocused = true;
                menuOptions.at(selectedOption)->PressOK();
            } else
            {
                menuOptions.at(selectedOption)->WaitForGamepadRelease();
                isRebinding = true;
            }
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_HYPER))
        {
            if (isFocused)
                isFocused = false;
            else
            {
                ConfigHandler::WriteFile();
                return false;
            }
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_LEFT) && isFocused)
        {
            menuOptions.at(selectedOption)->PressLeft();
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_RIGHT) && isFocused)
        {
            menuOptions.at(selectedOption)->PressRight();
        }
        return true;
    }
};

class ControlMenuGamepad : public ControlMenu
{
    void InitMenu() override
    {
        int yPos = 0;
        for (auto& i : *InputHandler::GetGameInputList())
        {
            menuOptions.emplace_back(std::make_unique<ControlRebindOption>(i, true));
            yPos += 10;
        }
    }
};

class ResultScreenMenu : public Menu {
private:
    bool hasSavedReplay = false; //In actuality, pressing "OK" at all sets this to "true"!
public:
    void InitMenu() override {

    }
    void OpenMenu() override {
        MusicHandler::StopMusic();
        SoundHandler::StopAllSounds();
        selectedOption = 0;
        menuOptions.clear();
        if (GlobalVariables::GetIsWatchingReplay())
            hasSavedReplay = true;
        if (!hasSavedReplay)
            menuOptions.emplace_back(std::make_unique<SaveReplayOptionResultScreen>());
        menuOptions.emplace_back(std::make_unique<EndRunOption>());
    }
    bool HandleMenu() override {
        std::stringstream ss;
        if (GlobalVariables::GetIsArcade())
            ss << "arcade mode";
        else
            ss << "practice mode";
        ss << '\n' << GetScoreString(ScoreHandler::GetScore()) << '\n';
        const auto endingReached = GlobalVariables::GetEndingReached();
        std::string stageReachedText;
        std::string congratulationText;
        if (endingReached > 0) {
            congratulationText = "congratulations!";
            stageReachedText = "reached ending " + std::to_string(endingReached);
        }
        else {
            congratulationText = "    game over";
            stageReachedText = "reached stage " + std::to_string(GlobalVariables::GetCurrentStageIndex() + 1);
        }
        std::string continueCountText;
        const auto continuesUsed = GlobalVariables::GetContinues();
        if (continuesUsed == 0) {
            if (endingReached == 0)
                continueCountText = "no continues";
            else
            {
                if (DamageHandler::GetHitsTaken() == 0)
                    continueCountText = "no damage!";
                else
                    continueCountText = "no continues!";
            }
        }
        else if (continuesUsed == 1)
            continueCountText = "1 continue";
        else if (continuesUsed < 255)
            continueCountText = std::to_string(continuesUsed) + " continues";
        else
            continueCountText = ">254 continues";
        ss << '\n' << continueCountText << '\n' << stageReachedText;
        DrawText(congratulationText.c_str(), 19, 0, 10, GRAY);
        DrawText(ss.str().c_str(), 0, 30, 10, WHITE);
        if (hasSavedReplay)
            DrawText("replay saved", 24, 170, 10, GRAY);


        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});

        for (int i = 0; i < menuOptions.size(); i++)
        {
            if (i == selectedOption)
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 100 + i*15, 10, WHITE);
            else
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 100 + i*15, 10, {255, 255, 255, 100});
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption++ >= menuOptions.size() - 1)
                selectedOption = 0;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP)) {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption-- == 0)
                selectedOption = menuOptions.size() - 1;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            menuOptions.at(selectedOption)->PressOK();
            desiredMenu = menuOptions.at(selectedOption)->GetDesiredMenu();
            if (desiredMenu != MENU_MAIN)
                hasSavedReplay = true;
            else
                hasSavedReplay = false;
            return false;
        }
        return true;
    }
};

class PracticeModeMenu : public Menu {
private:
    void updateOptions() const
    {
        int desiredStage = -1;
        int desiredPhase = -1;
        if (const int desiredStageOption = menuOptions.at(selectedOption)->GetDesiredStage(); desiredStageOption != -1)
            desiredStage = desiredStageOption;
        if (const int desiredPhaseOption = menuOptions.at(selectedOption)->GetDesiredPhase(); desiredPhaseOption != -1)
            desiredPhase = desiredPhaseOption;
        if (desiredStage != -1)
        {
            for (const auto& option : menuOptions)
            {
                option->SetDesiredStage(desiredStage);
                option->SetDesiredPhase(0);
            }
            return;
        }
        if (desiredPhase != -1)
        {
            for (const auto& option : menuOptions)
            {
                option->SetDesiredPhase(desiredPhase);
            }
        }
    }
protected:
    std::vector<std::unique_ptr<PracticeModeMenuOptionBase>> menuOptions;
public:
    void InitMenu() override {
        menuOptions.emplace_back(std::make_unique<StageSelectOption>());
        menuOptions.emplace_back(std::make_unique<PhaseSelectOption>());
    }
    void OpenMenu() override {

    }
    bool HandleMenu() override {
        DrawRectangle(0, 0, gameWidth, gameHeight, {30, 30, 30, 100});

        for (int i = 0; i < menuOptions.size(); i++)
        {
            if (i == selectedOption)
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*30, 10, WHITE);
            else
                DrawText(menuOptions.at(i)->GetText().c_str(), 0, 10 + i*30, 10, {255, 255, 255, 100});
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_DOWN))
        {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption++ >= menuOptions.size() - 1)
                selectedOption = 0;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_UP)) {
            SoundHandler::PlaySound(THUMP_1);
            if (selectedOption-- == 0)
                selectedOption = menuOptions.size() - 1;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_HYPER))
        {
            desiredMenu = MENU_MAIN;
            return false;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_LEFT))
        {
            menuOptions.at(selectedOption)->PressLeft();
            updateOptions();
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_RIGHT))
        {
            menuOptions.at(selectedOption)->PressRight();
            updateOptions();
        }

        if (InputHandler::CheckInputsPressedMenu(INPUT_FIRE))
        {
            desiredMenu = MENU_MAIN;
            int desiredStage = 0;
            int desiredPhase = 0;
            for (const auto& menuOption : menuOptions)
            {
                if (const int desiredStageOption = menuOption->GetDesiredStage(); desiredStageOption != -1)
                    desiredStage = desiredStageOption;
                if (const int desiredPhaseOption = menuOption->GetDesiredPhase(); desiredPhaseOption != -1)
                    desiredPhase = desiredPhaseOption;
            }
            GlobalVariables::SetIsArcade(false);
            GameHandler::EndReplay(false);
            GameHandler::RestartGame(desiredStage, desiredPhase);
            return false;
        }
        return true;
    }
};
#endif //RAYLIB_STG_MENUS_H