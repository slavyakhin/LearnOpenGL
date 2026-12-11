#ifndef GLFW_CONTEXT_H
#define GLFW_CONTEXT_H

class GLFWContext
{
public:
    GLFWContext();
    GLFWContext(const GLFWContext&) = delete;
    GLFWContext& operator=(const GLFWContext&) = delete;
    GLFWContext(GLFWContext&&) = delete;
    GLFWContext& operator=(GLFWContext&&) = delete;

    ~GLFWContext() noexcept;
};


#endif // GLFW_CONTEXT_H
