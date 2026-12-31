cmake_minimum_required(VERSION 3.10.0)
project(learnopengl VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    json
    URL
    https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
fetchContent_MakeAvailable(json)

find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/platform/glfw_context.cpp
    src/platform/window.cpp
    src/platform/gl_context.cpp
    src/gameplay/controllers/fly_camera_controller.cpp
    src/gameplay/controllers/window_controller.cpp
    src/renderer/camera.cpp
    src/renderer/shader.cpp
    external/glad/src/glad.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    src
    external/glad/include
    external/stb
)

target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json glfw glm::glm)
# cc options -lglfw3 -lGL -lX11 -lpthread -lXrandr -lXi -ldl
