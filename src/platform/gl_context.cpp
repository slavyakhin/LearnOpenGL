#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include<platform/gl_context.h>
#include<platform/window.h>

#include<stdexcept>


GLContext::GLContext(const Window& window)
{
    // GLAD Load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        throw std::runtime_error("platform.GLContext: Failed to initialize GLAD");
    }
}
