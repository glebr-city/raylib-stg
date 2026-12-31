//
// Created by n on 30/11/2026.
//

#ifndef RAYLIB_STG_REPLAYMETADATA_H
#define RAYLIB_STG_REPLAYMETADATA_H
#include <cstdint>
#include <fstream>
#include <iosfwd>

class ReplayMetadata
{
private:
    const unsigned char continuesUsed;
    const unsigned char stage;
    const unsigned char ending;
    const bool isArcade;
    const unsigned int score;
    const unsigned char startingStage;
    const unsigned char startingPhase;

public:
    ReplayMetadata(const std::ifstream::char_type _continuesUsed, const unsigned char _stage, const unsigned char _ending, const bool _isArcade, const unsigned int _score, const unsigned char _startingStage = 0, const unsigned char _startingPhase = 0)
    : continuesUsed{static_cast<unsigned char>(_continuesUsed)}, stage{_stage}, ending{_ending}, isArcade{_isArcade}, score{_score}, startingStage {_startingStage}, startingPhase{_startingPhase} {}
    [[nodiscard]] unsigned char GetContinuesUsed() const
    {
        return continuesUsed;
    }
    [[nodiscard]] unsigned char GetStage() const
    {
        return stage;
    }
    [[nodiscard]] unsigned char GetEnding() const
    {
        return ending;
    }
    [[nodiscard]] bool GetIsArcade() const {
        return isArcade;
    }
    [[nodiscard]] unsigned int GetScore() const
    {
        return score;
    }
    [[nodiscard]] unsigned char GetStartingStage() const
    {
        return startingStage;
    }
    [[nodiscard]] unsigned char GetStartingPhase() const
    {
        return startingPhase;
    }
};
#endif //RAYLIB_STG_REPLAYMETADATA_H