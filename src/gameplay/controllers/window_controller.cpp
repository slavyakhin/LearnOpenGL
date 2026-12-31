#include<gameplay/controllers/window_controller.h>

#include<input/input_system.h>
#include<input/common.h>

#include<input/actions.h>

#include<platform/window.h>

WindowController::WindowController(Window& window, const input::InputSystem& input_system, input::ActionBus& actin_bus) 
    : m_window(window),
    m_input_system(input_system),
    m_action_bus(actin_bus)
{
    m_action_bus.subscribe(actions::TOGGLE_FULLSCREEN_ID, [this](const input::Action& action){ this->toggleFullscreen(action); });
    m_action_bus.subscribe(actions::CLOSE_WINDOW_ID, [this](const input::Action& action){ this->closeWindow(action); });
}

void WindowController::toggleFullscreen(const input::Action& action) const {
    if (action.x == 1.0f) {
        m_window.toggleFullscreen();
    }
}

void WindowController::closeWindow(const input::Action& action) const {
    if (action.x == 1.0f) {
        m_window.close();
    }
}
