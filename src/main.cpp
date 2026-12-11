#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>

#include<platform/glfw_context.h>
#include<platform/window.h>
#include<platform/gl_context.h>
#include<shader.h>

#define PI 3.141592f
#define TWO_PI 6.283185f
#define THREE_PI 9.424777f

void processInput(Window& window);

float offset = 0.0f;

int main() {
    
    // --- GLFW: init and configure ------------------------
    GLFWContext glfw_context{};

    // --- GLFW: create window ------------------------
    WindowConfig window_config {.title = "LearnOpenGL"};
    Window window(window_config, glfw_context);

    // --- GLAD: load all OpenGL function pointers ------------------------
    GLContext gl_context(window);
    
    // ---- BUILD AND LINK SHADER PROGRAM ----
    Shader shader("shaders/vertex.vs", "shaders/fragment.fs");
   
    // --- Vertices input ------------------------
    float vertices[] = {
        -0.5f, -0.5f, 0, 0.0f,
        0.5f, -0.5f, 0, 0.0f,
        0.0f, 0.5f, 0, 0.0f
    };
    int indices[] = {
        0, 1, 2,
    };
    
    // --- VAO: Vertex Array Object ------------------------
    // --- VBO: Vertex Buffer Object ------------------------
    // --- EBO: Element Buffer Object ------------------------
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    
    // Copy vertices array in the buffer for OpenGL to use
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Copy indices array in the buffer for OpenGL to use
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // --- Per vertex attribute ------------------------
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Wireframe mode
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    double startTime = glfwGetTime();
    float elapsedTime, phase;
    
    while (!window.shouldClose()) {
        processInput(window);
        shader.setFloat("offset", offset);
        
        elapsedTime = static_cast<float>(glfwGetTime() - startTime);
        phase = std::fmod(elapsedTime/5.0f, 3.0f);
        shader.setFloat("phase", phase);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        // glUseProgram(shaderProgram);
        shader.use();

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
        
        window.swapBuffers();
        window.pollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    shader.deleteProgram();

    glfwTerminate();

    return 0;
}

void processInput(Window& window) {
    if (window.isKeyPressed(GLFW_KEY_ESCAPE))
        window.close();

    if (window.isKeyPressed(GLFW_KEY_LEFT))
        offset += -0.1f;
    if (window.isKeyPressed(GLFW_KEY_RIGHT))
        offset += 0.1f;
}
