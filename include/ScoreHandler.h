//
// Created by g on 14/02/2026.
//

#ifndef RAYLIB_STG_SCOREHANDLER_H
#define RAYLIB_STG_SCOREHANDLER_H
#include <cstdint>
#include <string>

#include "LifeHandler.h"
#include "ScoreString.h"

class ScoreHandler {
public:
  static constexpr int ExtraLifeThreshold = 1000000;
  private:
  static std::string scoreStr;
  static unsigned int currentScore;
  static unsigned int additionalScore; //To be added at the end of the step.
  static float currentMultiplier;
  public:
  static void SetString() {
    scoreStr = GetScoreString(currentScore);
  }
  static void resetScore() {
    currentMultiplier = 1;
    currentScore = 0;
    additionalScore = 0;
    SetString();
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

  static void AddScore(const unsigned int score, const bool useMultiplier = true)
  {
    additionalScore += useMultiplier ? static_cast<unsigned long>(currentMultiplier) * static_cast<unsigned long>(score) : static_cast<unsigned long>(score);
  }

  static unsigned int GetScore()
  {
    return currentScore;
  }

  static unsigned int GetAdditionalScore()
  {
    return additionalScore;
  }
  static void UpdateScore()
  {
    currentScore += additionalScore;
    additionalScore = 0;
    SetString();
  }



};
#endif //RAYLIB_STG_SCOREHANDLER_H