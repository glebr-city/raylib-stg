//
// Created by g on 04/02/2026.
//

#include <array>
#include <iostream>
#include <Player.h>

#include "GameHandler.h"
#include "GlobalVariables.h"
#include "InputHandler.h"
#include "LifeHandler.h"
#include "PhaseHelper.h"
#include "PlayerBullets.h"
#include "raylib.h"
#include "raymath.h"
#include "SpriteHandler.h"

constexpr float speed = 1.6;
constexpr float focusSpeed = 0.85;
const float* currentSpeed = &speed;
bool leftDown = false;
bool rightDown = false;
bool upDown = false;
bool downDown = false;

Vector2 position{60, 140};
Vector2 finalPos{60, 140}; //Calculated during preStep, applied during doPhysics.
Vector2 inputVector {0, 0};
Rectangle playerRect = {0.0f, 0.0f, 13.0f, 13.0f};
constexpr int grazeLostOnHit = 1;
constexpr int fireCooldown = 30; //Frames to wait between player shots
int currentFireCooldown = 0; //Frames remaining until the player may shoot again
bool wishToShoot = false; //Rudimentary buffer!
Texture2D* grazeRadiusFillingSprite;
Rectangle hyperRingRect = {6300, 0, 180, 180};
auto currentHyperRingColour = WHITE; //Using the same effect for Hyper and for taking damage.
ANIMATED_SPRITES grazeRadiusFilledSprite = PLAYER_GRAZE_FILLED;
ANIMATED_SPRITES hyperAuraSprite = PLAYER_HYPER_AURA;
constexpr int hyperCostRate = 7; //How much graze metre to lose on every SECOND step in Hyper Mode.
bool hyperOn = false;
bool isDead = false;

Player::Player(const Vector2 pos) {
    hyperRingRect.x = 6300;
    reset(pos);
}

Vector2 Player::GetPosition() {
    return position;
}

Vector2 Player::GetMovement() {
    return Vector2Scale(inputVector, *currentSpeed);
}

Vector2 Player::GetFinalPos()
{
    return finalPos;
}

void Player::setFinalPos() //Called during preStep.
{
    finalPos = position;
    finalPos += Vector2Normalize(inputVector) * *currentSpeed;
    finalPos = Vector2Clamp(finalPos, Vector2{0,0}, Vector2{ static_cast<float>(gameWidth),static_cast<float>(gameHeight)});
}

bool Player::GetHyperOn()
{
    return hyperOn;
}

std::array<Vector2, 2> Player::GetPosAndMovement() { //Used by bullets to perform accurate collision tests.
    return std::array<Vector2, 2>{ position, Vector2Scale(inputVector, *currentSpeed) };
}

void Player::reset(const Vector2 pos, const bool _resurrect) {
    currentFireCooldown = fireCooldown - 24;
    wishToShoot = false;
    if (_resurrect)
        isDead = false;

    endHyper(false);
    grazeRadiusFillingSprite = SpriteHandler::getStaticSpriteTexture(PLAYER_GRAZE_FILLING);
    position = pos;
    finalPos = pos;
}

void Player::respawn(const Vector2 pos) {
    currentFireCooldown = fireCooldown - 24;
    wishToShoot = false;
    SoundHandler::PlaySound(PLAYER_RESURRECTION);
    endHyper(false);
    isDead = false;
    LifeHandler::resetLives();
    DamageHandler::playerRespawn();
    grazeRadiusFillingSprite = SpriteHandler::getStaticSpriteTexture(PLAYER_GRAZE_FILLING);
    position = pos;
    finalPos = pos;
}

void Player::doPreStep() {
    inputVector = InputHandler::GetInputVector();

    if (InputHandler::CheckInputsPressed(INPUT_FOCUS))
        currentSpeed = &focusSpeed;
    else if (InputHandler::CheckInputsReleased(INPUT_FOCUS)) {
        currentSpeed = &speed;
    }

    if (InputHandler::CheckInputsPressed(INPUT_HYPER))
    {
        if (hyperOn)
        {
            endHyper(true);
        }
    }

    if (InputHandler::CheckInputsDown(INPUT_HYPER)) {
        if (!hyperOn) {
            if (currentGrazeMetre >= maxGrazeMetre)
                startHyper();
        }
    }
    if (InputHandler::CheckInputsDown(INPUT_FIRE)) {
        wishToShoot = true;
    }

    if (isDead)
        return;

    if (--currentFireCooldown <= 0 && wishToShoot) {
        wishToShoot = false;
        if (hyperOn) {
            float xOffset;
            if (GlobalVariables::currentStep() % 51 < 26)
                xOffset = (static_cast<float>(GlobalVariables::currentStep() % 51)) - 12.5f;
            else
                xOffset = 41.66667f - (static_cast<float>((GlobalVariables::currentStep() % 51)));
            xOffset /= 50;
            PlayerBullets::spawnPlayerBullet(true, Vector2Add(position, Vector2 {0, -3}), xOffset);
            currentFireCooldown = 4;
        } else {
            SoundHandler::PlaySound(SLIDE_4);
            PlayerBullets::spawnPlayerBullet(false, position);
            currentFireCooldown = fireCooldown;
        }
    } else if (currentFireCooldown == fireCooldown - 7) {
        //SoundHandler::PlaySound(SLIDE_3);
        PlayerBullets::spawnPlayerBullet(false, position);
    } else if (currentFireCooldown == fireCooldown - 14) {
        //SoundHandler::PlaySound(SLIDE_3);
        PlayerBullets::spawnPlayerBullet(false, position);
    } else if (currentFireCooldown == fireCooldown - 24) {
        wishToShoot = false;
    }
    if (hyperOn)
    {
        //Draw the hyper effect
        ScoreHandler::setMultiplier(1 + std::min(9.0, (currentGrazeMetre) * 0.0055));
        float xOffset = static_cast<float>(GlobalVariables::currentStep() % 31) / 4;
        const unsigned char tempAlpha = static_cast<char>(std::max(static_cast<float>(0), 255 - static_cast<float>(GlobalVariables::currentStep() % 31) * 8));
        const Color hyperGhostColour = {200, 200, 0, tempAlpha};
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {xOffset, 1}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {-xOffset, 1}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {xOffset, xOffset}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER,  .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {-xOffset, xOffset}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER,  .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {0, xOffset}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        xOffset /= 2;
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {xOffset, 1}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {-xOffset, 1}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {xOffset, xOffset}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        SpriteHandler::QueueMyAnimatedSprite({.i = PLAYER, .pos = Vector2Add(position, {-xOffset, xOffset}), .yOffset = static_cast<int>(-inputVector.x), .l =LAYER_PLAYER, .col = hyperGhostColour});
        if (GlobalVariables::currentStep() % 2 == 0)
            GlobalVariables::SetGrazeMetre(std::max(0, GlobalVariables::GetGrazeMetre() - hyperCostRate));
        if (GlobalVariables::GetGrazeMetre() <= 0)
            endHyper(true);
    }
    hyperRingRect.x = std::min(6300.0f, hyperRingRect.x + 180);
    setFinalPos();
}

