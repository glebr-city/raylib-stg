//
// Created by n on 01/12/2026.
//

#ifndef RAYLIB_STG_SCORESTRING_H
#define RAYLIB_STG_SCORESTRING_H
#include <cstdint>
#include <string>


inline std::string GetScoreString(const unsigned int score)
{
    auto scoreStr = std::to_string(score);
    if (scoreStr.length() > 3) {
        for (long i = static_cast<long>(scoreStr.length()) - 3; i > 0; i -= 3) {
            scoreStr.insert(i, ".");
        }
    }
    return scoreStr;
}
#endif //RAYLIB_STG_SCORESTRING_H
