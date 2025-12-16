#include <GL/glew.h>
#include "Renderer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "../Game.h"
#include "../Actors/Paddle.h"

Renderer::Renderer(SDL_Window *window)
: mBaseShader(nullptr)
, mWindow(window)
, mContext(nullptr)
{
}

Renderer::~Renderer()
{
}

bool Renderer::Initialize(float width, float height)
{
    // Specify version 3.3 (core profile)
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    // Enable double buffering
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    // Force OpenGL to use hardware acceleration
    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);

	//-----------------------------
	mContext = SDL_GL_CreateContext(mWindow);
	if (mContext == nullptr) {
		SDL_Log("Failed to create OpenGL context");
	}

	glewInit();

	if (!LoadShaders()) {
		return false;
	}

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);	// Preto
	//-----------------------------

    // Turn on vsync
    SDL_GL_SetSwapInterval(1);

    // Create orthografic projection matrix
    mOrthoProjection = Matrix4::CreateOrtho(0.0f, width, height, 0.0f, -1.0f, 1.0f);
    mBaseShader->SetMatrixUniform("uOrthoProj", mOrthoProjection);

    return true;
}

void Renderer::Shutdown()
{
	mBaseShader->Unload();
	mBaseShader = nullptr;

	SDL_GL_DeleteContext(mContext);
	SDL_DestroyWindow(mWindow);
}

void Renderer::Clear()
{
	glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::Draw(const Matrix4 &modelMatrix, Vector3 rgb, const VertexArray* vertexArray)
{
	vertexArray->SetActive();

	mBaseShader->SetMatrixUniform("uWorldTransform", modelMatrix);
	mBaseShader->SetColorUniform("vertexColor", rgb);

	glDrawElements(GL_TRIANGLES, vertexArray->GetNumIndices(), GL_UNSIGNED_INT, nullptr);
}

void Renderer::Present()
{
	SDL_GL_SwapWindow(mWindow);
}

bool Renderer::LoadShaders()
{
	mBaseShader = new Shader();

	if (!mBaseShader->Load("../Shaders/Base")) {
		return false;
	}

	mBaseShader->SetActive();

	return true;
}