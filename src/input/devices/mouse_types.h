#ifndef MOUSE_TYPES_H
#define MOUSE_TYPES_H

#include<cstdint>
#include<unordered_map>

#include<input/common.h>

namespace mouse {

// --- CURSOR --- 
constexpr input::InputName CURSOR_NAME = "cursor";
constexpr input::InputId CURSOR_ID = 32;

struct CursorPosEvent {
    double xpos, ypos;
};


// --- SCROLL --- 
constexpr input::InputName SCROLL_NAME = "scroll";
constexpr input::InputId SCROLL_ID = 33;

struct ScrollEvent {
    double xoffset, yoffset;
};


// --- BUTTON ---
namespace Mods {
    using Mask = std::uint32_t;

    constexpr Mask SHIFT = 0x0001;
    constexpr Mask CONTROL = 0x0002;
    constexpr Mask ALT = 0x0004;
    constexpr Mask SUPER = 0x0008;
    constexpr Mask CAPS_LOCK = 0x0010;
    constexpr Mask NUM_LOCK = 0x0020;
}

enum class ButtonAction {
    Release = 0,
    Press = 1,
    Repeat = 2,
};

struct MouseButtonEvent {
    input::InputId button;
    ButtonAction action;
    Mods::Mask mods;
};

/**
 * @brief All supported mouse buttons.
 * @warning Carefully use `static_cast<int>(Key key)` to get GLFW's macros, glfw use signed int, -1 for UNKNOWN
 * 
 * Mouse buttons [glfw doc](https://www.glfw.org/docs/3.3/group__buttons.html)
 */

constexpr input::InputName MOUSE_BUTTON_1_NAME = "MOUSE_BUTTON_1";
constexpr input::InputId MOUSE_BUTTON_1_ID = 0; // left

constexpr input::InputName MOUSE_BUTTON_2_NAME = "MOUSE_BUTTON_2";
constexpr input::InputId MOUSE_BUTTON_2_ID = 1; // right

constexpr input::InputName MOUSE_BUTTON_3_NAME = "MOUSE_BUTTON_3";
constexpr input::InputId MOUSE_BUTTON_3_ID = 2; // middle/wheel

constexpr input::InputName MOUSE_BUTTON_4_NAME = "MOUSE_BUTTON_4";
constexpr input::InputId MOUSE_BUTTON_4_ID = 3; // side back/lower

constexpr input::InputName MOUSE_BUTTON_5_NAME = "MOUSE_BUTTON_5";
constexpr input::InputId MOUSE_BUTTON_5_ID = 4; // side front/uppper

constexpr input::InputName MOUSE_BUTTON_6_NAME = "MOUSE_BUTTON_6";
constexpr input::InputId MOUSE_BUTTON_6_ID = 5;

constexpr input::InputName MOUSE_BUTTON_7_NAME = "MOUSE_BUTTON_7";
constexpr input::InputId MOUSE_BUTTON_7_ID = 6;

constexpr input::InputName MOUSE_BUTTON_8_NAME = "MOUSE_BUTTON_8";
constexpr input::InputId MOUSE_BUTTON_8_ID = 7;

constexpr input::InputName MOUSE_BUTTON_LAST_NAME = "MOUSE_BUTTON_LAST";
constexpr input::InputId MOUSE_BUTTON_LAST_ID = MOUSE_BUTTON_8_ID;

constexpr input::InputName MOUSE_BUTTON_LEFT_NAME = "MOUSE_BUTTON_LEFT";
constexpr input::InputId MOUSE_BUTTON_LEFT_ID = MOUSE_BUTTON_1_ID;

constexpr input::InputName MOUSE_BUTTON_RIGHT_NAME = "MOUSE_BUTTON_RIGHT";
constexpr input::InputId MOUSE_BUTTON_RIGHT_ID = MOUSE_BUTTON_2_ID;

constexpr input::InputName MOUSE_BUTTON_MIDDLE_NAME = "MOUSE_BUTTON_MIDDLE";
constexpr input::InputId MOUSE_BUTTON_MIDDLE_ID = MOUSE_BUTTON_3_ID;


const std::unordered_map<input::InputId, input::InputName> id_to_name { // unordered map still isn't constexpr in C++20
    {CURSOR_ID, CURSOR_NAME},
    {SCROLL_ID, SCROLL_NAME},

    {MOUSE_BUTTON_MIDDLE_ID, MOUSE_BUTTON_MIDDLE_NAME},
    {MOUSE_BUTTON_RIGHT_ID, MOUSE_BUTTON_RIGHT_NAME},
    {MOUSE_BUTTON_LEFT_ID, MOUSE_BUTTON_LEFT_NAME},
    {MOUSE_BUTTON_LAST_ID, MOUSE_BUTTON_LAST_NAME},
    {MOUSE_BUTTON_8_ID, MOUSE_BUTTON_8_NAME},
    {MOUSE_BUTTON_7_ID, MOUSE_BUTTON_7_NAME},
    {MOUSE_BUTTON_6_ID, MOUSE_BUTTON_6_NAME},
    {MOUSE_BUTTON_5_ID, MOUSE_BUTTON_5_NAME},
    {MOUSE_BUTTON_4_ID, MOUSE_BUTTON_4_NAME},
    {MOUSE_BUTTON_3_ID, MOUSE_BUTTON_3_NAME},
    {MOUSE_BUTTON_2_ID, MOUSE_BUTTON_2_NAME},
    {MOUSE_BUTTON_1_ID, MOUSE_BUTTON_1_NAME},
};

} // namespace mouse

#endif // MOUSE_TYPES_H