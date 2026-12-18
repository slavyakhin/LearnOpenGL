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

struct GameState {
    float deltaTime;

    /// Object transformation
    glm::vec3 rotationDirection;
    float rotationSpeed = glm::radians<float>(45.0f); // rotation speed, degree

    // Camera
    float yaw = glm::radians(-90.0f), pitch = 0.0f, roll = 0.0f; // radians
    glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 cameraUp= glm::vec3(0.0f, 1.0f, 0.0f);
    float cameraSpeed = 3.0f; // unit per second

    float fov = glm::radians(45.0f);
};
struct GameConfig {
    float mouse_sensivity = 0.001f; // yaw and pitch multiplyier
    float base_fov = glm::radians(45.0f);
    float min_fov = glm::radians(1.0f);
};
void processInput(Window& window, GameState& gameState, GameConfig& gameConfig);


int main() {
    
    // --- GLFW: init and configure ------------------------
    GLFWContext glfw_context{};

    // --- GLFW: create window ------------------------
    WindowConfig window_config {
        .width = 720,
        .height = 720,
        .title = "LearnOpenGL",
    };
    Window window(window_config, glfw_context);

    // --- GLAD: load all OpenGL function pointers ------------------------
    GLContext gl_context(window);
    
    // --- BUILD AND LINK SHADER PROGRAM ----
    Shader shader("shaders/vertex.vs", "shaders/fragment.fs");

    // --- Game State ------------------------
    GameState gameState;

    // --- Game Config ------------------------
    GameConfig game_config;
   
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
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    // Alpha channel in rgba (png e.g.)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_DEPTH_TEST);
    
    // --- Coordinate systems transformations ------------------------
    glm::mat4 model, view, projection;
    
    // --- Camera/view space ------------------------
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    
    gameState.cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
    gameState.cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    gameState.cameraUp = up;
    
    // Usually put this in loop. But due to simplicity of this demo, we may set the parameters once
    // One shader required
    shader.use();
    shader.setInt("texture1", 0);
    shader.setInt("texture2", 1);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glBindVertexArray(VAO);
    
    float curTime, lastTime = (float)glfwGetTime();
    while (!window.shouldClose()) {
        window.resetPerFrame();
        window.pollEvents();

        curTime = (float)glfwGetTime();

        gameState.deltaTime = curTime - lastTime;
        lastTime = curTime;

        processInput(window, gameState, game_config);
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Coordinate system transformations
        view = glm::lookAt(gameState.cameraPos, gameState.cameraPos + gameState.cameraFront, gameState.cameraUp);
        shader.setMat4("view", view);

        projection = glm::perspective(gameState.fov, window.getAspect(), 0.1f, 100.0f);
        shader.setMat4("projection", projection);

        for (auto& pos : cubePositions) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, pos);
            shader.setMat4("model", model);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        window.swapBuffers();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    
    return 0;
}

void processInput(Window& window, GameState& gameState, GameConfig& gameConfig) {
    if (window.isKeyPressed(GLFW_KEY_ESCAPE)) {
        window.close();
    }
    static bool wasf11pressed = false;
    bool f11pressed = window.isKeyPressed(GLFW_KEY_F11);
    if (!wasf11pressed && window.isKeyPressed(GLFW_KEY_F11)) {
        window.toggleFullscreen();
    }
    wasf11pressed = f11pressed;

    const float sensivity_scale =
        glm::tan(gameState.fov * 0.5f) /
        glm::tan(gameConfig.base_fov * 0.5f);
    const float current_sensitivity = gameConfig.mouse_sensivity * sensivity_scale;
    
    // Mouse camera input
    gameState.yaw += window.getMouseDelta().x * current_sensitivity;
    gameState.pitch -= window.getMouseDelta().y * current_sensitivity;
    gameState.cameraFront = glm::normalize(
        glm::vec3(
            cos(gameState.yaw) * cos(gameState.pitch),
            sin(gameState.pitch),
            sin(gameState.yaw) * cos(gameState.pitch)
        )
    );
    gameState.fov = glm::clamp(gameState.fov - glm::radians(window.getScrollDelta().y), gameConfig.min_fov, gameConfig.base_fov);

    if (window.isKeyPressed(GLFW_KEY_W)) {
        gameState.cameraPos += gameState.deltaTime * gameState.cameraSpeed * gameState.cameraFront;
    }
    if (window.isKeyPressed(GLFW_KEY_S)) {
        gameState.cameraPos -= gameState.deltaTime * gameState.cameraSpeed * gameState.cameraFront;
    }
    if (window.isKeyPressed(GLFW_KEY_D)) {
        gameState.cameraPos += gameState.deltaTime * gameState.cameraSpeed * glm::normalize(glm::cross(gameState.cameraFront, gameState.cameraUp));
    }
    if (window.isKeyPressed(GLFW_KEY_A)) {
        gameState.cameraPos -= gameState.deltaTime * gameState.cameraSpeed * glm::normalize(glm::cross(gameState.cameraFront, gameState.cameraUp));
    }

}
