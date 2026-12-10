//
// Created by n on 09/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE5_H
#define RAYLIB_STG_BOSS4PHASE5_H
#include "Boss4Phase1.h"

class Boss4Phase5 : public Boss4Phase1
{
    static constexpr int PHASE_5_HEALTH = 120;
    static constexpr int PHASE_5_TIME = 3700;
    static constexpr Boss4::BOSS_4_PHASES PHASE_5_BOSS_PHASE = Boss4::PHASE_5;
public:
    Boss4Phase5()
    : Boss4Phase1("Boss4Phase4", PHASE_5_HEALTH, PHASE_5_TIME, PHASE_5_BOSS_PHASE, 4, Boss4::PRE_FIGHT) {}
};
#endif //RAYLIB_STG_BOSS4PHASE5_H