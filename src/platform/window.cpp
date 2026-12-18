#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>

#include<platform/window.h>
#include<platform/glfw_context.h>
#include<platform/glfw_helper.h>

#include<iostream>
#include<iomanip>
#include<string_view>
#include<stdexcept>
#include<format>


static void framebuffer_size_callback(GLFWwindow* w, int width, int height) {
    glViewport(0, 0, width, height);
}

void Window::KeyCallback(GLFWwindow* w, int key, int scancode, int action, int mods) {
    Window* window = static_cast<Window*>(glfwGetWindowUserPointer(w));

    // TODO: publish event in a bus, so then input system can handle it
    // window.key_publish(key, scancode, action, mods);
}

void Window::FocusCallBack(GLFWwindow* w, int focused) {
    Window* window = static_cast<Window*>(glfwGetWindowUserPointer(w));

    if (window && !focused) {
        window->firstMouse_ = true;
    }
}

void Window::MouseCallBack(GLFWwindow* w, double xpos, double ypos) {
    Window* window = static_cast<Window*>(glfwGetWindowUserPointer(w));
    if (!window) {
        return;
    }

    if (window->firstMouse_) {
        window->mouse_last_x_ = xpos; // DEBUG
        window->mouse_last_y_ = ypos; // DEBUG
        window->firstMouse_ = false;
    }

    window->mouse_delta += glm::vec2(
        static_cast<float>(xpos - window->mouse_last_x_),
        static_cast<float>(ypos - window->mouse_last_y_)
    );
    window->mouse_last_x_ = xpos;
    window->mouse_last_y_ = ypos;
}

void Window::ScrollCallBack(GLFWwindow* w, double xoffset, double yoffset) {
    Window* window = static_cast<Window*>(glfwGetWindowUserPointer(w));
    if (!window) {
        return;
    }

    window->scroll_delta += glm::vec2(
        static_cast<float>(xoffset),
        static_cast<float>(yoffset)
    );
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
            config.width,
            config.height,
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
    glfwGetWindowPos(handle_.get(), &last_xpos, &last_ypos);
    glfwGetWindowSize(handle_.get(), &last_width, &last_height);
    windowed = config.windowed;
    if (windowed) {
        goWindowed();
    } else {
        goFullscreeen();
    }

    glfwSetWindowUserPointer(handle_.get(), this);
    glfwSetInputMode(handle_.get(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    if (glfwRawMouseMotionSupported()) {
        glfwSetInputMode(handle_.get(), GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }

    glfwMakeContextCurrent(handle_.get());
    // Callbacks
    glfwSetFramebufferSizeCallback(handle_.get(), framebuffer_size_callback);
    glfwSetKeyCallback(handle_.get(), KeyCallback);
    glfwSetWindowFocusCallback(handle_.get(), FocusCallBack);
    glfwSetCursorPosCallback(handle_.get(), MouseCallBack);
    glfwSetScrollCallback(handle_.get(), ScrollCallBack);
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

void Window::goFullscreeen() {
    GLFWmonitor* monitor = glfwHelperGetCurrentMonitor(handle_.get());
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    if (!monitor || !mode) return;
    glfwSetWindowMonitor(handle_.get(), monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
}

void Window::goWindowed() {
    glfwSetWindowMonitor(handle_.get(), nullptr, last_xpos, last_ypos, last_width, last_height, 0);
}

void Window::toggleFullscreen() {
    if (windowed) {
        goFullscreeen();
    } else {
        goWindowed();
    }
    windowed = !windowed;
}

void Window::swapBuffers() {
    glfwSwapBuffers(handle_.get());
}

void Window::resetPerFrame() {
    mouse_delta = glm::vec2(0.0f, 0.0f);
    scroll_delta = glm::vec2(0.0f, 0.0f);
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

glm::vec2 Window::getMouseDelta() const {
    return mouse_delta;
}

glm::vec2 Window::getScrollDelta() const {
    return scroll_delta;
}
