//
// Created by n on 06/12/2026.
//

#ifndef RAYLIB_STG_CHECKPLAYERCOLLISION_H
#define RAYLIB_STG_CHECKPLAYERCOLLISION_H
#include "DamageHandler.h"

inline void CheckPlayerCollision(const Rectangle _collider)
{
    if (CheckCollisionPointRec(PlayerHandler::GetPlayer().get()->GetFinalPos(), _collider))
        DamageHandler::hitPlayer();
}
#endif //RAYLIB_STG_CHECKPLAYERCOLLISION_H