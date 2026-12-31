//
// Created by n on 12/08/2026.
//

#ifndef RAYLIB_STG_MENUOPTIONS_H
#define RAYLIB_STG_MENUOPTIONS_H
#include <MenuList.h>
#include "PauseHandler.h"
#include "GameHandler.h"
#include "KeyNameDictionary.h"

class MenuOption
{
protected:
    std::string text = {};
public:
    MenuOption(const std::string& _text)
    {
        text = _text;
    }
    virtual ~MenuOption() = default;
    virtual std::string GetText()
    {
        return text;
    }
    virtual bool PressOK()
    {
        return false;
    };
    virtual bool PressLeft()
    {
        return false;
    };
    virtual bool PressRight()
    {
        return false;
    };

    virtual void Update()
    {
    }
    virtual MENUS GetDesiredMenu()
    {
        return MENU_MAIN;
    }
};

class ResumeOption : public MenuOption
{
    public:
    ResumeOption() : MenuOption("resume"){};
    bool PressOK() override
    {
        PauseHandler::SetPause(false);
        return false;
    }
};

class RestartOption : public MenuOption
{
public:
    RestartOption() : MenuOption("restart"){};
    bool PressOK() override
    {
        GameHandler::RestartGame(GlobalVariables::GetLastStartingStageIndex(), GlobalVariables::GetLastStartingPhaseIndex());
        return false;
    }
};

class StartOption : public MenuOption {
public:
    StartOption() : MenuOption("start"){};
    bool PressOK() override
    {
        GlobalVariables::SetIsArcade(true);
        GameHandler::RestartGame();
        return false;
    }
};

class QuitOption : public MenuOption
{
public:
    QuitOption() : MenuOption("quit"){};
    bool PressOK() override
    {
        ConfigHandler::WriteFile();
        //CloseWindow();
        exit(0);
        return false;
    }
};

class SoundVolumeOption : public MenuOption
{
private:
    unsigned char effectVolume = 100;
public:
    SoundVolumeOption() : MenuOption("effect volume: ")
    {
        effectVolume = GlobalVariables::GetEffectVolume();
        text = text.append(std::to_string(effectVolume));
    };
    bool PressRight() override
    {
        effectVolume = std::min(effectVolume + 10, 100);
        text = "effect volume: ";
        text = text.append(std::to_string(effectVolume));
        //SoundHandler::SetAllSoundVolume(static_cast<float>(soundVolume) / 100);
        GlobalVariables::SetEffectVolume(effectVolume);
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        ConfigHandler::WriteFile();
        return false;
    }

    bool PressLeft() override
    {
        effectVolume = std::max(effectVolume - 10, 0);
        text = "effect volume: ";
        text = text.append(std::to_string(effectVolume));
        //SoundHandler::SetAllSoundVolume(static_cast<float>(soundVolume) / 100);
        GlobalVariables::SetEffectVolume(effectVolume);
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        ConfigHandler::WriteFile();
        return false;
    }
};
class MusicVolumeOption : public MenuOption
{
private:
    unsigned char musicVolume = 100;
public:
    MusicVolumeOption() : MenuOption("music volume: ")
    {
        musicVolume = GlobalVariables::GetMusicVolume();
        text = text.append(std::to_string(musicVolume));
    };
    bool PressRight() override
    {
        musicVolume = std::min(musicVolume + 10, 100);
        text = "music volume: ";
        text = text.append(std::to_string(musicVolume));
        MusicHandler::SetMusicVolume(musicVolume);
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        ConfigHandler::WriteFile();
        return false;
    }

    bool PressLeft() override
    {
        musicVolume = std::max(musicVolume - 10, 0);
        text = "music volume: ";
        text = text.append(std::to_string(musicVolume));
        MusicHandler::SetMusicVolume(musicVolume);
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        ConfigHandler::WriteFile();
        return false;
    }
};

