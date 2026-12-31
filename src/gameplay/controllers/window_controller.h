#ifndef WINDOW_CONTROLLER_H
#define WINDOW_CONTROLLER_H

#include<input/input_system.h>
#include<input/common.h>

#include<platform/window.h>

class WindowController {
public:
    WindowController(Window& window, const input::InputSystem& input_system, input::ActionBus& actin_bus);
private:
    Window& m_window;
    const input::InputSystem& m_input_system;
    input::ActionBus& m_action_bus;

    void toggleFullscreen(const input::Action&) const;
    void closeWindow(const input::Action&) const;
};

#endif // WINDOW_CONTROLLER_H