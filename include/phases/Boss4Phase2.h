//
// Created by n on 04/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE2_H
#define RAYLIB_STG_BOSS4PHASE2_H
#include "Boss4Phase1.h"

class Boss4Phase2 : public Boss4Phase1
{
    static constexpr int PHASE_2_HEALTH = 70;
    static constexpr int PHASE_2_TIME = 3300;
    static constexpr Boss4::BOSS_4_PHASES PHASE_2_BOSS_PHASE = Boss4::PHASE_2;
public:
    Boss4Phase2()
    : Boss4Phase1("Boss4Phase2", PHASE_2_HEALTH, PHASE_2_TIME, PHASE_2_BOSS_PHASE, 1, Boss4::PRE_FIGHT) {}
};
#endif //RAYLIB_STG_BOSS4PHASE2_H