#include<platform/glfw_context.h>

#include<GLFW/glfw3.h>

#include<string_view>
#include<stdexcept>
#include<format>


GLFWContext::GLFWContext()
{
    constexpr std::string_view op = "platform.glfw_context";

    if (!glfwInit()) {
        const char* description = nullptr;
        int error = glfwGetError(&description);
        const char* desc = description ? description : "Unknown error";

        throw std::runtime_error(std::format(
            "{}: Failed to init GLFW (error {}): {}",
            op,
            error,
            desc
        ));
    }
}

GLFWContext::~GLFWContext() noexcept
{
    glfwTerminate();
}