class ScreenFilterOption : public MenuOption
{
private:
    RenderTexture2D* renderTexture;
    int textureFilter;
public:
    ScreenFilterOption() : MenuOption("screen filter: ")
    {
        renderTexture = GlobalVariables::GetRenderTexture();
        textureFilter = GlobalVariables::GetTextureFilter();
        if (textureFilter == 1)
            text = text.append("bilinear");
        else
            text = text.append("point");
    }
    bool PressRight() override
    {
        text = "screen filter: ";
        if (textureFilter == 0)
        {
            textureFilter = 1;
            text = text.append("bilinear");
        }
        else
        {
            textureFilter = 0;
            text = text.append("point");
        }
        GlobalVariables::SetRenderTextureFilter(textureFilter);
        SoundHandler::PlaySound(EXPLOSION_2);
        return false;
    }

    bool PressLeft() override
    {
        return PressRight();
    }
};

class ScreenRotationOption : public MenuOption
{
private:
    int screenRotation;
public:
    ScreenRotationOption () : MenuOption("screen rotation: ")
    {
        screenRotation = GlobalVariables::GetScreenRotation();
        text = text.append(std::to_string(screenRotation * 90));
    };
    bool PressRight() override
    {
        text = "screen rotation: ";
        GlobalVariables::SetScreenRotation(++screenRotation);
        screenRotation = GlobalVariables::GetScreenRotation();
        text = text.append(std::to_string(screenRotation * 90));
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        return false;
    }

    bool PressLeft() override
    {
        screenRotation--;
        text = "screen rotation: ";
        GlobalVariables::SetScreenRotation(screenRotation);
        screenRotation = GlobalVariables::GetScreenRotation();
        text = text.append(std::to_string(screenRotation * 90));
        SoundHandler::PlaySound(0, EXPLOSION_2, false);
        return false;
    }
};

class ToggleFullscreenOption : public MenuOption
{
public:
    ToggleFullscreenOption() : MenuOption("toggle fullscreen") {};
    bool PressOK() override
    {
        ToggleFullscreen();
        GlobalVariables::AdjustLetterbox();
        return false;
    }
};

class ControlRebindOption : public MenuOption
{
private:
    size_t selectedBind = 0;
    std::shared_ptr<GameInput> gameInput = nullptr;
    bool isGamepad = false;
    bool waitingForGamepadRelease = false;
public:
    ControlRebindOption(const std::shared_ptr<GameInput>& input, const bool _isGamepad = false) : MenuOption(input->name)
    {
        gameInput = input;
        text = text.append(":");
        isGamepad = _isGamepad;
    };

    std::vector<std::string_view> GetBinds()
    {
        std::vector<std::string_view> binds = {};
        text = gameInput->name;
        if (isGamepad)
        {
            for (const auto k : gameInput->buttons)
            {
                binds.emplace_back(GetMyButtonName(k.b));
            }
            return binds;
        }
        for (const auto k : gameInput->keys)
        {
            binds.emplace_back(GetMyKeyName(k.k));
        }
        return binds;
    }

    [[nodiscard]] int GetSelectedBind() const
    {
        return static_cast<int>(selectedBind);
    }

    void SetSelectedBind(const int _bind)
    {
        selectedBind = _bind;
    }

    bool PressRight() override
    {
        ++selectedBind %= GetBinds().size();
        return false;
    }

    bool PressLeft() override
    {
        if (selectedBind < 1)
            selectedBind = GetBinds().size() - 1;
        else
            selectedBind--;
        return false;
    }

    bool PressOK() override
    {
        selectedBind = 0;
        return false;
    }

