#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>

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
    WindowConfig window_config {
        .screen_width = 720,
        .screen_height = 720,
        .title = "LearnOpenGL",
    };
    Window window(window_config, glfw_context);

    // --- GLAD: load all OpenGL function pointers ------------------------
    GLContext gl_context(window);
    
    // ---- BUILD AND LINK SHADER PROGRAM ----
    Shader shader("shaders/vertex.vs", "shaders/fragment.fs");
   
    // --- Vertices input ------------------------
    float vertices[] = {
        // positions        // colors           // texture coods
        -0.5f, -0.5f, 0,    1.0f, 0.0f, 0.0f,   0.0f, 0.0f, // bottom left
         0.5f, -0.5f, 0,    0.0f, 1.0f, 0.0f,   1.0f, 0.0f, // bottom right
         0.5f,  0.5f, 0,    0.0f, 0.0f, 1.0f,   1.0f, 1.0f, // top right
        -0.5f,  0.5f, 0,    1.0f, 1.0f, 0.0f,   0.0f, 1.0f, // top left

    };
    int indices[] = {
        0, 1, 2, // first triangle
        2, 3, 0, // second triangle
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texture attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // --- Textures ------------------------
    // Container
    unsigned int texture1;
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        
    // Load images
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);

    unsigned char *data = stbi_load("assets/textures/container.jpg", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
    
    glBindTexture(GL_TEXTURE_2D, 0);

    // Facial expression while learning OpenGL
    unsigned int texture2;
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
 
    data = stbi_load("assets/textures/awesomeface.png", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, 0);
    
    // Wireframe mode
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    // double startTime = glfwGetTime();
    // float elapsedTime, phase;
    
    while (!window.shouldClose()) {
        processInput(window);
        
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        shader.use();
        shader.setFloat("offset", offset);
        shader.setInt("texture1", 0);
        shader.setInt("texture2", 1);
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindTexture(GL_TEXTURE_2D, 0);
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
