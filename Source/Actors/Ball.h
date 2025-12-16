//
// Created by Lucas N. Ferreira on 03 Aug 23.
//

#pragma once
#include "Actor.h"

#include "Paddle.h"
#include "../Random.h"

class Ball : public Actor
{
public:
    Ball(struct Game *game, Paddle *paddle1, Paddle *paddle2, int width, int height, Vector3 color);

    // Override
    void OnUpdate(float deltaTime) override;
    void Restart() override;

    // Position and movement
    float SetPositionTop();
    float SetPositionBottom();

    // Direction check's
    bool IsGoingToLeft();
    bool IsGoingToRight();

    // Border's position
    float TopBorderPosition();
    float BottomBorderPosition();
    float RightBorderPosition();
    float LeftBorderPosition();

    // Collision detection
    bool IsCollidingTop(float deltaTime);
    bool IsCollidingBottom(float deltaTime);
    bool IsCollidingRight(float deltaTime);
    bool IsCollidingLeft(float deltaTime);
    bool IsCollidingPaddle1(float delta_time);
    bool IsCollidingPaddle2(float delta_time);

    // Bouncing
    void BounceUp();
    void BounceDown();
    void BounceLeft();
    void BounceRight();

protected:
    // VertexArray initialization
    void InitializeVertexArray();

    // Expected movement
    Vector2 ExpectedMovementIn(float deltaTime);



    // Movement properties
    float mSpeed;
    Vector2 mDirection;

    // Paddle's
    Paddle * mPaddle1;
    Paddle * mPaddle2;

    Vector3 colors[9] = {
        Color::White,
        Color::Red,
        Color::Green,
        Color::Blue,
        Color::Yellow,
        Color::LightYellow,
        Color::LightBlue,
        Color::LightPink,
        Color::LightGreen
    };

    void SetRandomColor() {
        mColor = colors[Random::GetIntRange(0,8)];
    }

};