   bool HandleRebinding() //return true to finish rebinding
    {
        if (isGamepad)
            return HandleRebindingGamepad();
        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            for (int j = 0; j < gameInput->keys.size(); j++)
            {
                if (j != selectedBind && gameInput->keys.at(j).k != 0)
                {
                    InputHandler::SetKeyBind(gameInput, selectedBind, static_cast<KeyboardKey>(0));
                    return true;
                }
            }
            return true;
        }
        if (const int keyPressed = GetKeyPressed(); keyPressed != 0)
        {
            for (int l = 0; l < INPUT_COUNT ;l++)
            {
                for (auto keyList = InputHandler::GetGameInputKeys(static_cast<INPUTS>(l)); const auto& key : keyList)
                {
                    if (key == keyPressed)
                    {
                        return true;
                    }
                }
            }
            InputHandler::SetKeyBind(gameInput, selectedBind, static_cast<KeyboardKey>(keyPressed));
            return true;
        }
        return false;
    }

    void WaitForGamepadRelease() //Hacky way to avoid the fire key immediately being read as a new button bind; the keyboard equivalent has a built-in queue that fixes this.
    {
        waitingForGamepadRelease = true;
    }

private:
    bool HandleRebindingGamepad() //return true to finish rebinding
    {
        if (waitingForGamepadRelease)
        {
            if (GetGamepadButtonPressed() == 0)
                waitingForGamepadRelease = false;
            return false;
        }
        if (InputHandler::CheckInputsPressedMenu(INPUT_MENU))
        {
            for (int j = 0; j < gameInput->buttons.size(); j++)
            {
                if (j != selectedBind && gameInput->buttons.at(j).b != 0)
                {
                    InputHandler::SetButtonBind(gameInput, selectedBind, static_cast<GamepadButton>(0));
                    return true;
                }
            }
            return true;
        }
        if (const int buttonPressed = GetGamepadButtonPressed(); buttonPressed != 0)
        {
            for (int l = 0; l < INPUT_COUNT; l++)
            {
                for (auto& buttonList = InputHandler::GetGameInputList()->at(l)->buttons; const auto& button : buttonList)
                {
                    if (button.b == buttonPressed)
                    {
                        std::cout << "Duplicate bind!" << std::endl;
                        return true;
                    }
                }
            }
            InputHandler::SetButtonBind(gameInput, selectedBind, static_cast<GamepadButton>(buttonPressed));
            return true;
        }
        return false;
    }
};

class ControlMenuEnterOption : public MenuOption
{
public:
    ControlMenuEnterOption() : MenuOption("controls"){}
    bool PressOK() override
    {
        return true;
    };
    MENUS GetDesiredMenu() override
    {
        return MENU_CONTROL_DEVICE_SELECTION;
    }
};

class ControlDeviceSelectionMenuOptionKeyboard : public MenuOption
{
public:
    ControlDeviceSelectionMenuOptionKeyboard() : MenuOption("keyboard") {}
    MENUS GetDesiredMenu() override
    {
        return MENU_CONTROLS;
    }

    bool PressOK() override
    {
        return true;
    }
};

class ControlDeviceSelectionMenuOptionGamepad : public MenuOption
{
public:
    ControlDeviceSelectionMenuOptionGamepad() : MenuOption("gamepad") {}
    MENUS GetDesiredMenu() override
    {
        return MENU_CONTROLS_GAMEPAD;
    }

    bool PressOK() override
    {
        return true;
    }
};

class ReplayOption : public MenuOption {
public:
    ReplayOption(const std::string& _text = "replays") : MenuOption(_text){}
    bool PressOK() override
    {
        return true;
    };
    MENUS GetDesiredMenu() override
    {
        return MENU_REPLAYS;
    }
};

class EndReplayOption : public MenuOption {
public:
    EndReplayOption() : MenuOption("end replay"){}
    bool PressOK() override
    {
        GameHandler::EndReplay();
        return true;
    };
    MENUS GetDesiredMenu() override
    {
        return MENU_MAIN;
    }
};

class EndRunOption : public MenuOption {
public:
    EndRunOption() : MenuOption("end run"){}
    bool PressOK() override
    {
        GameHandler::EndReplay(false);
        return true;
    };
    MENUS GetDesiredMenu() override
    {
        return MENU_MAIN;
    }
};


class SaveReplayOption : public MenuOption {
public:
    SaveReplayOption() : MenuOption("save replay"){}
    bool PressOK() override
    {
        ReplayHandler::WriteToFile();
        return true;
    };
    MENUS GetDesiredMenu() override
    {
        return MENU_MAIN;
    }
};

