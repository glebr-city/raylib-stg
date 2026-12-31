//
// Created by n on 12/08/2026.
//

#ifndef RAYLIB_STG_MENUHANDLER_H
#define RAYLIB_STG_MENUHANDLER_H
#include <array>
#include <cstdint>
#include <memory>

#include "MenuList.h"
#include "MenuOptions.h"
#include "Menus.h"



class MenuHandler
{
private:
    static constexpr unsigned char OPTION_COUNT = 5;
    static size_t lastSelectedMenu;
    static std::array<std::unique_ptr<Menu>, MENU_COUNT> menus;
public:

    static void InitMenus()
    {
        menus = {
            std::make_unique<MainMenu>(),
            std::make_unique<ReplayMenu>(),
            std::make_unique<ControlMenu>(),
            std::make_unique<ControlMenuGamepad>(),
            std::make_unique<ControlDeviceSelectionMenu>(),
            std::make_unique<ResultScreenMenu>(),
            std::make_unique<PracticeModeMenu>(),
        };

        for (const auto &i : menus)
        {
            i->InitMenu();
        }
    }

    static void HandleMenus()
    {
        if (GlobalVariables::GetSelectedMenu() != lastSelectedMenu)
            SwitchMenu(static_cast<MENUS>(GlobalVariables::GetSelectedMenu()));
        if (!menus.at(GlobalVariables::GetSelectedMenu())->HandleMenu())
            SwitchMenu(menus.at(GlobalVariables::GetSelectedMenu())->GetDesiredMenu());
    }

    static void OpenMenu()
    {
        menus.at(GlobalVariables::GetSelectedMenu())->OpenMenu();
    }

    static void SwitchMenu(const MENUS _menu)
    {
        /*if (_menu == selectedMenu)
            return;*/
        GlobalVariables::SwitchMenu(_menu);
        lastSelectedMenu = GlobalVariables::GetSelectedMenu();
        OpenMenu();
        return;
    }
};
#endif //RAYLIB_STG_MENUHANDLER_H