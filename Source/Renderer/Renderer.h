#pragma once
#include <string>
#include <vector>
#include <unordered_map>
//#include <SDL2/SDL.h>
#include <SDL.h>
#include "../Math.h"
#include "VertexArray.h"

class Renderer
{
public:
	Renderer(SDL_Window* window);
	~Renderer();

	bool Initialize(float width, float height);
	void Shutdown();

    void Clear();
    void Draw(const Matrix4 &modelMatrix, Vector3 rgb, const VertexArray* vertexArray);

	//void Draw(const Matrix4 &modelMatrix, Vector3 rgb);

	void Present();

    // Getters
    class Shader* GetBaseShader() const { return mBaseShader; }
    //class VertexArray* GetSpriteVerts() const { return mRectVertices; }


private:
	bool LoadShaders();

	// Game
	class Game* mGame;

	// Sprite shader
	class Shader* mBaseShader;

	// Window
	SDL_Window* mWindow;

	// OpenGL context
	SDL_GLContext mContext;

    // Ortho projection for 2D shaders
    Matrix4 mOrthoProjection;
};
