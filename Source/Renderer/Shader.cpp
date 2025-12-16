//#include <SDL2/SDL.h>
#include <SDL.h>
#include "Shader.h"
#include <fstream>
#include <sstream>

Shader::Shader()
: mVertexShader(0)
, mFragShader(0)
, mShaderProgram(0)
{
}

Shader::~Shader()
{
}

bool Shader::Load(const std::string& name)
{
	// Compilo o VertexShader
	if (!CompileShader(name + ".vert", GL_VERTEX_SHADER, mVertexShader)) {
		return false;
	}

	// Compilo o FragmentShader
	if (!CompileShader(name + ".frag", GL_FRAGMENT_SHADER, mFragShader)) {
		return false;
	}

	// Após compilar os shaders, crie um programa na GPU com a função glCreateProgram() e armazene o ID desse programa no atributo mShaderProgram
	mShaderProgram = glCreateProgram();
	if (mShaderProgram == 0) {
		SDL_Log("Failed to create program");
		return false;
	}

	// anexo os shaders glAttachShader() e ligue o programa glLinkProgram()
	glAttachShader(mShaderProgram, mVertexShader);
	glAttachShader(mShaderProgram, mFragShader);
	glLinkProgram(mShaderProgram);

	// Verify that the program linked successfully
	return IsValidProgram();
}

void Shader::Unload()
{
	// deletar o programa atualmente carregado e deletar os shaders associados.
	if (mShaderProgram != 0) {
	glDeleteProgram(mShaderProgram);
	}

	if (mVertexShader != 0) {
	glDeleteShader(mVertexShader);
	}
	if (mFragShader != 0) {
	glDeleteShader(mFragShader);
	}

	// atribua o valor zero (0) aos atributos mShaderProgram, mVertexShader e mFragShader.
	mShaderProgram = 0;
	mVertexShader = 0;
	mFragShader = 0;
}

void Shader::SetActive() const
{
	// ativar o programa atualmente carregado na GPU. Isso pode ser feito com a função glUseProgram().
	glUseProgram(mShaderProgram);
}

void Shader::SetMatrixUniform(const char* name, const Matrix4& matrix) const
{
	GLint location = glGetUniformLocation(mShaderProgram, name);
	glUniformMatrix4fv(location, 1, GL_FALSE, matrix.GetAsFloatPtr());
}

void Shader::SetColorUniform(const char * uniformVariable, Vector3 rgb) {
	GLint location = glGetUniformLocation(mShaderProgram, uniformVariable);
	glUniform3f(location, rgb.x, rgb.y, rgb.z);
}

bool Shader::CompileShader(const std::string& fileName, GLenum shaderType, GLuint& outShader)
{
	// Open file
	std::ifstream shaderFile(fileName);
	if (shaderFile.is_open())
	{
		// Read all of the text into a string
		std::stringstream sstream;
		sstream << shaderFile.rdbuf();
		std::string contents = sstream.str();
		const char* contentsChar = contents.c_str();

		// Create a shader of the specified type
		outShader = glCreateShader(shaderType);

        // Set the source characters and try to compile
		glShaderSource(outShader, 1, &(contentsChar), nullptr);
		glCompileShader(outShader);

		if (!IsCompiled(outShader))
		{
			SDL_Log("Failed to compile shader %s", fileName.c_str());
			return false;
		}
	}
	else
	{
		SDL_Log("Shader file not found: %s", fileName.c_str());
		return false;
	}

	return true;
}

bool Shader::IsCompiled(GLuint shader)
{
	GLint status = 0;

    // Query the compile status
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

	if (status != GL_TRUE)
	{
		char buffer[512];
		memset(buffer, 0, 512);
		glGetShaderInfoLog(shader, 511, nullptr, buffer);
		SDL_Log("GLSL Compile Failed:\n%s", buffer);
		return false;
	}

	return true;
}

bool Shader::IsValidProgram() const
{

	GLint status = 0;
	// Query the link status
	glGetProgramiv(mShaderProgram, GL_LINK_STATUS, &status);
	if (status != GL_TRUE)
	{
		char buffer[512];
		memset(buffer, 0, 512);
		glGetProgramInfoLog(mShaderProgram, 511, nullptr, buffer);
		SDL_Log("GLSL Link Status:\n%s", buffer);
		return false;
	}

	return true;
}
