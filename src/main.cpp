#include<iostream>
#include<memory>

#include<utils/event_bus.hpp>
#include<utils/key_bus.hpp>

#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>

#include<platform/glfw_context.h>
#include<platform/window.h>
#include<platform/gl_context.h>

#include<renderer/camera.h>
#include<renderer/shader.h>

#include<input/actions.h>
#include<input/input_system.h>
#include<input/devices/keyboard.h>
#include<input/devices/mouse.h>

#include<gameplay/controllers/fly_camera_controller.h>
#include<gameplay/controllers/window_controller.h>


// DEMO DATA
#include<data.h>


struct GameState {
    float deltaTime;
};
struct GameConfig {
    float mouse_sensivity = 0.001f; // yaw and pitch multiplyier
    float base_fov = glm::radians(45.0f);
    float min_fov = glm::radians(1.0f);
};


int main() {

    // === PLATFORM INITIALIZATION ===
    EventBus platform_bus{};

    // --- GLFW: init and configure ------------------------
    GLFWContext glfw_context{};
    
    // --- GLFW: create window ------------------------
    WindowConfig window_config {
        .width = 720,
        .height = 720,
        .title = "LearnOpenGL",
    };
    Window window(window_config, glfw_context, platform_bus);
    
    // --- GLAD: load all OpenGL function pointers ------------------------
    GLContext gl_context(window);
    
    // --- BUILD AND LINK SHADER PROGRAM ----
    Shader shader("shaders/vertex.vs", "shaders/fragment.fs");

    // === INPUT INITIALIZATION ===
    KeyBus<input::ActionId, input::Action> action_bus;
    input::InputSystem input_system(action_bus);

    input_system.registerDevice(std::make_unique<input::Keyboard>(platform_bus));
    input_system.registerDevice(std::make_unique<input::Mouse>(platform_bus));
    
    for (const auto& [id, name] : actions::actions) {
        input_system.registerAction(id, name);
    }
    
    input_system.bind(keyboard::KEY_W_NAME, actions::MOVE_FORWARD_NAME);
    input_system.bind(keyboard::KEY_S_NAME, actions::MOVE_BACKWARD_NAME);
    input_system.bind(keyboard::KEY_A_NAME, actions::STRAFE_LEFT_NAME);
    input_system.bind(keyboard::KEY_D_NAME, actions::STRAFE_RIGHT_NAME);

    input_system.bind(mouse::CURSOR_NAME, actions::LOOK_NAME);
    input_system.bind(mouse::SCROLL_NAME, actions::ZOOM_NAME);

    input_system.bind(keyboard::KEY_F11_NAME, actions::TOGGLE_FULLSCREEN_NAME);
    input_system.bind(keyboard::KEY_ESCAPE_NAME, actions::CLOSE_WINDOW_NAME);
    
    // --- Game State ------------------------
    GameState gameState;
    
    // --- Game Config ------------------------
    GameConfig game_config;

    // --- Camera ------------------------
    Camera camera(glm::vec3(0.0f, 0.0f, 3.0f),
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    // --- Camera controller ------------------------
    FlyCameraController flyCameraController(input_system, camera, 3.0f);
    WindowController windowController(window, input_system, action_bus);

   
    // --- Vertices input ------------------------
    // INCLUDED IN DATA_H
   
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
    
    // Usually put this in the loop. But due to simplicity of this demo, we may set the parameters once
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
        window.pollEvents();
        input_system.update();

        curTime = (float)glfwGetTime();
        gameState.deltaTime = curTime - lastTime;

        // --- Update scene ---
        flyCameraController.update(gameState.deltaTime);
        
        // --- Render scene ---
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // Coordinate system transformations
        glm::mat4 view = camera.calculateViewMatrix();
        shader.setMat4("view", view);
        
        // projection = glm::perspective(gameState.fov, window.getAspect(), 0.1f, 100.0f);
        glm::mat4 projection = camera.calculateProjectionMatrix(window.getAspect());
        shader.setMat4("projection", projection);
        
        for (auto& pos : cubePositions) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, pos);
            shader.setMat4("model", model);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }
        
        window.swapBuffers();
        lastTime = curTime;
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    
    return 0;
}
