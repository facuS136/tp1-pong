//
// Created by Lucas N. Ferreira on 03 Aug 23.
//

#include "Paddle.h"
#include "../Game.h"

Paddle::Paddle(Game* game, int width, int height, int playerNumber, Vector3 color)
        :Actor(game, width, height)
{
        mDirection = 0;
        mSpeed = 1000.0f;
        mColor = color;
        if (playerNumber == 1) {
                mUpButton = SDL_SCANCODE_W;
                mDownButton = SDL_SCANCODE_S;
        } else if (playerNumber == 2) {
                mUpButton = SDL_SCANCODE_UP;
                mDownButton = SDL_SCANCODE_DOWN;

        }
        mVertexArray = VertexArray::CreateRectVertices();
}

void Paddle::SetDirectionUp() {
        mDirection = -1.0f;
}

void Paddle::SetDirectionDown() {
        mDirection = 1.0f;
}

void Paddle::SetDirectionStill() {
        mDirection = 0.0f;
}

void Paddle::OnProcessInput(const uint8_t* state)
{
        if (state[mUpButton]) {
                SetDirectionUp();
        } else if (state[mDownButton]) {
                SetDirectionDown();
        } else {
                SetDirectionStill();
        }
}

float Paddle::TopBorderPosition() {
        return mPosition.y - (mHeight / 2.0f);
}

bool Paddle::IsCollidingTop(float deltaTime) {
        return TopBorderPosition() + ExpectedMovementIn(deltaTime) < 0;
}

float Paddle::BottomBorderPosition() {
        return mPosition.y + (mHeight / 2.0f);
}

bool Paddle::IsCollidingBottom(float deltaTime) {
        return BottomBorderPosition() + ExpectedMovementIn(deltaTime) > mGame->WINDOW_HEIGHT;
}

float Paddle::SetPositionTop() {
        return mPosition.y = 0 + (mHeight / 2.0f);
}

float Paddle::SetPositionBottom() {
        return mPosition.y = mGame->WINDOW_HEIGHT - (mHeight / 2.0f);
}

float Paddle::ExpectedMovementIn(float deltaTime) {
        return mDirection * mSpeed * deltaTime;
}

float Paddle::UpdatePosition(float deltaTime) {
        return mPosition.y += ExpectedMovementIn(deltaTime);
}

float Paddle::RightBorderPosition() {
        return mPosition.x + mWidth/2.0f;
}

float Paddle::LeftBorderPosition() {
        return mPosition.x - mWidth/2.0f;
}

void Paddle::OnUpdate(float deltaTime)
{
        if (IsCollidingTop(deltaTime)) {
                SetPositionTop();
        } else if (IsCollidingBottom(deltaTime)){
                SetPositionBottom();
        } else {
                UpdatePosition(deltaTime);
        }
}
