//
// Created by Lucas N. Ferreira on 03 Aug 23.
//

#pragma once
#include "Actor.h"

class Paddle : public Actor
{
public:
    Paddle(class Game* game, int width, int height, int playerNumber, Vector3 color);

    // Override
    void OnProcessInput(const Uint8* keyState) override;
    void OnUpdate(float deltaTime) override;

    // Position and movement
    float SetPositionTop();
    float SetPositionBottom();

    // Direction
    void SetDirectionUp();
    void SetDirectionDown();
    void SetDirectionStill();

    // Border's Position
    float TopBorderPosition();
    float BottomBorderPosition();
    float RightBorderPosition();
    float LeftBorderPosition();

    // Collision detection
    bool IsCollidingTop(float deltaTime);
    bool IsCollidingBottom(float deltaTime);

protected:
    // Position
    float ExpectedMovementIn(float deltaTime);
    float UpdatePosition(float deltaTime);

    // Movement properties
    float mDirection;
    float mSpeed;

    // Input configuration
    SDL_Scancode mUpButton;
    SDL_Scancode mDownButton;
};

