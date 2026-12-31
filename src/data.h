#ifndef DATA_H
#define DATA_H

#include<glm/glm.hpp>

float vertices[] = {
    // positions        // texture coods
    // Cube
    // Front face (facing counter-clockwise)
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f, // left bottom
     0.5f, -0.5f,  0.5f,    1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0.0f, 1.0f,
    // Top face
    -0.5f,  0.5f,  0.5f,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,
    // Back face
     0.5f, -0.5f, -0.5f,    0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    0.0f, 1.0f,
    // Bottom face
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, 1.0f,
    // Left face
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,
    // Right face
     0.5f, -0.5f,  0.5f,    0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    0.0f, 1.0f,
};
int indices[] = {
    // Front face
    0, 1, 2,
    2, 3, 0,
    // Top face
    4, 5, 6,
    6, 7, 4,
    // Back face
    8, 9, 10,
    10, 11, 8,
    // Bottom face
    12, 13, 14,
    14, 15, 12,
    // Left face
    16, 17, 18,
    18, 19, 16,
    // Right face
    20, 21, 22,
    22, 23, 20,
};

glm::vec3 cubePositions[] = {
    glm::vec3( 0.0f, 0.0f, 0.0f),
    glm::vec3( 0.3f, 1.1f,-2.1f),
    glm::vec3( 1.2f,-1.2f,-5.7f),
    glm::vec3(-1.7f,-1.8f,-4.3f),
    glm::vec3( 2.2f, 2.5f,-3.5f),
    glm::vec3(-2.7f,-1.3f,-1.4f),
    glm::vec3(-2.2f, 2.7f,-2.3f),
    glm::vec3( 3.8f, 2.1f,-1.6f),
    glm::vec3( 3.6f,-1.3f,-2.3f),
    glm::vec3(-3.2f,-0.7f,-5.2f),
    glm::vec3( 3.3f, 0.1f,-3.1f),
    glm::vec3(-3.6f, 2.4f,-3.4f),
};

#endif // DATA_H