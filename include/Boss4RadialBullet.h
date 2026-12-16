//
// Created by g on 15/12/2026.
//

#ifndef RAYLIB_STG_BOSS4RADIALBULLET_H
#define RAYLIB_STG_BOSS4RADIALBULLET_H
#include "RadialBullet1.h"

class Boss4RadialBullet : public RadialBullet1 {
private:
    bool checkOutOfBounds() final {
        if (position.x < -150 || position.x > 270 || position.y < -250 || position.y > 330)
        {
            return true;
        }
        return false;
    }
};
#endif //RAYLIB_STG_BOSS4RADIALBULLET_H