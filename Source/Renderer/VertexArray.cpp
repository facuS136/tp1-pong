#include "VertexArray.h"
#include <GL/glew.h>

VertexArray::VertexArray(const float* verts, unsigned int numVerts, const unsigned int* indices,
						 unsigned int numIndices)
: mNumVerts(numVerts)
, mNumIndices(numIndices)
, mVertexBuffer(0)
, mIndexBuffer(0)
, mVertexArray(0)
{
	// primeiro aloque glGenVertexArrays() e ligue glBindVertexArray() o VAO,
	glGenVertexArrays(1, &mVertexArray);
	glBindVertexArray(mVertexArray);

	// depois aloque glGenBuffers(), ligue glBindBuffer() e transfira glBufferData() os dados dos buffers VBO
	glGenBuffers(1, &mVertexBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float)*2*numVerts, verts, GL_STATIC_DRAW);

	// e EBO.
	glGenBuffers(1, &mIndexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int)*numIndices, indices, GL_STATIC_DRAW);

	// habilite o VAO glEnableVertexAttribArray() e o configure glVertexAttribPointer() para especificar para a GPU como os vértices devem ser lidos pelo vertex shader.
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
}

VertexArray* VertexArray::CreateRectVertices() {
	float vertices[8] = {
		0.5f,  0.5f,  // top right
		0.5f, -0.5f,  // bottom right
	   -0.5f, -0.5f,  // bottom left
	   -0.5f,  0.5f   // top left
   };

	unsigned int indices[6] = {  // note that we start from 0!
		0, 1, 3,   // first triangle
		1, 2, 3    // second triangle
	};

	return new VertexArray(vertices, 4, indices, 6);
}

VertexArray::~VertexArray()
{
	glDeleteVertexArrays(1, &mVertexArray);
	glDeleteBuffers(1, &mVertexBuffer);
	glDeleteBuffers(1, &mIndexBuffer);
}

void VertexArray::SetActive() const
{
	glBindVertexArray(mVertexArray);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBuffer);
}
