//
// Created by Lucas N. Ferreira on 03 Aug 23.
//

#include "Ball.h"
#include "../Game.h"
#include "../Math.h"

Ball::Ball(struct Game *game, Paddle *paddle1, Paddle *paddle2, int width, int height, Vector3 color)
      :Actor(game, width, height)
{
      mSpeed = 200.0f;
      mPosition = Vector2(0.0f, 0.0f);
      mDirection = Vector2(1.0f, 1.0f);
      mDirection.Normalize();
      mPaddle1 = paddle1;
      mPaddle2 = paddle2;
      mColor = color;
      InitializeVertexArray();
}

float Ball::SetPositionTop() {
      return mPosition.y = 0 + (mHeight / 2.0f);
}

float Ball::SetPositionBottom() {
      return mPosition.y = mGame->WINDOW_HEIGHT - (mHeight / 2.0f);
}

void Ball::OnUpdate(float deltaTime) {
      if (IsCollidingTop(deltaTime)) {     // limite superior
            BounceDown();
            SetRandomColor();
      } else if (IsCollidingBottom(deltaTime)) {   // limite inferior
            BounceUp();
            SetRandomColor();
      } else if (IsCollidingRight(deltaTime) || IsCollidingLeft(deltaTime)) {    // limite derecho
            mGame->Restart();                  // limite izquierdo
      } else if (IsCollidingPaddle1(deltaTime)) {
            BounceRight();
            SetRandomColor();
      } else if (IsCollidingPaddle2(deltaTime)) {
            BounceLeft();
            SetRandomColor();
      }
      mPosition += ExpectedMovementIn(deltaTime);
}

Vector2 Ball::ExpectedMovementIn(float deltaTime) {
      return mSpeed * mDirection * deltaTime;
}

bool Ball::IsGoingToLeft() {
      return mDirection.x < 0;
}

bool Ball::IsGoingToRight() {
      return mDirection.x > 0;
}

float Ball::TopBorderPosition() {
      return mPosition.y - (mHeight / 2.0f);
}

float Ball::BottomBorderPosition() {
      return mPosition.y + (mHeight / 2.0f);
}

float Ball::RightBorderPosition() {
      return mPosition.x + mWidth/2.0f;
}

float Ball::LeftBorderPosition() {
      return mPosition.x - mWidth/2.0f;
}

bool Ball::IsCollidingTop(float deltaTime) {
      return TopBorderPosition() + ExpectedMovementIn(deltaTime).y <= 0;
}

bool Ball::IsCollidingBottom(float deltaTime) {
      return BottomBorderPosition() + ExpectedMovementIn(deltaTime).y >= mGame->WINDOW_HEIGHT;
}

bool Ball::IsCollidingRight(float deltaTime) {
      return RightBorderPosition() + ExpectedMovementIn(deltaTime).x >= mGame->WINDOW_WIDTH;
}

bool Ball::IsCollidingLeft(float deltaTime) {
      return LeftBorderPosition() + mSpeed * mDirection.x * deltaTime <= 0;
}

bool Ball::IsCollidingPaddle1(float deltaTime) {
      return TopBorderPosition() + ExpectedMovementIn(deltaTime).y <= mPaddle1->BottomBorderPosition()
            && mPaddle1->TopBorderPosition() <= BottomBorderPosition() + ExpectedMovementIn(deltaTime).y
            && LeftBorderPosition() + ExpectedMovementIn(deltaTime).x <= mPaddle1->RightBorderPosition()
            && mPaddle1->GetPosition().x <= LeftBorderPosition() + ExpectedMovementIn(deltaTime).x
            && IsGoingToLeft();
}

bool Ball::IsCollidingPaddle2(float deltaTime) {
      return  TopBorderPosition()+ ExpectedMovementIn(deltaTime).y <= mPaddle2->BottomBorderPosition()
            && mPaddle2->TopBorderPosition() <= BottomBorderPosition()+ ExpectedMovementIn(deltaTime).y
            && mPaddle2->LeftBorderPosition() <= RightBorderPosition() + ExpectedMovementIn(deltaTime).x
            && RightBorderPosition() + ExpectedMovementIn(deltaTime).x <= mPaddle2->GetPosition().x
            && IsGoingToRight();
}

void Ball::BounceUp() {
      SetPositionBottom();
      mDirection.y = -1*Math::Abs(mDirection.y);
}

void Ball::BounceDown() {
      SetPositionTop();
      mDirection.y = Math::Abs(mDirection.y);
}

void Ball::BounceLeft() {
      mDirection.x = -1*Math::Abs(mDirection.x);
      mSpeed += mSpeed * 0.1f;
}

void Ball::BounceRight() {
      mDirection.x = Math::Abs(mDirection.x);
      mSpeed += mSpeed * 0.1f;
}

void Ball::InitializeVertexArray() {

      int n  = 64;
      const float angle = (2.0f*Math::Pi)/(float)n;
      float radius = 0.5f;

      float vertices[(n+1)*2];
      unsigned int indices[n*3];

      vertices[n*2] = 0.0f;
      vertices[n*2 + 1] = 0.0f;

      for(int i = 0; i < n; i++) {
            vertices[i*2] = radius*cos(i*angle);      // 2n - 2
            vertices[(i*2)+1] = radius*sin(i*angle);  // 2n -1

            indices[i*3] = i;
            indices[(i*3)+1] = (i+1) % n;
            indices[(i*3)+2] = n;
      }

      mVertexArray = new VertexArray(vertices, n + 1, indices, n*3);
}

void Ball::Restart() {
      mSpeed = 200.0f;

      if (IsGoingToLeft()) {
            mDirection = Vector2(1.0f, 1.0f);
      } else {
            mDirection = Vector2(-1.0f, 1.0f);
      }
      mDirection.Normalize();
}