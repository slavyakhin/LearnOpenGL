#ifndef WINDOW_H
#define WINDOW_H

#include<platform/glfw_context.h>

#include<GLFW/glfw3.h>
#include<glm/glm.hpp>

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
private:
    GLFWContext& glfw_context_;
    uniqueGLFWWindow handle_;
    
    int last_xpos = 0, last_ypos = 0;
    int last_width = 800, last_height = 600;
    bool windowed = true;
    void goFullscreeen();
    void goWindowed();
    
    bool firstMouse_ = true;
    double mouse_last_x_ = 0.0f, mouse_last_y_ = 0.0f;
    glm::vec2 mouse_delta = glm::vec2(0.0f, 0.0f);
    glm::vec2 scroll_delta = glm::vec2(0.0f, 0.0f);

    static void KeyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);
    static void FocusCallBack(GLFWwindow* w, int focuded);
    static void MouseCallBack(GLFWwindow* w, double xpos, double ypos);
    static void ScrollCallBack(GLFWwindow* w, double xoffset, double yoffset);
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
    void toggleFullscreen() ;

    void swapBuffers();
    void resetPerFrame();
    void pollEvents();

    float getAspect() const;

    bool isKeyPressed(int key) const;
    glm::vec2 getMouseDelta() const;
    glm::vec2 getScrollDelta() const;
};

#endif // WINDOW_H
