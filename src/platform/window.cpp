#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include<platform/window.h>
#include<platform/glfw_context.h>


#include<string_view>
#include<stdexcept>
#include<format>


static void framebuffer_size_callback(GLFWwindow* w, int width, int height) {
    glViewport(0, 0, width, height);
}


Window::Window(const WindowConfig& config, GLFWContext& glfw_ctx)
    : glfw_context_(glfw_ctx)
{
    constexpr std::string_view op = "platform.window";

    // Dependency injection guarantees GLFW is initialized
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, config.glfw_context_major);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, config.glfw_context_minor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    handle_ = uniqueGLFWWindow(
        glfwCreateWindow(
            config.screen_width,
            config.screen_height,
            config.title.c_str(),
            nullptr, nullptr
        )
    );
    if (!handle_) {
        const char* description = nullptr;
        int error = glfwGetError(&description);
        const char* desc = description ? description : "Unknown error";

        throw std::runtime_error(std::format(
            "{}: Failed to create GLFW window (error {}): {}",
            op,
            error,
            desc
        ));
    }

    glfwMakeContextCurrent(handle_.get());
    glfwSetFramebufferSizeCallback(handle_.get(), framebuffer_size_callback);
}

Window::~Window() noexcept {
    glfwTerminate();
}

void Window::makeCurrent() const {
    glfwMakeContextCurrent(handle_.get());
}

void Window::close() {
    glfwSetWindowShouldClose(handle_.get(), GLFW_TRUE);
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(handle_.get());
}

void Window::swapBuffers() {
    glfwSwapBuffers(handle_.get());
}

void Window::pollEvents() {
    glfwPollEvents();
}

float Window::getAspect() const {
    int width, height;
    glfwGetFramebufferSize(handle_.get(), &width, &height);
    return (height > 0) ? static_cast<float>(width) / static_cast<float>(height) : 1.0f;
}

bool Window::isKeyPressed(int key) const {
    return (glfwGetKey(handle_.get(), key) == GLFW_PRESS);
}
