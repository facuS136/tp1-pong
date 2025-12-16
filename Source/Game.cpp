//
//  Game.cpp
//  Game-mac
//
//  Created by Sanjay Madhav on 5/31/17.
//  Copyright © 2017 Sanjay Madhav. All rights reserved.
//

#include "Game.h"
#include <algorithm>
#include <fstream>
#include "Renderer/Renderer.h"
#include "Renderer/VertexArray.h"
#include "Random.h"
#include "Actors/Paddle.h"
#include "Actors/Ball.h"

Game::Game()
:mRenderer(nullptr)
,mWindow(nullptr)
,mPaddle1(nullptr), mPaddle2(nullptr), mBall(nullptr)
,mIsRunning(true)
,mTicksCount(0)
,mLineVertexArray(nullptr)
{
}

bool Game::Initialize()
{
	Random::Init();

	// inicializar o subsistema de vídeo da SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		SDL_Log("ERROR al inicializar video.");
		return false;
	}

	// criar uma janela
	mWindow = SDL_CreateWindow(
		"Pong",
		30,
		30,
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);

	if (mWindow == nullptr) {
		SDL_Log("ERROR al inicializar la ventana.");
	}

	//------------
	mRenderer = new Renderer(mWindow);
	mRenderer->Initialize(WINDOW_WIDTH, WINDOW_HEIGHT);

	LoadData();
	//------------

	// Se tudo correr bem, inicalize o atributo mTicksCount com o tempo em milissegundos
	mTicksCount = SDL_GetTicks();

	// VertexArray for the vertical pointed line
	mLineVertexArray = VertexArray::CreateRectVertices();

	return true;
}

void Game::RunLoop()
{
	while (mIsRunning) {
		ProcessInput();
		Update();
		GenerateOutput();
	}
}

void Game::ProcessInput()
{
	// processar os eventos de entrada do jogador
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_QUIT) {
			mIsRunning = false;
		}
	}

	// acessar o estado do teclado
	const Uint8* keyState = SDL_GetKeyboardState(nullptr);

	// verificar se o jogador apertou a teclar ESC
	if (keyState[SDL_SCANCODE_ESCAPE]) {
		mIsRunning = false;
	}

	mPaddle1->ProcessInput(keyState);
	mPaddle2->ProcessInput(keyState);

}

void Game::Update() {
	Uint32 MS_PER_FRAME = 16;

	while (!SDL_TICKS_PASSED(SDL_GetTicks(), mTicksCount + MS_PER_FRAME)) {}

	Uint32 currentTime = SDL_GetTicks();
	float deltaTime = (currentTime - mTicksCount)/1000.0f;

	if (deltaTime > 0.05) {
		deltaTime = 0.05;
	}

	mTicksCount = currentTime;

	mPaddle1->Update(deltaTime);
	mPaddle2->Update(deltaTime);
	mBall->Update(deltaTime);
}

void Game::DrawVerticalLine() const {
	float n = 21;
	float tamano_lineas = WINDOW_HEIGHT / n;

	for (int i = 0; i < n; i = i + 2) {
		Vector3 pos = Vector3(WINDOW_WIDTH/2.0f, tamano_lineas/2.0f + i*tamano_lineas, 0.0f);
		Matrix4 model = Matrix4::CreateScale(10, tamano_lineas, 1.0f) *
		                Matrix4::CreateTranslation(pos);
		mRenderer->Draw(model, Color::White, mLineVertexArray);
	}
}

void Game::GenerateOutput()
{
	mRenderer->Clear();

	DrawVerticalLine();
	mPaddle1->Draw(mRenderer);
	mPaddle2->Draw(mRenderer);
	mBall->Draw(mRenderer);

	mRenderer->Present();
}

void Game::Restart() {
	mPaddle1->SetPosition(Vector2(35.0f, WINDOW_HEIGHT / 2.0f));
	mPaddle2->SetPosition(Vector2(WINDOW_WIDTH - 35.0f, WINDOW_HEIGHT / 2.0f));
	mBall->SetPosition(Vector2(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f));

	mBall->Restart();
}

void Game::LoadData()
{
	mPaddle1 = new Paddle(
		this,
		25.0f,
		100.0f,
		1,
		Color::Red);
	mPaddle1->SetPosition(Vector2(35.0f, WINDOW_HEIGHT / 2.0f));

	mPaddle2 = new Paddle(
		this,
		25.0f,
		100.0f,
		2,
		Color::Blue);
	mPaddle2->SetPosition(Vector2(WINDOW_WIDTH - 35.0f, WINDOW_HEIGHT / 2.0f));

	mBall = new Ball(
		this,
		mPaddle1,
		mPaddle2,
		25.0f,
		25.0f,
		Color::Green);
	mBall->SetPosition(Vector2(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f));
}

void Game::UnloadData() {
	delete mPaddle1;
	delete mPaddle2;
	delete mLineVertexArray;
	delete mBall;

	mPaddle1 = nullptr;
	mPaddle2 = nullptr;
	mLineVertexArray = nullptr;
	mBall = nullptr;
}

void Game::Shutdown()
{
	mRenderer->Shutdown();
	delete mRenderer;
	mRenderer = nullptr;

	UnloadData();
	SDL_Quit();
}
