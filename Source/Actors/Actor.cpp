// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "../Game.h"
#include <algorithm>

Actor::Actor(Game* game, int width, int height)
        : mState(ActorState::Active)
        , mPosition(Vector2::Zero)
        , mScale(1.0f)
        , mRotation(0.0f)
        , mGame(game)
        , mWidth(width)
        , mHeight(height)
        , mColor(Vector3(1.0f,1.0f,1.0f))
        , mVertexArray(nullptr)
{
}

Actor::~Actor()
{
        delete mVertexArray;
}

void Actor::ProcessInput(const Uint8* keyState)
{
        if (mState == ActorState::Active) {
        OnProcessInput(keyState);
        }
}

void Actor::OnProcessInput(const Uint8* keyState)
{

}

void Actor::Update(float deltaTime)
{
        OnUpdate(deltaTime);
}

void Actor::OnUpdate(float deltaTime)
{

}

Matrix4 Actor::GetModelMatrix() const
{
        Matrix4 scale = Matrix4::CreateScale(mScale.x*mWidth, mScale.y*mHeight, 0.0f);
        Matrix4 rotation = Matrix4::CreateRotationX(mRotation);
        Vector3 pos = Vector3(mPosition.x, mPosition.y, 0.0f);
        Matrix4 trans = Matrix4::CreateTranslation(pos);

        return scale * rotation * trans;
}


void Actor::Draw(Renderer* renderer)
{
        if (mVertexArray != nullptr) {
                renderer->Draw(GetModelMatrix(), mColor, mVertexArray);
        }
}

void Actor::Restart() {

}
