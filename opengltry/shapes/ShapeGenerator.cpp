#include "ShapeGenerator.h"

ShapeData ShapeGenerator::getTriangle() {

    ShapeData shapeData;
    GLfloat TRIANGLE_TWO_Z = 0.30f, TRIANGLE_THREE_Z = 0.60f;

    Vertex vertices[] = {
    glm::vec3(0.0f,0.0f,TRIANGLE_TWO_Z),
    glm::vec3(0.0f,0.0f,1.0f),
    glm::vec3(+1.0f,1.0f,TRIANGLE_TWO_Z),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(-1.0f,1.0f,TRIANGLE_THREE_Z),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(-1.0f,-1.0f,TRIANGLE_THREE_Z),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(1.0f,-1.0f,TRIANGLE_TWO_Z),
    glm::vec3(0.0f,1.0f,0.0f),
    glm::vec3(0.5f,0.0f,TRIANGLE_THREE_Z),
    glm::vec3(1.0f,0.0f,0.0f) };


    shapeData.numOfVertices = sizeof(vertices) / sizeof(*vertices);
    shapeData.vertices = new Vertex[shapeData.numOfVertices];
    memcpy(shapeData.vertices, vertices, sizeof(vertices));
    GLushort indices[] = { 0,1,2, 0,3,4, 2,5,3 };
    shapeData.numOfIndices = sizeof(indices) / sizeof(*indices);
    shapeData.indices = new GLushort[shapeData.numOfIndices];
    memcpy(shapeData.indices, indices, sizeof(indices));

    return shapeData;
}

ShapeData ShapeGenerator::makeCube() {
    ShapeData shapeData;
    Vertex vertices[] =
    {
        glm::vec3(-1.0f, +1.0f, +1.0f), // 0
        glm::vec3(+1.0f, +0.0f, +0.0f),

        glm::vec3(+1.0f, +1.0f, +1.0f), // 1
        glm::vec3(+0.0f, +1.0f, +0.0f),

        glm::vec3(+1.0f, +1.0f, -1.0f), // 2
        glm::vec3(+0.0f, +0.0f, +1.0f),

        glm::vec3(-1.0f, +1.0f, -1.0f), // 3
        glm::vec3(+1.0f, +1.0f, +1.0f),

        glm::vec3(-1.0f, +1.0f, -1.0f), // 4
        glm::vec3(+1.0f, +0.0f, +1.0f),

       glm::vec3(+1.0f, +1.0f, -1.0f), // 5
        glm::vec3(+0.0f, +0.5f, +0.2f),

        glm::vec3(+1.0f, -1.0f, -1.0f), // 6
        glm::vec3(+0.8f, +0.6f, +0.4f),

        glm::vec3(-1.0f, -1.0f, -1.0f), // 7
        glm::vec3(+0.3f, +1.0f, +0.5f),

        glm::vec3(+1.0f, +1.0f, -1.0f), // 8
        glm::vec3(+0.2f, +0.5f, +0.2f),

        glm::vec3(+1.0f, +1.0f, +1.0f), // 9
        glm::vec3(+0.9f, +0.3f, +0.7f),

        glm::vec3(+1.0f, -1.0f, +1.0f), // 10
        glm::vec3(+0.3f, +0.7f, +1.0f),

        glm::vec3(+1.0f, -1.0f, -1.0f), // 11
        glm::vec3(+0.5f, +0.7f, +0.5f),

        glm::vec3(-1.0f, +1.0f, +1.0f), // 12
        glm::vec3(+0.7f, +0.8f, +0.2f),

        glm::vec3(-1.0f, +1.0f, -1.0f), // 13
        glm::vec3(+0.5f, +0.7f, +0.3f),

        glm::vec3(-1.0f, -1.0f, -1.0f), // 14
        glm::vec3(+0.4f, +0.7f, +0.7f),

        glm::vec3(-1.0f, -1.0f, +1.0f), // 15
        glm::vec3(+0.2f, +0.5f, +1.0f),

        glm::vec3(+1.0f, +1.0f, +1.0f), // 16
        glm::vec3(+0.6f, +1.0f, +0.7f),

        glm::vec3(-1.0f, +1.0f, +1.0f), // 17
        glm::vec3(+0.6f, +0.4f, +0.8f),

        glm::vec3(-1.0f, -1.0f, +1.0f), // 18
        glm::vec3(+0.2f, +0.8f, +0.7f),

        glm::vec3(+1.0f, -1.0f, +1.0f), // 19
        glm::vec3(+0.2f, +0.7f, +1.0f),

        glm::vec3(+1.0f, -1.0f, -1.0f), // 20
        glm::vec3(+0.8f, +0.3f, +0.7f),

        glm::vec3(-1.0f, -1.0f, -1.0f), // 21
        glm::vec3(+0.8f, +0.9f, +0.5f),

        glm::vec3(-1.0f, -1.0f, +1.0f), // 22
        glm::vec3(+0.5f, +0.8f, +0.5f),

        glm::vec3(+1.0f, -1.0f, +1.0f), // 23
        glm::vec3(+0.9f, +1.0f, +0.2f)
    };

    GLushort indices[] = {
        0,   1,  2,  0,  2,  3, // Top
        4,   5,  6,  4,  6,  7, // Front
        8,   9, 10,  8, 10, 11, // Right
        12, 13, 14, 12, 14, 15, // Left
        16, 17, 18, 16, 18, 19, // Back
        20, 22, 21, 20, 23, 22 // Bottom
    };

    shapeData.numOfVertices = sizeof(vertices) / sizeof(*vertices);
    shapeData.vertices = new Vertex[shapeData.numOfVertices];
    memcpy(shapeData.vertices, vertices, sizeof(vertices));

    shapeData.numOfIndices = sizeof(indices) / sizeof(*indices);
    shapeData.indices = new GLushort[shapeData.numOfIndices];
    memcpy(shapeData.indices, indices, sizeof(indices));

    return shapeData;
}