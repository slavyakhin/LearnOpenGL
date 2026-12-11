#ifndef GL_CONTEXT_H
#define GL_CONTEXT_H

#include<platform/window.h>


// RAII wrapper
class GLContext
{
public:
    GLContext(const Window& window);

    GLContext(const GLContext&) = delete;
    GLContext& operator=(const GLContext&) = delete;
    GLContext(GLContext&&) = delete;
    GLContext& operator=(GLContext&&) = delete;

    ~GLContext() noexcept = default;
};

#endif // GL_CONTEXT_H