void Player::doPhysics(Vector2 pos) {
    std::cout << "!!! Player::doPhysics should be called with no parameters.";
    doPhysics();
}

bool Player::doPhysics() {
    position = finalPos;
    return true;
}

void Player::doPostStep()
{
    if (isDead)
        return;
    SpriteHandler::QueueMyAnimatedSprite({.i=PLAYER_HYPER_RING, .pos=Vector2 {position.x - 90, position.y - 90}, .l=LAYER_PLAYER, .col=currentHyperRingColour, .corner = true, .rect=hyperRingRect});
    SpriteHandler::QueueMyStaticSprite({.i = PLAYER_GRAZE_RADIUS, .pos = position, .l = LAYER_PLAYER});
    if (LifeHandler::GetHasEXShield())
        SpriteHandler::QueueMyAnimatedSprite({PLAYER_EX_SHIELD,  position, static_cast<int>(-inputVector.x), LAYER_PLAYER});
    const float tempHeight = floor(static_cast<float>(currentGrazeMetre) / maxGrazeMetre * grazeDiametre);
    const float tempX = currentGrazeMetre >= maxGrazeMetre ? grazeDiametre : 0;
    if (GlobalVariables::GetGrazeMetre() < maxGrazeMetre)
        SpriteHandler::QueueMyStaticSprite({.i=PLAYER_GRAZE_FILLING,
            .pos=Vector2 {position.x - grazeRadius, position.y + grazeRadius - tempHeight}, .col=WHITE, .corner=true, .rect=Rectangle{tempX, grazeDiametre - tempHeight, grazeDiametre, tempHeight}});
    else
        SpriteHandler::QueueMyAnimatedSprite({static_cast<int>(grazeRadiusFilledSprite), position});
    auto colourFactor = std::min(1.0f, DamageHandler::GetStepsSinceHit() * DamageHandler::mercyInvincibilityDurationInverse);
    unsigned char colourValue = 255 * colourFactor;
    SpriteHandler::QueueMyAnimatedSprite({PLAYER,  position, static_cast<int>(-inputVector.x), LAYER_PLAYER, Color(255, colourValue, colourValue, 255)}); //Counting on digital movement only.
}

void Player::startHyper() {
    currentHyperRingColour = WHITE;
    hyperRingRect.x = 0;
    GlobalVariables::GetCurrentPhase()->cancelBullets();
    SoundHandler::StopSound(PLAYER_HYPER_3, 0);
    SoundHandler::PlaySound(0, PLAYER_HYPER_1, false);
    currentGrazeMetre += hyperOnBoost;
    hyperOn = true;
}

void Player::endHyper(const bool cancelBullets = true) {
    hyperOn = false;
    SoundHandler::StopSound(PLAYER_HYPER_1, 0);
    if (cancelBullets)
    {
        hyperRingRect.x = 0;
        SoundHandler::PlaySound(0, PLAYER_HYPER_2, false);
        GlobalVariables::GetCurrentPhase()->cancelBullets();
    }
    GlobalVariables::SetGrazeMetre(0);
    ScoreHandler::setMultiplier(1);
}

bool Player::GetIsDead()
{
    return isDead;
}

void Player::getHit() {
    if (isDead)
        return;
    if (!LifeHandler::canSpawnPlayer())
    {
        EphemeraHandler::Spawn(position, EphemeraHandler::EXPLOSION_SMALL, LAYER_PLAYER);
        isDead = true;
        position = {-20000, -20000};
        GlobalVariables::SetContinuePromptStepsRemaining(1200);
        GlobalVariables::ResetDeadPlayerStepsRemaining();
        CurrentMainLoopHolder::SetMainLoop(DEAD_PLAYER_MAIN_LOOP);
        //GameHandler::RestartGame();
        return;
    }
    SoundHandler::PlaySound(PLAYER_HIT);
    if (hyperOn)
    {
        endHyper(false);
        GlobalVariables::SetGrazeMetre(0);
    } else
    {
        GlobalVariables::SetGrazeMetre(std::max(GlobalVariables::GetGrazeMetre() - grazeLostOnHit, 0));
    }
    ScoreHandler::setMultiplier(1);
    currentHyperRingColour = RED;
    hyperRingRect.x = 0;
}