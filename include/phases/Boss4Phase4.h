//
// Created by g on 08/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE4_H
#define RAYLIB_STG_BOSS4PHASE4_H
#include "Boss4Phase1.h"

class Boss4Phase4 : public Boss4Phase1
{
    static constexpr int PHASE_4_HEALTH = 120;
    static constexpr int PHASE_4_TIME = 3700;
    static constexpr Boss4::BOSS_4_PHASES PHASE_4_BOSS_PHASE = Boss4::PHASE_4;
public:
    Boss4Phase4()
    : Boss4Phase1("Boss4Phase4", PHASE_4_HEALTH, PHASE_4_TIME, PHASE_4_BOSS_PHASE, 3, Boss4::PRE_FIGHT) {}
};
#endif //RAYLIB_STG_BOSS4PHASE4_H