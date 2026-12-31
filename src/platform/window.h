#ifndef WINDOW_H
#define WINDOW_H

#include<utils/event_bus.hpp>

#include<platform/glfw_context.h>

#include<GLFW/glfw3.h>

#include<string>
#include<memory>

struct WindowConfig
{
    int glfw_context_major = 3;
    int glfw_context_minor = 3;
    int width = 800;
    int height = 600;
    bool windowed = true;
    std::string title = "glfw window";
};


struct DestroyGLFWWindow
{
    void operator()(GLFWwindow* ptr) const noexcept {
        if (ptr){
            glfwDestroyWindow(ptr);
        }
    }
};

using uniqueGLFWWindow = std::unique_ptr<GLFWwindow, DestroyGLFWWindow>;


class Window
{
public:
    Window(const WindowConfig& config, GLFWContext& glfw_ctx, EventBus& event_bus);

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    ~Window() noexcept;

    void makeCurrent() const;
    void close();
    bool shouldClose() const;
    void toggleFullscreen() ;

    void swapBuffers();
    void pollEvents();

    float getAspect() const;

private:
    GLFWContext& glfw_context_;
    uniqueGLFWWindow handle_;

    EventBus& event_bus;
    
    int last_xpos = 0, last_ypos = 0;
    int last_width = 800, last_height = 600;
    bool windowed = true;
    void goFullscreeen();
    void goWindowed();

    static void FramebufferSizeCallback(GLFWwindow* w, int width, int height);
    static void KeyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);
    static void MouseButtonCallback(GLFWwindow* w, int button, int action, int mods);
    static void WindowFocusCallBack(GLFWwindow* w, int focuded);
    static void CursorPosCallBack(GLFWwindow* w, double xpos, double ypos);
    static void ScrollCallBack(GLFWwindow* w, double xoffset, double yoffset);

};

#endif // WINDOW_H
