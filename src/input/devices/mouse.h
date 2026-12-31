#ifndef MOUSE_H
#define MOUSE_H

#include<unordered_map>

#include<input/common.h>
#include<input/devices/mouse_types.h>
#include<input/input_system.h>

#include<utils/event_bus.hpp>
#include<utils/broadcast.hpp>

namespace input {

class Mouse : public IDevice {
public:
    Mouse(EventBus& platform_bus) {
        platform_bus.subscribe<mouse::MouseButtonEvent>([this](const mouse::MouseButtonEvent& event){ this->handleMouseButtonEvent(event); });
        platform_bus.subscribe<mouse::CursorPosEvent>([this](const mouse::CursorPosEvent& event){ this->handleCursorPosEvent(event); });
        platform_bus.subscribe<input::WindowFocusEvent>([this](const input::WindowFocusEvent& event){ this->handleWindowFocusEvent(event); });
        platform_bus.subscribe<mouse::ScrollEvent>([this](const mouse::ScrollEvent& event){ this->handleScrollEvent(event); });
    }
private:
    void dispatch() {
        flushCursorPos();
        flushScroll();
    }

    // BUTTON
    void handleMouseButtonEvent(const mouse::MouseButtonEvent& event) {
        /** @todo key -> internal cast*/
        InputId internal_input_id = static_cast<InputId>(event.button);

        Action action {
            .x = static_cast<float>(event.action == mouse::ButtonAction::Press),
            .y = 0.0f,
            .z = 0.0f,
        };

        m_internal_broadcast->publish(InputEvent{
            .device_id = m_device_id,
            .internal_input_id = internal_input_id,
            .action = action,
        });
    }

    // CURSOR POS
    void handleWindowFocusEvent(const input::WindowFocusEvent& event) {
        if (!event.focused) {
            m_first_mouse = true;
        }
    }

    void handleCursorPosEvent(const mouse::CursorPosEvent& event) {
        float xpos = static_cast<float>(event.xpos);
        float ypos = static_cast<float>(event.ypos);
        if (m_first_mouse) {
            m_cursor_last_x = xpos;
            m_cursor_last_y = ypos;
            m_first_mouse = false;
        }
        m_cursor_delta_x += xpos - m_cursor_last_x;
        m_cursor_delta_y += ypos - m_cursor_last_y;
        m_cursor_last_x = xpos;
        m_cursor_last_y = ypos;
    }
    // Publish action and reset state
    void flushCursorPos() {
        Action cursor_action {
            .x = m_cursor_delta_x,
            .y = m_cursor_delta_y,
            .z = 0.0f,
        };
        m_internal_broadcast->publish(InputEvent {
            .device_id = m_device_id,
            .internal_input_id = mouse::CURSOR_ID,
            .action = cursor_action,
        });
        resetCursorDelta();
    }
    void resetCursorDelta() {
        m_cursor_delta_x = 0.0f;
        m_cursor_delta_y = 0.0f;
    }
    
    // SCROLL
    void handleScrollEvent(const mouse::ScrollEvent& event) {
        m_scroll_xoffset += static_cast<float>(event.xoffset);
        m_scroll_yoffset += static_cast<float>(event.yoffset);
    }
    // Publish action and reset state
    void flushScroll() {
        Action scroll_action {
            .x = m_scroll_xoffset,
            .y = m_scroll_yoffset,
            .z = 0.0f,
        };
        m_internal_broadcast->publish(InputEvent{
            .device_id = m_device_id,
            .internal_input_id = mouse::SCROLL_ID,
            .action = scroll_action,
        });
        resetScroll();
    }
    void resetScroll() {
        m_scroll_xoffset = 0.0f;
        m_scroll_yoffset = 0.0f;
    }

private:

    virtual const std::unordered_map<InputId, InputName>& getInputIdToName() const {
        return m_input_id_to_name;
    }
    const std::unordered_map<InputId, InputName>& m_input_id_to_name = mouse::id_to_name;

    // Cursor pos state
    bool m_first_mouse = true;
    float m_cursor_last_x, m_cursor_last_y;
    float m_cursor_delta_x, m_cursor_delta_y;

    // Scroll delta state
    float m_scroll_xoffset = 0.0f;
    float m_scroll_yoffset = 0.0f;

};

}

#endif // MOUSE_H