//
// Created by g on 05/02/2026.
//

#ifndef RAYLIB_STG_SPRITEHANDLER_H
#define RAYLIB_STG_SPRITEHANDLER_H
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "raylib.h"





typedef enum {
    PLAYER = 0,
    PLAYER_BULLET,
    PLAYER_BULLET_HYPER,
    PLAYER_GRAZE_FILLED,
    PLAYER_HYPER_AURA,
    PLAYER_HYPER_RING,
    PLAYER_EX_SHIELD,
    SCORE_ITEM,
    BULLET_1_MONOCHROME,
    BULLET_SMALL_MONOCHROME,
    DIAGONAL_TANK,
    ENEMY_1,
    SPINNING_ROD_MONOCHROME,
    SPINNING_OVAL_MONOCHROME,
    BIG_ENEMY_1,
    STREETLIGHT_ENEMY,
    ENEMY_1_2,
    BIG_ENEMY_2,
    BOSS_2_RING,
    BOSS_2_AUTOMATON,
    ENEMY_1_3,
    BULLET_SMALL_2_MONOCHROME,
    ENEMY_1_4,
    ENEMY_1_4_ORB,
    BOSS_3_BASE,
    BOSS_3_BASE_DESPERATE,
    BOSS_3_BASE_DAMAGE,
    BOSS_3_RIBCAGE,
    BOSS_3_FRAME_BACK,
    BOSS_3_TENDRILS,
    STAGE_3_BACKGROUND,
    BOSS_4_BASE,

    ANIMATED_SPRITE_COUNT,
} ANIMATED_SPRITES;

typedef enum {
    PLAYER_GRAZE_RADIUS = 0,
    PLAYER_GRAZE_FILLING,
    LIFE_ICON,
    DEFAULT_BACKGROUND,
    DIAGONAL_TANK_BACKGROUND,
    BOSS_1_BASE,
    BOSS_1_PART_1,
    BOSS_1_PART_2,
    BOSS_1_PART_3,
    BOSS_1_PART_4,
    BOSS_1_SMALL_PARTS,
    EXPLOSION_SMALL,
    STAGE_2_BACKGROUND,
    BOSS_2_BASE,
    BOSS_2_SMALL_PART_GLOW,
    BOSS_2_CROSS_GLOW,
    BOSS_2_SUPER_CROSS_GLOW,
    BOSS_2_EXPLOSION,
    ENEMY_2,
    ENEMY_2_2,
    STAGE_3_BACKGROUND_CLOUDS,
    BOSS_4_LASER,
    BOSS_3_DEFEAT,
    ONE_UP,

    STATIC_SPRITE_COUNT
} STATIC_SPRITES;

inline constexpr int LAYER_COUNT = 9;

typedef enum
{
    LAYER_BACKGROUND = 0,
    LAYER_BACKGROUND_HIGH,
    LAYER_GROUNDED,
    LAYER_ENEMY,
    LAYER_PLAYER,
    LAYER_BULLET_LOW,
    LAYER_BULLET,
    LAYER_BULLET_HIGH,
    LAYER_FOREGROUND,
    LAYER_HUD = LAYER_COUNT - 1,
} LAYERS;

struct MyAnimatedSprite{
    Texture2D spriteSheet;
    Rectangle spriteRect;
    int frequency; //How many steps to % by before animating!
    constexpr MyAnimatedSprite(const Texture2D& _spriteSheet, const Rectangle _spriteRect, const int _frequency)
    : spriteSheet(_spriteSheet), spriteRect(_spriteRect), frequency(_frequency) {}
};

struct MyStaticSprite{
    Texture2D spriteTexture;
    Vector2 spriteSize;
};

struct SpriteParametres {
    int i{}; //The index of the sprite in its respective array.
    Vector2 pos = Vector2{};
    int yOffset = 0; //The yOffset on the sprite sheet, measured in rows.
    LAYERS l = LAYER_BULLET; //The sprite's layer; 0 is the background.
    Color col = WHITE;
    bool corner = false; //centre pivot by default, otherwise, top-left corner.
    Rectangle rect{}; //Optional!
    bool flashing = false; //For damage animations!
};

