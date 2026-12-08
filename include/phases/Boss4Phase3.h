//
// Created by n on 04/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE3_H
#define RAYLIB_STG_BOSS4PHASE3_H
#include "Boss4Phase1.h"

class Boss4Phase3 : public Boss4Phase1
{
    static constexpr int PHASE_3_HEALTH = 40;
    static constexpr int PHASE_3_TIME = 3700;
    static constexpr Boss4::BOSS_4_PHASES PHASE_3_BOSS_PHASE = Boss4::PHASE_3;
public:
    Boss4Phase3()
    : Boss4Phase1("Boss4Phase3", PHASE_3_HEALTH, PHASE_3_TIME, PHASE_3_BOSS_PHASE, 1, Boss4::PRE_FIGHT) {}
};
#endif //RAYLIB_STG_BOSS4PHASE3_H