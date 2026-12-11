#pragma once
#include <Gl\glew.h>
#include <glm.hpp>

struct Vertex {
	glm::vec3 poz;
	glm::vec3 color;
};

struct ShapeData {
	Vertex* vertices;
	GLuint numOfVertices;
	GLushort* indices;
	GLuint numOfIndices;
	GLsizeiptr vertexsize() const {
		return numOfVertices * sizeof(Vertex);
	}
	GLsizeiptr indexSize() const {
		return numOfIndices * sizeof(GLushort);
	}
	void cleanUp() {
		delete [] vertices;
		delete [] indices;
		numOfIndices = numOfVertices = 0;
	}
};