class SaveReplayOptionResultScreen : public SaveReplayOption {
public:
    MENUS GetDesiredMenu() override
    {
        return MENU_RESULT_SCREEN;
    }
};

class ReplayFileOption : public MenuOption
{
private:
    const unsigned short int index;
public:
    ReplayFileOption(const unsigned short int _index, const std::string &text) : MenuOption(text), index(_index) {};
    bool PressOK() override
    {
        auto replayMetadata = ReplayHandler::ReadReplayMetadata(index);
        GameHandler::RestartGame(replayMetadata.GetStartingStage(), replayMetadata.GetStartingPhase());
        InputHandler::SetInputHandler(REPLAY_INPUT_HANDLER);
        GlobalVariables::SetIsWatchingReplay(true);
        ReplayHandler::ReadFromFile(index);
        PauseHandler::SetPause(false);
        return false;
    }

    MENUS GetDesiredMenu() override
    {
        return MENU_MAIN;
    }
};

class PracticeModeMenuEnterOption : public MenuOption
{
    public:
    PracticeModeMenuEnterOption() : MenuOption("practice"){}
    bool PressOK() override
    {
        return true;
    }
    MENUS GetDesiredMenu() override
    {
        return MENU_PRACTICE;
    }
};

class PracticeModeMenuOptionBase : public MenuOption
{
protected:
    int selectedStage = 0;
    int selectedPhase = 0;
public:
    PracticeModeMenuOptionBase(const std::string& _text) : MenuOption(_text){}
    virtual int GetDesiredStage()
    {
        return -1;
    }
    virtual int GetDesiredPhase()
    {
        return -1;
    }
    void SetDesiredStage(const int _stage)
    {
        selectedStage = _stage;
        selectedPhase = 0;
        UpdateText();
    }
    void SetDesiredPhase(const int _phase)
    {
        selectedPhase = _phase;
        UpdateText();
    }
    virtual void UpdateText()=0;
};

class StageSelectOption : public PracticeModeMenuOptionBase
{
public:
    StageSelectOption() : PracticeModeMenuOptionBase("stage")
    {
        selectedStage = (selectedStage + GlobalVariables::GetStageCount()) % GlobalVariables::GetStageCount();
        StageSelectOption::UpdateText();
    }
    int GetDesiredStage() override
    {
        return selectedStage;
    }
    void UpdateText() override
    {
        text = GlobalVariables::GetStage(selectedStage).get()->GetName();
    }
    bool PressLeft() override
    {
        selectedStage = (selectedStage - 1 + GlobalVariables::GetStageCount()) % GlobalVariables::GetStageCount();
        UpdateText();
        return true;
    }
    bool PressRight() override
    {
        selectedStage = (selectedStage + 1) % GlobalVariables::GetStageCount();
        UpdateText();
        return true;
    }
};

class PhaseSelectOption : public PracticeModeMenuOptionBase
{
public:
    PhaseSelectOption() : PracticeModeMenuOptionBase("phase")
    {
        PhaseSelectOption::UpdateText();
    }
    int GetDesiredPhase() override
    {
        return selectedPhase;
    }
    void UpdateText() override
    {
        text = GlobalVariables::GetPhaseName(GlobalVariables::GetStage(selectedStage)->GetPhase(selectedPhase));
    }
    bool PressLeft() override
    {
        selectedPhase = (selectedPhase - 1 + GlobalVariables::GetStage(selectedStage)->GetPhaseCount()) % GlobalVariables::GetStage(selectedStage)->GetPhaseCount();
        UpdateText();
        return true;
    }
    bool PressRight() override
    {
        selectedPhase = (selectedPhase + 1) % GlobalVariables::GetStage(selectedStage)->GetPhaseCount();
        UpdateText();
        return true;
    }
};
#endif //RAYLIB_STG_MENUOPTIONS_H