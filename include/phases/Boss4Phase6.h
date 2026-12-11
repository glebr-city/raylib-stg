//
// Created by g on 11/12/2026.
//

#ifndef RAYLIB_STG_BOSS4PHASE6_H
#define RAYLIB_STG_BOSS4PHASE6_H
#include "Boss4Phase1.h"

class Boss4Phase6 : public Boss4Phase1
{
    static constexpr int PHASE_6_HEALTH = 120;
    static constexpr int PHASE_6_TIME = 3700;
    static constexpr Boss4::BOSS_4_PHASES PHASE_6_BOSS_PHASE = Boss4::PHASE_6;
public:
    Boss4Phase6()
    : Boss4Phase1("Boss4Phase6", PHASE_6_HEALTH, PHASE_6_TIME, PHASE_6_BOSS_PHASE, 4, Boss4::PRE_FIGHT) {}
};
#endif //RAYLIB_STG_BOSS4PHASE6_H