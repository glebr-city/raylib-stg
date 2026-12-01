//
// Created by g on 14/02/2026.
//

#ifndef RAYLIB_STG_SCOREHANDLER_H
#define RAYLIB_STG_SCOREHANDLER_H
#include <cstdint>
#include <string>

#include "ScoreString.h"

class ScoreHandler {
  private:
  static std::string scoreStr;
  static uint32_t currentScore;
  static float currentMultiplier;
  static void setString() {
    scoreStr = GetScoreString(currentScore);
  }
  public:
  static void resetScore() {
    currentMultiplier = 1;
    currentScore = 0;
    setString();
  }
  static std::string GetString() {
    return scoreStr;
  }
  static void setMultiplier(const float _multiplier) {
    currentMultiplier = _multiplier;
  }

  static float getMultiplier() {
    return currentMultiplier;
  }

  static void AddScore(const unsigned int score, const bool useMultiplier = true) {
    currentScore += useMultiplier ? static_cast<unsigned long>(currentMultiplier) * static_cast<unsigned long>(score) : static_cast<unsigned long>(score);
    setString();
  }

  static uint32_t GetScore()
  {
    return currentScore;
  }



};
#endif //RAYLIB_STG_SCOREHANDLER_H