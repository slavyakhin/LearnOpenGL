#ifndef KEYBOARD_H
#define KEYBOARD_H

#include<unordered_map>

#include<input/devices/keyboard_types.h>

#include<input/common.h>
#include<input/input_system.h>
#include<utils/event_bus.hpp>
#include<utils/broadcast.hpp>

namespace input {

class Keyboard : public IDevice {
public:
    Keyboard(EventBus& platform_bus) {
        platform_bus.subscribe<keyboard::KeyEvent>([this](const keyboard::KeyEvent& event){ this->handleKeyEvent(event); });
    }
private:
    void dispatch() {} // No need
    void handleKeyEvent(const keyboard::KeyEvent& event) {
        /** @todo key -> internal inputId cast*/
        InputId internal_input_id = static_cast<InputId>(event.key);

        Action action {
            .x = static_cast<float>(event.action == keyboard::KeyAction::Press),
            .y = 0.0f,
            .z = 0.0f,
        };

        m_internal_broadcast->publish(InputEvent{
            .device_id = m_device_id,
            .internal_input_id = internal_input_id,
            .action = action,
        });
    }
private:
    virtual const std::unordered_map<InputId, InputName>& getInputIdToName() const {
        return m_input_id_to_name;
    }
    const std::unordered_map<InputId, InputName>& m_input_id_to_name = keyboard::id_to_name;
};


} // namespace closed

#endif // KEYBOARD_H