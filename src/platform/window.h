#ifndef WINDOW_H
#define WINDOW_H

#include<platform/glfw_context.h>

#include<GLFW/glfw3.h>

#include<string>
#include<memory>

struct WindowConfig
{
    int glfw_context_major = 3;
    int glfw_context_minor = 3;
    int screen_width = 800;
    int screen_height = 600;
    std::string title = "glfw window";
};


struct DestroyGLFWWindow
{
    void operator()(GLFWwindow* ptr) const noexcept {
        if (ptr) glfwDestroyWindow(ptr);
    }
};

using uniqueGLFWWindow = std::unique_ptr<GLFWwindow, DestroyGLFWWindow>;


class Window
{
private:
    GLFWContext& glfw_context_;
    uniqueGLFWWindow handle_;
public:
    Window(const WindowConfig& config, GLFWContext& glfw_ctx);

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    ~Window() noexcept;

    void makeCurrent() const;
    void close();
    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();

    float getAspect() const;

    bool isKeyPressed(int key) const;

};

#endif // WINDOW_H
