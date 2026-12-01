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
    const uint32_t score;
public:
    ReplayMetadata(const std::ifstream::char_type _continuesUsed, const std::ifstream::char_type _stage, const uint32_t _score) : continuesUsed{static_cast<uint8_t>(_continuesUsed)}, stage{static_cast<uint8_t>(_stage)}, score{_score} {}
    [[nodiscard]] uint8_t GetContinuesUsed() const
    {
        return continuesUsed;
    }
    [[nodiscard]] uint8_t GetStage() const
    {
        return stage;
    }
    [[nodiscard]] uint32_t GetScore() const
    {
        return score;
    }
};
#endif //RAYLIB_STG_REPLAYMETADATA_H