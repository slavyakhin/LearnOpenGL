#include<iostream>

#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>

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

float ex, ey, ez;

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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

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
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
 
    data = stbi_load("assets/textures/awesomeface.png", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, 0);

    // Wireframe mode
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_DEPTH_TEST);
    
    // --- Transformation ------------------------
    float curTime;
    float factor;
    glm::mat4 trans;

    // --- Coordinate systems transformations ------------------------
    glm::mat4 model, view, projection;
    glm::mat4 model_r = glm::mat4(1.0f);

    // --- Input rotation ------------------------
    float rs = glm::radians<float>(1.0f); // rotation speed, degree per frame

    while (!window.shouldClose()) {
        ex = 0.0f;
        ey = 0.0f;
        ez = 0.0f;
        processInput(window);
        curTime = (float)glfwGetTime();
        
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        shader.use();
        shader.setFloat("offset", offset / 5);
        shader.setInt("texture1", 0);
        shader.setInt("texture2", 1);


        // Coordinate system transformations
        // model = glm::mat4(1.0f);
        // model_r = glm::rotate(model_r, curTime * glm::radians<float>(50.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        model_r = glm::rotate(model_r, ex * rs, glm::vec3(1.0f, 0.0f, 0.0f));
        model_r = glm::rotate(model_r, ey * rs, glm::vec3(0.0f, 1.0f, 0.0f));
        model_r = glm::rotate(model_r, ez * rs, glm::vec3(0.0f, 0.0f, 1.0f));
        // shader.setMat4("model", model);
        view = glm::mat4(1.0f);
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
        shader.setMat4("view", view);
        projection = glm::perspective(glm::radians(45.0f), window.getAspect(), 0.1f, 100.0f);
        shader.setMat4("projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);
        
        glBindVertexArray(VAO);

        trans = glm::mat4(1.0f);
        // trans = glm::rotate(trans, curTime / 5, glm::vec3(0.0f, 0.0f, 1.0f));>
        // trans = glm::translate(trans, glm::vec3(0.5f, 0.5f, 0.0f));
        shader.setMat4("transform", trans);

        for (auto& pos : cubePositions) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, pos);
            model = model * model_r;
            shader.setMat4("model", model);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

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

    if (window.isKeyPressed(GLFW_KEY_LEFT)) {
        offset += -0.1f;
        ey = -1.0f;
    }
    if (window.isKeyPressed(GLFW_KEY_RIGHT)) {
        offset += 0.1f;
        ey = 1.0f;
    }
    if (window.isKeyPressed(GLFW_KEY_UP)) {
        ex = -1.0f;
    }
    if (window.isKeyPressed(GLFW_KEY_DOWN)) {
        ex = 1.0f;
    }
}
