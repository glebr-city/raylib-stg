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
    const uint8_t continuesUsed;
    const uint8_t stage;
    const uint8_t ending;
    const bool isArcade;
    const uint32_t score;
    const uint8_t startingStage;
    const uint8_t startingPhase;

public:
    ReplayMetadata(const std::ifstream::char_type _continuesUsed, const uint8_t _stage, const uint8_t _ending, const bool _isArcade, const uint32_t _score, const uint8_t _startingStage = 0, const uint8_t _startingPhase = 0)
    : continuesUsed{static_cast<uint8_t>(_continuesUsed)}, stage{_stage}, ending{_ending}, isArcade{_isArcade}, score{_score}, startingStage {_startingStage}, startingPhase{_startingPhase} {}
    [[nodiscard]] uint8_t GetContinuesUsed() const
    {
        return continuesUsed;
    }
    [[nodiscard]] uint8_t GetStage() const
    {
        return stage;
    }
    [[nodiscard]] uint8_t GetEnding() const
    {
        return ending;
    }
    [[nodiscard]] bool GetIsArcade() const {
        return isArcade;
    }
    [[nodiscard]] uint32_t GetScore() const
    {
        return score;
    }
    [[nodiscard]] uint8_t GetStartingStage() const
    {
        return startingStage;
    }
    [[nodiscard]] uint8_t GetStartingPhase() const
    {
        return startingPhase;
    }
};
#endif //RAYLIB_STG_REPLAYMETADATA_H