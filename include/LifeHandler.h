//
// Created by g on 15/02/2026.
//

#ifndef RAYLIB_STG_LIFEHANDLER_H
#define RAYLIB_STG_LIFEHANDLER_H


class LifeHandler {
private:
    static int currentLives;
    static constexpr int maxLives = 9;
    static constexpr int startingLives = 9;
    static bool hasEXShield;
public:
    static void resetLives() {
        currentLives = startingLives;
        hasEXShield = false;
    }
    static int GetCurrentLives() {
        return currentLives;
    }
    static bool canSpawnPlayer() {
        if (hasEXShield)
        {
            hasEXShield = false;
            return true;
        }
        if (currentLives <= 0)
            return false;
        currentLives--;
        return true;
    }
    static void AddLife()
    {
        if (currentLives < maxLives)
        {
            currentLives++;
        }
        else
            hasEXShield = true;
    }

    static bool GetHasEXShield()
    {
        return hasEXShield;
    }
};
#endif //RAYLIB_STG_LIFEHANDLER_H