struct TextParametres {
    std::string text;
    Vector2 pos;
    int fontSize;
    Color col;
};
class SpriteHandler{
private:
    static std::array<std::unique_ptr<MyAnimatedSprite>, ANIMATED_SPRITE_COUNT> animatedSprites;
    static std::array<std::unique_ptr<MyStaticSprite>, STATIC_SPRITE_COUNT> staticSprites;
    static std::array<std::vector<SpriteParametres>, LAYER_COUNT> staticLayers;
    static std::array<std::vector<SpriteParametres>, LAYER_COUNT> animatedLayers;
    public:
    static MyStaticSprite* getStaticSprite(int staticSpriteIndex);
    static Texture2D* getStaticSpriteTexture(int staticSpriteIndex);
    static void QueueMyStaticSprite(const SpriteParametres& opts);
    static void QueueMyAnimatedSprite(const SpriteParametres& opts);
    static void QueueText(TextParametres opts);
    static void AdvanceAnimation();
    static void DrawSprites();
    static void InitSprites()
    { //It would be nice to initialise these as const. but they need to be loaded AFTER the screen is set up. TODO: CHECK AFTER PACKING ASSETS INTO EXECUTABLE
   animatedSprites = {
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/playerSpriteSheet.png"), Rectangle {0,0,13,13}, 40}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/playerBulletSpriteSheet.png"), Rectangle {0,0,7,5}, 12}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/playerBulletHyperSpriteSheet.png"), Rectangle {0,0,15,10}, 18}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/grazeRadiusFilledSpriteSheet.png"), Rectangle {0,0,26,26}, 8}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/hyperAuraSpriteSheet.png"), Rectangle {0,0,17,17}, 2}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/growingRingSpriteSheet.png"), Rectangle {0,0,180,180}, 1}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/exShieldSpriteSheet.png"), Rectangle {0,0,15,15}, 4}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/scoreItemSpriteSheet.png"), Rectangle {0,0,8,8}, 12}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/bullet1MonochromeSpriteSheet.png"), Rectangle {0,0,9,9}, 8}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/tinyBullet1SpriteSheet.png"), Rectangle {0,0,5,5}, 10}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/diagonalTankSpriteSheet.png"), Rectangle {0,0,15,15}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/enemy1SpriteSheet.png"), Rectangle {0,0,10,10}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/spinningRodMonochromeSpriteSheet.png"), Rectangle {0,0,6,6}, 8}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/spinningOvalMonochromeSpriteSheet.png"), Rectangle {0,0,6,6}, 8}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/bigEnemy1SpriteSheet.png"), Rectangle {0,0,31,19}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/streetlightEnemySpriteSheet.png"), Rectangle {0,0,8,13}, 25}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/enemy1_2SpriteSheet.png"), Rectangle {0,0,17,14}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/bigEnemy2SpriteSheet.png"), Rectangle {0,0,19,25}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss2RingSpriteSheet.png"), Rectangle {0,0,66,97}, 10}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss2AutomatonSpriteSheet.png"), Rectangle {0,0,15,15}, 10}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/enemy1_3SpriteSheet.png"), Rectangle {0,0,12,10}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/tinyBullet2SpriteSheet.png"), Rectangle {0,0,5,5}, 2}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/enemy1_4SpriteSheet.png"), Rectangle {0,0,14,14}, 30}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/enemy1_4OrbSpriteSheet.png"), Rectangle {0,0,6,6}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3BaseSpriteSheet.png"), Rectangle {0,0,26,32}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3BaseDesperateSpriteSheet.png"), Rectangle {0,0,26,32}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3BaseDamageSpriteSheet.png"), Rectangle {0,0,26,32}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3RibcageSpriteSheet.png"), Rectangle {0,0,26,32}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3FrameBackSpriteSheet.png"), Rectangle {0,0,26,32}, 6}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss3TendrilsSpriteSheet.png"), Rectangle {0,0,26,32}, 12}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite {LoadTexture("resources/sprites/stage3BackgroundSpriteSheet.png"), Rectangle {0,0,360,360}, 50}),
       std::make_unique<MyAnimatedSprite>(MyAnimatedSprite{LoadTexture("resources/sprites/boss4SpriteSheet.png"), Rectangle {0,0,13,13}, 40}),

   };
    staticSprites = {
        std::make_unique<MyStaticSprite>(MyStaticSprite {LoadTexture("resources/sprites/grazeRadius.png"), Vector2 {26, 26}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite {LoadTexture("resources/sprites/grazeRadiusFilling.png"), Vector2 {26, 26}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite {LoadTexture("resources/sprites/lifeIcon.png"), Vector2{5, 6}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite {LoadTexture("resources/sprites/defaultBackground.png"), Vector2{0, 0}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite {LoadTexture("resources/sprites/diagonalTankBackground.png"), Vector2{0, 0}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1BaseSpriteSheet.png"), {92,57}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1Part1.png"), {92,57}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1Part2.png"), {92,57}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1Part3.png"), {92,57}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1Part4.png"), {92,57}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss1SmallPartsSpriteSheet.png"), {92,57}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/explosionSmallSpriteSheet.png"), {10,10}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/stage2Background.png"), {120,1980}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss2BaseSpriteSheet.png"), {62,93}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss2SmallPartGlow.png"), {3,3}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss2CrossGlow.png"), {5,7}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss2SuperCrossGlow.png"), {5,5}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss2ExplosionSpriteSheet.png"), {62,93}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/enemy2SpriteSheet.png"), Vector2{14,11}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/enemy2_2SpriteSheet.png"), Vector2{14,14}}),
       std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/stage3BackgroundCloudsSpriteSheet.png"), Vector2{360,360}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss4LaserSpriteSheet.png"), Vector2{14,180}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/boss3DefeatSpriteSheet.png"), Vector2{22,22}}),
        std::make_unique<MyStaticSprite>(MyStaticSprite{LoadTexture("resources/sprites/1upSpriteSheet.png"), Vector2{15,32}}),
    };
}
    static void DrawMyStaticSprite(const SpriteParametres& opts);
    static void ClearQueues();
};


#endif //RAYLIB_STG_SPRITEHANDLER_H