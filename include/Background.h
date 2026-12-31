//
// Created by n on 10/11/2026.
//

#ifndef RAYLIB_STG_BACKGROUND_H
#define RAYLIB_STG_BACKGROUND_H
#include <cstdint>
#include <utility>

#include "raylib.h"
#include "raymath.h"
#include "Spawnable.h"
#include "SpriteHandler.h"

typedef enum {
    BACKGROUND_BLANK = 0,
    BACKGROUND_STAGE_1,
    BACKGROUND_STAGE_2,
    BACKGROUND_STAGE_3,

    BACKGROUND_COUNT
} BACKGROUNDS;

class BackgroundElementBase : public Spawnable
{
protected:
    Vector2 thing{};
    unsigned short int stepsElapsed = 0;
    const LAYERS layer = LAYER_ENEMY;
    const float scrollSpeedFactor; //How quickly does the background element move? Parallax scrolling!

    explicit BackgroundElementBase(const Vector2 _pos = {}, const LAYERS _layer = LAYER_BACKGROUND, const float _scrollSpeedFactor = 1.0f) : stepsElapsed(0), layer(_layer), scrollSpeedFactor(_scrollSpeedFactor)
    {
        position = _pos;
    }
public:
    void spawn(const Vector2 _position) override
    {
        position = _position;
    }
    void spawn(const Vector2 _position, unsigned int _scoreValue) override
    {
        spawn(_position);
    }
    virtual void DoPreStep()=0;
    void Scroll(const Vector2 scrollVector)
    {
        position = Vector2Subtract(position, {scrollVector.x * scrollSpeedFactor, scrollVector.y * scrollSpeedFactor});
    }
};

class AnimatedBackgroundElement : public BackgroundElementBase
{
protected:
    const ANIMATED_SPRITES sprite;
public:
    AnimatedBackgroundElement(const ANIMATED_SPRITES _sprite = BULLET_1_MONOCHROME, const Vector2 _pos = {}, const LAYERS _layer = LAYER_BACKGROUND, const float _scrollSpeedFactor = 1.0f)
    : BackgroundElementBase(_pos, _layer, _scrollSpeedFactor), sprite(_sprite)
    {};
    void DoPreStep() override
    {
        const SpriteParametres opts = {sprite, position, 0, layer};
        SpriteHandler::QueueMyAnimatedSprite(opts);
    };
};

class AnimatedBackgroundSprite : public BackgroundElementBase
{
private:
    static constexpr Vector2 screenCentre = {60, 90};
protected:
    const ANIMATED_SPRITES sprite;
    const Vector2 spriteSize{};
    const int yOffset;
public:
    AnimatedBackgroundSprite(const ANIMATED_SPRITES _sprite = BULLET_1_MONOCHROME, const int _yOffset = 0, const Vector2 _pos = screenCentre, const Vector2 spriteSize = {}, const LAYERS _layer = LAYER_BACKGROUND, const float _scrollSpeedFactor = 1.0f)
    : BackgroundElementBase(_pos, _layer, _scrollSpeedFactor), sprite(_sprite), spriteSize(spriteSize), yOffset(_yOffset)
    {};
    void DoPreStep() override
    {
        const Vector2 offsetFromCentre = Vector2Subtract(position, screenCentre);
        const float xOffsetFromCentre = std::trunc(offsetFromCentre.x / spriteSize.x);
        const float yOffsetFromCentre = std::trunc(offsetFromCentre.y / spriteSize.y);
        position.x -= xOffsetFromCentre * spriteSize.x;
        position.y -= yOffsetFromCentre * spriteSize.y;
        for (int x = -1; x <= 1; x++)
        {
            for (int y = -1; y <= 1; y++)
            {
                const Vector2 drawPosition = {position.x + spriteSize.x * x, position.y + spriteSize.y * y};
                const SpriteParametres opts = {sprite, drawPosition, yOffset, layer};
                SpriteHandler::QueueMyAnimatedSprite(opts);
            }
        }
    };
};

class StaticBackgroundSprite : public BackgroundElementBase
{
private:
    static constexpr Vector2 screenCentre = {60, 90};
protected:
    const STATIC_SPRITES sprite;
    const Vector2 spriteSize{};
    const int yOffset;
public:
    StaticBackgroundSprite(const STATIC_SPRITES _sprite = EXPLOSION_SMALL, const int _yOffset = 0, const Vector2 _pos = screenCentre, const Vector2 spriteSize = {}, const LAYERS _layer = LAYER_BACKGROUND, const float _scrollSpeedFactor = 1.0f)
    : BackgroundElementBase(_pos, _layer, _scrollSpeedFactor), sprite(_sprite), spriteSize(spriteSize), yOffset(_yOffset)
    {};
    void DoPreStep() override
    {
        const Vector2 offsetFromCentre = Vector2Subtract(position, screenCentre);
        const float xOffsetFromCentre = std::trunc(offsetFromCentre.x / spriteSize.x);
        const float yOffsetFromCentre = std::trunc(offsetFromCentre.y / spriteSize.y);
        position.x -= xOffsetFromCentre * spriteSize.x;
        position.y -= yOffsetFromCentre * spriteSize.y;
        for (int x = -1; x <= 1; x++)
        {
            for (int y = -1; y <= 1; y++)
            {
                const Vector2 drawPosition = {position.x + spriteSize.x * x, position.y + spriteSize.y * y};
                const SpriteParametres opts = {sprite, drawPosition, yOffset, layer};
                SpriteHandler::QueueMyStaticSprite(opts);
            }
        }
    };
};


class StaticBackgroundElement : public BackgroundElementBase
{
protected:
    const STATIC_SPRITES sprite;
public:
    StaticBackgroundElement(const STATIC_SPRITES _sprite, const Vector2 _pos = {}, const LAYERS _layer = LAYER_BACKGROUND, const float _scrollSpeedFactor = 1.0f)
    : BackgroundElementBase(_pos, _layer, _scrollSpeedFactor), sprite{_sprite} {};
};

class Background : public StepThinker
{
    const STATIC_SPRITES backgroundSprite;
    const std::vector<BackgroundElementBase*> backgroundElements;
public:
    Background(const STATIC_SPRITES _backgroundSprite = DEFAULT_BACKGROUND, std::vector<BackgroundElementBase*> _backgroundElements = {}) : backgroundSprite(_backgroundSprite), backgroundElements(std::move(_backgroundElements))
    {};

    void Scroll(const Vector2 scrollVector) const {
        for (auto &element : backgroundElements)
        {
            element->Scroll(scrollVector);
        }
    }

    [[nodiscard]] STATIC_SPRITES GetBackgroundSprite() const
    {
        return backgroundSprite;
    }

    void DoPreStep() const {
        for (auto &element : backgroundElements)
        {
            element->DoPreStep();
        }
    }

};

struct BackgroundRef //Used to list PhaseHelpers without loading them in their entirety.
{
    Background* (*initBackground)();
};
#endif //RAYLIB_STG_BACKGROUND_H