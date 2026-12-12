cmake_minimum_required(VERSION 3.10.0)
project(learnopengl VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/platform/glfw_context.cpp
    src/platform/window.cpp
    src/platform/gl_context.cpp
    src/shader.cpp
    external/glad/src/glad.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    src
    external/glad/include
    external/stb
)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw glm::glm)
# cc options -lglfw3 -lGL -lX11 -lpthread -lXrandr -lXi -ldl
