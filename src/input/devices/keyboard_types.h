#ifndef KEYBOARD_TYPES_H
#define KEYBOARD_TYPES_H

#include<cstdint>

namespace keyboard {

namespace Mods {
    using Mask = std::uint32_t;

    constexpr Mask SHIFT = 0x0001;
    constexpr Mask CONTROL = 0x0002;
    constexpr Mask ALT = 0x0004;
    constexpr Mask SUPER = 0x0008;
    constexpr Mask CAPS_LOCK = 0x0010;
    constexpr Mask NUM_LOCK = 0x0020;
}

enum class KeyAction {
    Release = 0,
    Press = 1,
    Repeat = 2,
};

struct KeyEvent {
    input::InputId key;
    int scancode;
    KeyAction action;
    Mods::Mask mods;
};

/**
 * @brief All supported keyboard keys.
 * 
 * Keyboard keys [glfw doc](https://www.glfw.org/docs/3.3/group__keys.html)
 * 
 * @legacy 2000-3000 Gamepad Buttons [group gamepad buttons](https://www.glfw.org/docs/3.3/group__gamepad__buttons.html)
 */
constexpr input::InputName KEY_SPACE_NAME = "KEY_SPACE";
constexpr input::InputId KEY_SPACE_ID = 32;

constexpr input::InputName KEY_APOSTROPHE_NAME = "KEY_APOSTROPHE";
constexpr input::InputId KEY_APOSTROPHE_ID = 39; /* ' */

constexpr input::InputName KEY_COMMA_NAME = "KEY_COMMA";
constexpr input::InputId KEY_COMMA_ID = 44; /* , */

constexpr input::InputName KEY_MINUS_NAME = "KEY_MINUS";
constexpr input::InputId KEY_MINUS_ID = 45; /* - */

constexpr input::InputName KEY_PERIOD_NAME = "KEY_PERIOD";
constexpr input::InputId KEY_PERIOD_ID = 46; /* . */

constexpr input::InputName KEY_SLASH_NAME = "KEY_SLASH";
constexpr input::InputId KEY_SLASH_ID = 47; /* / */

constexpr input::InputName KEY_0_NAME = "KEY_0";
constexpr input::InputId KEY_0_ID = 48;

constexpr input::InputName KEY_1_NAME = "KEY_1";
constexpr input::InputId KEY_1_ID = 49;

constexpr input::InputName KEY_2_NAME = "KEY_2";
constexpr input::InputId KEY_2_ID = 50;

constexpr input::InputName KEY_3_NAME = "KEY_3";
constexpr input::InputId KEY_3_ID = 51;

constexpr input::InputName KEY_4_NAME = "KEY_4";
constexpr input::InputId KEY_4_ID = 52;

constexpr input::InputName KEY_5_NAME = "KEY_5";
constexpr input::InputId KEY_5_ID = 53;

constexpr input::InputName KEY_6_NAME = "KEY_6";
constexpr input::InputId KEY_6_ID = 54;

constexpr input::InputName KEY_7_NAME = "KEY_7";
constexpr input::InputId KEY_7_ID = 55;

constexpr input::InputName KEY_8_NAME = "KEY_8";
constexpr input::InputId KEY_8_ID = 56;

constexpr input::InputName KEY_9_NAME = "KEY_9";
constexpr input::InputId KEY_9_ID = 57;

constexpr input::InputName KEY_SEMICOLON_NAME = "KEY_SEMICOLON";
constexpr input::InputId KEY_SEMICOLON_ID = 59; /* ; */

constexpr input::InputName KEY_EQUAL_NAME = "KEY_EQUAL";
constexpr input::InputId KEY_EQUAL_ID = 61; /* = */

constexpr input::InputName KEY_A_NAME = "KEY_A";
constexpr input::InputId KEY_A_ID = 65;

constexpr input::InputName KEY_B_NAME = "KEY_B";
constexpr input::InputId KEY_B_ID = 66;

constexpr input::InputName KEY_C_NAME = "KEY_C";
constexpr input::InputId KEY_C_ID = 67;

constexpr input::InputName KEY_D_NAME = "KEY_D";
constexpr input::InputId KEY_D_ID = 68;

constexpr input::InputName KEY_E_NAME = "KEY_E";
constexpr input::InputId KEY_E_ID = 69;

constexpr input::InputName KEY_F_NAME = "KEY_F";
constexpr input::InputId KEY_F_ID = 70;

constexpr input::InputName KEY_G_NAME = "KEY_G";
constexpr input::InputId KEY_G_ID = 71;

constexpr input::InputName KEY_H_NAME = "KEY_H";
constexpr input::InputId KEY_H_ID = 72;

constexpr input::InputName KEY_I_NAME = "KEY_I";
constexpr input::InputId KEY_I_ID = 73;

constexpr input::InputName KEY_J_NAME = "KEY_J";
constexpr input::InputId KEY_J_ID = 74;

constexpr input::InputName KEY_K_NAME = "KEY_K";
constexpr input::InputId KEY_K_ID = 75;

constexpr input::InputName KEY_L_NAME = "KEY_L";
constexpr input::InputId KEY_L_ID = 76;

constexpr input::InputName KEY_M_NAME = "KEY_M";
constexpr input::InputId KEY_M_ID = 77;

constexpr input::InputName KEY_N_NAME = "KEY_N";
constexpr input::InputId KEY_N_ID = 78;

constexpr input::InputName KEY_O_NAME = "KEY_O";
constexpr input::InputId KEY_O_ID = 79;

constexpr input::InputName KEY_P_NAME = "KEY_P";
constexpr input::InputId KEY_P_ID = 80;

constexpr input::InputName KEY_Q_NAME = "KEY_Q";
constexpr input::InputId KEY_Q_ID = 81;

constexpr input::InputName KEY_R_NAME = "KEY_R";
constexpr input::InputId KEY_R_ID = 82;

constexpr input::InputName KEY_S_NAME = "KEY_S";
constexpr input::InputId KEY_S_ID = 83;

constexpr input::InputName KEY_T_NAME = "KEY_T";
constexpr input::InputId KEY_T_ID = 84;

constexpr input::InputName KEY_U_NAME = "KEY_U";
constexpr input::InputId KEY_U_ID = 85;

constexpr input::InputName KEY_V_NAME = "KEY_V";
constexpr input::InputId KEY_V_ID = 86;

constexpr input::InputName KEY_W_NAME = "KEY_W";
constexpr input::InputId KEY_W_ID = 87;

constexpr input::InputName KEY_X_NAME = "KEY_X";
constexpr input::InputId KEY_X_ID = 88;

constexpr input::InputName KEY_Y_NAME = "KEY_Y";
constexpr input::InputId KEY_Y_ID = 89;

constexpr input::InputName KEY_Z_NAME = "KEY_Z";
constexpr input::InputId KEY_Z_ID = 90;

constexpr input::InputName KEY_LEFT_BRACKET_NAME = "KEY_LEFT_BRACKET";
constexpr input::InputId KEY_LEFT_BRACKET_ID = 91; /* [ */

constexpr input::InputName KEY_BACKSLASH_NAME = "KEY_BACKSLASH";
constexpr input::InputId KEY_BACKSLASH_ID = 92; /* \ */

constexpr input::InputName KEY_RIGHT_BRACKET_NAME = "KEY_RIGHT_BRACKET";
constexpr input::InputId KEY_RIGHT_BRACKET_ID = 93; /* ] */

constexpr input::InputName KEY_GRAVE_ACCENT_NAME = "KEY_GRAVE_ACCENT";
constexpr input::InputId KEY_GRAVE_ACCENT_ID = 96; /* ` */

constexpr input::InputName KEY_WORLD_1_NAME = "KEY_WORLD_1";
constexpr input::InputId KEY_WORLD_1_ID = 161; /* non-US #1 */

constexpr input::InputName KEY_WORLD_2_NAME = "KEY_WORLD_2";
constexpr input::InputId KEY_WORLD_2_ID = 162; /* non-US #2 */

constexpr input::InputName KEY_ESCAPE_NAME = "KEY_ESCAPE";
constexpr input::InputId KEY_ESCAPE_ID = 256;

constexpr input::InputName KEY_ENTER_NAME = "KEY_ENTER";
constexpr input::InputId KEY_ENTER_ID = 257;

constexpr input::InputName KEY_TAB_NAME = "KEY_TAB";
constexpr input::InputId KEY_TAB_ID = 258;

constexpr input::InputName KEY_BACKSPACE_NAME = "KEY_BACKSPACE";
constexpr input::InputId KEY_BACKSPACE_ID = 259;

constexpr input::InputName KEY_INSERT_NAME = "KEY_INSERT";
constexpr input::InputId KEY_INSERT_ID = 260;

constexpr input::InputName KEY_DELETE_NAME = "KEY_DELETE";
constexpr input::InputId KEY_DELETE_ID = 261;

constexpr input::InputName KEY_RIGHT_NAME = "KEY_RIGHT";
constexpr input::InputId KEY_RIGHT_ID = 262;

constexpr input::InputName KEY_LEFT_NAME = "KEY_LEFT";
constexpr input::InputId KEY_LEFT_ID = 263;

constexpr input::InputName KEY_DOWN_NAME = "KEY_DOWN";
constexpr input::InputId KEY_DOWN_ID = 264;

constexpr input::InputName KEY_UP_NAME = "KEY_UP";
constexpr input::InputId KEY_UP_ID = 265;

constexpr input::InputName KEY_PAGE_UP_NAME = "KEY_PAGE_UP";
constexpr input::InputId KEY_PAGE_UP_ID = 266;

constexpr input::InputName KEY_PAGE_DOWN_NAME = "KEY_PAGE_DOWN";
constexpr input::InputId KEY_PAGE_DOWN_ID = 267;

constexpr input::InputName KEY_HOME_NAME = "KEY_HOME";
constexpr input::InputId KEY_HOME_ID = 268;

constexpr input::InputName KEY_END_NAME = "KEY_END";
constexpr input::InputId KEY_END_ID = 269;

constexpr input::InputName KEY_CAPS_LOCK_NAME = "KEY_CAPS_LOCK";
constexpr input::InputId KEY_CAPS_LOCK_ID = 280;

constexpr input::InputName KEY_SCROLL_LOCK_NAME = "KEY_SCROLL_LOCK";
constexpr input::InputId KEY_SCROLL_LOCK_ID = 281;

constexpr input::InputName KEY_NUM_LOCK_NAME = "KEY_NUM_LOCK";
constexpr input::InputId KEY_NUM_LOCK_ID = 282;

constexpr input::InputName KEY_PRINT_SCREEN_NAME = "KEY_PRINT_SCREEN";
constexpr input::InputId KEY_PRINT_SCREEN_ID = 283;

constexpr input::InputName KEY_PAUSE_NAME = "KEY_PAUSE";
constexpr input::InputId KEY_PAUSE_ID = 284;

constexpr input::InputName KEY_F1_NAME = "KEY_F1";
constexpr input::InputId KEY_F1_ID = 290;

constexpr input::InputName KEY_F2_NAME = "KEY_F2";
constexpr input::InputId KEY_F2_ID = 291;

constexpr input::InputName KEY_F3_NAME = "KEY_F3";
constexpr input::InputId KEY_F3_ID = 292;

constexpr input::InputName KEY_F4_NAME = "KEY_F4";
constexpr input::InputId KEY_F4_ID = 293;

constexpr input::InputName KEY_F5_NAME = "KEY_F5";
constexpr input::InputId KEY_F5_ID = 294;

constexpr input::InputName KEY_F6_NAME = "KEY_F6";
constexpr input::InputId KEY_F6_ID = 295;

constexpr input::InputName KEY_F7_NAME = "KEY_F7";
constexpr input::InputId KEY_F7_ID = 296;

constexpr input::InputName KEY_F8_NAME = "KEY_F8";
constexpr input::InputId KEY_F8_ID = 297;

constexpr input::InputName KEY_F9_NAME = "KEY_F9";
constexpr input::InputId KEY_F9_ID = 298;

constexpr input::InputName KEY_F10_NAME = "KEY_F10";
constexpr input::InputId KEY_F10_ID = 299;

constexpr input::InputName KEY_F11_NAME = "KEY_F11";
constexpr input::InputId KEY_F11_ID = 300;

constexpr input::InputName KEY_F12_NAME = "KEY_F12";
constexpr input::InputId KEY_F12_ID = 301;

constexpr input::InputName KEY_F13_NAME = "KEY_F13";
constexpr input::InputId KEY_F13_ID = 302;

constexpr input::InputName KEY_F14_NAME = "KEY_F14";
constexpr input::InputId KEY_F14_ID = 303;

constexpr input::InputName KEY_F15_NAME = "KEY_F15";
constexpr input::InputId KEY_F15_ID = 304;

constexpr input::InputName KEY_F16_NAME = "KEY_F16";
constexpr input::InputId KEY_F16_ID = 305;

constexpr input::InputName KEY_F17_NAME = "KEY_F17";
constexpr input::InputId KEY_F17_ID = 306;

constexpr input::InputName KEY_F18_NAME = "KEY_F18";
constexpr input::InputId KEY_F18_ID = 307;

constexpr input::InputName KEY_F19_NAME = "KEY_F19";
constexpr input::InputId KEY_F19_ID = 308;

constexpr input::InputName KEY_F20_NAME = "KEY_F20";
constexpr input::InputId KEY_F20_ID = 309;

constexpr input::InputName KEY_F21_NAME = "KEY_F21";
constexpr input::InputId KEY_F21_ID = 310;

constexpr input::InputName KEY_F22_NAME = "KEY_F22";
constexpr input::InputId KEY_F22_ID = 311;

constexpr input::InputName KEY_F23_NAME = "KEY_F23";
constexpr input::InputId KEY_F23_ID = 312;

constexpr input::InputName KEY_F24_NAME = "KEY_F24";
constexpr input::InputId KEY_F24_ID = 313;

constexpr input::InputName KEY_F25_NAME = "KEY_F25";
constexpr input::InputId KEY_F25_ID = 314;

constexpr input::InputName KEY_KP_0_NAME = "KEY_KP_0";
constexpr input::InputId KEY_KP_0_ID = 320;

constexpr input::InputName KEY_KP_1_NAME = "KEY_KP_1";
constexpr input::InputId KEY_KP_1_ID = 321;

constexpr input::InputName KEY_KP_2_NAME = "KEY_KP_2";
constexpr input::InputId KEY_KP_2_ID = 322;

constexpr input::InputName KEY_KP_3_NAME = "KEY_KP_3";
constexpr input::InputId KEY_KP_3_ID = 323;

constexpr input::InputName KEY_KP_4_NAME = "KEY_KP_4";
constexpr input::InputId KEY_KP_4_ID = 324;

constexpr input::InputName KEY_KP_5_NAME = "KEY_KP_5";
constexpr input::InputId KEY_KP_5_ID = 325;

constexpr input::InputName KEY_KP_6_NAME = "KEY_KP_6";
constexpr input::InputId KEY_KP_6_ID = 326;

constexpr input::InputName KEY_KP_7_NAME = "KEY_KP_7";
constexpr input::InputId KEY_KP_7_ID = 327;

constexpr input::InputName KEY_KP_8_NAME = "KEY_KP_8";
constexpr input::InputId KEY_KP_8_ID = 328;

constexpr input::InputName KEY_KP_9_NAME = "KEY_KP_9";
constexpr input::InputId KEY_KP_9_ID = 329;

constexpr input::InputName KEY_KP_DECIMAL_NAME = "KEY_KP_DECIMAL";
constexpr input::InputId KEY_KP_DECIMAL_ID = 330;

constexpr input::InputName KEY_KP_DIVIDE_NAME = "KEY_KP_DIVIDE";
constexpr input::InputId KEY_KP_DIVIDE_ID = 331;

constexpr input::InputName KEY_KP_MULTIPLY_NAME = "KEY_KP_MULTIPLY";
constexpr input::InputId KEY_KP_MULTIPLY_ID = 332;

constexpr input::InputName KEY_KP_SUBTRACT_NAME = "KEY_KP_SUBTRACT";
constexpr input::InputId KEY_KP_SUBTRACT_ID = 333;

constexpr input::InputName KEY_KP_ADD_NAME = "KEY_KP_ADD";
constexpr input::InputId KEY_KP_ADD_ID = 334;

constexpr input::InputName KEY_KP_ENTER_NAME = "KEY_KP_ENTER";
constexpr input::InputId KEY_KP_ENTER_ID = 335;

constexpr input::InputName KEY_KP_EQUAL_NAME = "KEY_KP_EQUAL";
constexpr input::InputId KEY_KP_EQUAL_ID = 336;

constexpr input::InputName KEY_LEFT_SHIFT_NAME = "KEY_LEFT_SHIFT";
constexpr input::InputId KEY_LEFT_SHIFT_ID = 340;

constexpr input::InputName KEY_LEFT_CONTROL_NAME = "KEY_LEFT_CONTROL";
constexpr input::InputId KEY_LEFT_CONTROL_ID = 341;

constexpr input::InputName KEY_LEFT_ALT_NAME = "KEY_LEFT_ALT";
constexpr input::InputId KEY_LEFT_ALT_ID = 342;

constexpr input::InputName KEY_LEFT_SUPER_NAME = "KEY_LEFT_SUPER";
constexpr input::InputId KEY_LEFT_SUPER_ID = 343;

constexpr input::InputName KEY_RIGHT_SHIFT_NAME = "KEY_RIGHT_SHIFT";
constexpr input::InputId KEY_RIGHT_SHIFT_ID = 344;

constexpr input::InputName KEY_RIGHT_CONTROL_NAME = "KEY_RIGHT_CONTROL";
constexpr input::InputId KEY_RIGHT_CONTROL_ID = 345;

constexpr input::InputName KEY_RIGHT_ALT_NAME = "KEY_RIGHT_ALT";
constexpr input::InputId KEY_RIGHT_ALT_ID = 346;

constexpr input::InputName KEY_RIGHT_SUPER_NAME = "KEY_RIGHT_SUPER";
constexpr input::InputId KEY_RIGHT_SUPER_ID = 347;

constexpr input::InputName KEY_MENU_NAME = "KEY_MENU";
constexpr input::InputId KEY_MENU_ID = 348;

constexpr input::InputName KEY_LAST_NAME = "KEY_LAST";
constexpr input::InputId KEY_LAST_ID = KEY_MENU_ID;


    /** Subgroup Scancodes
     * LEGACY
     * offset = 500
     * @brief dynamic assign inputs
     */

    /** Group Gamepad buttons
     * LEGACY
     * offset = 2000
     */
    // GROUP_GAMEPAD_BUTTONS_OFFSET = 2000,
    // GAMEPAD_BUTTON_A = GROUP_GAMEPAD_BUTTONS_OFFSET + 0,
    // GAMEPAD_BUTTON_B = GROUP_GAMEPAD_BUTTONS_OFFSET + 1,
    // GAMEPAD_BUTTON_X = GROUP_GAMEPAD_BUTTONS_OFFSET + 2,
    // GAMEPAD_BUTTON_Y = GROUP_GAMEPAD_BUTTONS_OFFSET + 3,
    // GAMEPAD_BUTTON_LEFT_BUMPER = GROUP_GAMEPAD_BUTTONS_OFFSET + 4,
    // GAMEPAD_BUTTON_RIGHT_BUMPER = GROUP_GAMEPAD_BUTTONS_OFFSET + 5,
    // GAMEPAD_BUTTON_BACK = GROUP_GAMEPAD_BUTTONS_OFFSET + 6,
    // GAMEPAD_BUTTON_START = GROUP_GAMEPAD_BUTTONS_OFFSET + 7,
    // GAMEPAD_BUTTON_GUIDE = GROUP_GAMEPAD_BUTTONS_OFFSET + 8,
    // GAMEPAD_BUTTON_LEFT_THUMB = GROUP_GAMEPAD_BUTTONS_OFFSET + 9,
    // GAMEPAD_BUTTON_RIGHT_THUMB = GROUP_GAMEPAD_BUTTONS_OFFSET + 10,
    // GAMEPAD_BUTTON_DPAD_UP = GROUP_GAMEPAD_BUTTONS_OFFSET + 11,
    // GAMEPAD_BUTTON_DPAD_RIGHT = GROUP_GAMEPAD_BUTTONS_OFFSET + 12,
    // GAMEPAD_BUTTON_DPAD_DOWN = GROUP_GAMEPAD_BUTTONS_OFFSET + 13,
    // GAMEPAD_BUTTON_DPAD_LEFT = GROUP_GAMEPAD_BUTTONS_OFFSET + 14,
    // GAMEPAD_BUTTON_LAST = GAMEPAD_BUTTON_DPAD_LEFT,
    // GAMEPAD_BUTTON_CROSS = GAMEPAD_BUTTON_A,
    // GAMEPAD_BUTTON_CIRCLE = GAMEPAD_BUTTON_B,
    // GAMEPAD_BUTTON_SQUARE = GAMEPAD_BUTTON_X,
    // GAMEPAD_BUTTON_TRIANGLE = GAMEPAD_BUTTON_Y,

const std::unordered_map<input::InputId, input::InputName> id_to_name { // unordered map still isn't constexpr in C++20
    {KEY_SPACE_ID, KEY_SPACE_NAME},
    {KEY_APOSTROPHE_ID, KEY_APOSTROPHE_NAME},
    {KEY_COMMA_ID, KEY_COMMA_NAME},
    {KEY_MINUS_ID, KEY_MINUS_NAME},
    {KEY_PERIOD_ID, KEY_PERIOD_NAME},
    {KEY_SLASH_ID, KEY_SLASH_NAME},
    {KEY_0_ID, KEY_0_NAME},
    {KEY_1_ID, KEY_1_NAME},
    {KEY_2_ID, KEY_2_NAME},
    {KEY_3_ID, KEY_3_NAME},
    {KEY_4_ID, KEY_4_NAME},
    {KEY_5_ID, KEY_5_NAME},
    {KEY_6_ID, KEY_6_NAME},
    {KEY_7_ID, KEY_7_NAME},
    {KEY_8_ID, KEY_8_NAME},
    {KEY_9_ID, KEY_9_NAME},
    {KEY_SEMICOLON_ID, KEY_SEMICOLON_NAME},
    {KEY_EQUAL_ID, KEY_EQUAL_NAME},
    {KEY_A_ID, KEY_A_NAME},
    {KEY_B_ID, KEY_B_NAME},
    {KEY_C_ID, KEY_C_NAME},
    {KEY_D_ID, KEY_D_NAME},
    {KEY_E_ID, KEY_E_NAME},
    {KEY_F_ID, KEY_F_NAME},
    {KEY_G_ID, KEY_G_NAME},
    {KEY_H_ID, KEY_H_NAME},
    {KEY_I_ID, KEY_I_NAME},
    {KEY_J_ID, KEY_J_NAME},
    {KEY_K_ID, KEY_K_NAME},
    {KEY_L_ID, KEY_L_NAME},
    {KEY_M_ID, KEY_M_NAME},
    {KEY_N_ID, KEY_N_NAME},
    {KEY_O_ID, KEY_O_NAME},
    {KEY_P_ID, KEY_P_NAME},
    {KEY_Q_ID, KEY_Q_NAME},
    {KEY_R_ID, KEY_R_NAME},
    {KEY_S_ID, KEY_S_NAME},
    {KEY_T_ID, KEY_T_NAME},
    {KEY_U_ID, KEY_U_NAME},
    {KEY_V_ID, KEY_V_NAME},
    {KEY_W_ID, KEY_W_NAME},
    {KEY_X_ID, KEY_X_NAME},
    {KEY_Y_ID, KEY_Y_NAME},
    {KEY_Z_ID, KEY_Z_NAME},
    {KEY_LEFT_BRACKET_ID, KEY_LEFT_BRACKET_NAME},
    {KEY_BACKSLASH_ID, KEY_BACKSLASH_NAME},
    {KEY_RIGHT_BRACKET_ID, KEY_RIGHT_BRACKET_NAME},
    {KEY_GRAVE_ACCENT_ID, KEY_GRAVE_ACCENT_NAME},
    {KEY_WORLD_1_ID, KEY_WORLD_1_NAME},
    {KEY_WORLD_2_ID, KEY_WORLD_2_NAME},
    {KEY_ESCAPE_ID, KEY_ESCAPE_NAME},
    {KEY_ENTER_ID, KEY_ENTER_NAME},
    {KEY_TAB_ID, KEY_TAB_NAME},
    {KEY_BACKSPACE_ID, KEY_BACKSPACE_NAME},
    {KEY_INSERT_ID, KEY_INSERT_NAME},
    {KEY_DELETE_ID, KEY_DELETE_NAME},
    {KEY_RIGHT_ID, KEY_RIGHT_NAME},
    {KEY_LEFT_ID, KEY_LEFT_NAME},
    {KEY_DOWN_ID, KEY_DOWN_NAME},
    {KEY_UP_ID, KEY_UP_NAME},
    {KEY_PAGE_UP_ID, KEY_PAGE_UP_NAME},
    {KEY_PAGE_DOWN_ID, KEY_PAGE_DOWN_NAME},
    {KEY_HOME_ID, KEY_HOME_NAME},
    {KEY_END_ID, KEY_END_NAME},
    {KEY_CAPS_LOCK_ID, KEY_CAPS_LOCK_NAME},
    {KEY_SCROLL_LOCK_ID, KEY_SCROLL_LOCK_NAME},
    {KEY_NUM_LOCK_ID, KEY_NUM_LOCK_NAME},
    {KEY_PRINT_SCREEN_ID, KEY_PRINT_SCREEN_NAME},
    {KEY_PAUSE_ID, KEY_PAUSE_NAME},
    {KEY_F1_ID, KEY_F1_NAME},
    {KEY_F2_ID, KEY_F2_NAME},
    {KEY_F3_ID, KEY_F3_NAME},
    {KEY_F4_ID, KEY_F4_NAME},
    {KEY_F5_ID, KEY_F5_NAME},
    {KEY_F6_ID, KEY_F6_NAME},
    {KEY_F7_ID, KEY_F7_NAME},
    {KEY_F8_ID, KEY_F8_NAME},
    {KEY_F9_ID, KEY_F9_NAME},
    {KEY_F10_ID, KEY_F10_NAME},
    {KEY_F11_ID, KEY_F11_NAME},
    {KEY_F12_ID, KEY_F12_NAME},
    {KEY_F13_ID, KEY_F13_NAME},
    {KEY_F14_ID, KEY_F14_NAME},
    {KEY_F15_ID, KEY_F15_NAME},
    {KEY_F16_ID, KEY_F16_NAME},
    {KEY_F17_ID, KEY_F17_NAME},
    {KEY_F18_ID, KEY_F18_NAME},
    {KEY_F19_ID, KEY_F19_NAME},
    {KEY_F20_ID, KEY_F20_NAME},
    {KEY_F21_ID, KEY_F21_NAME},
    {KEY_F22_ID, KEY_F22_NAME},
    {KEY_F23_ID, KEY_F23_NAME},
    {KEY_F24_ID, KEY_F24_NAME},
    {KEY_F25_ID, KEY_F25_NAME},
    {KEY_KP_0_ID, KEY_KP_0_NAME},
    {KEY_KP_1_ID, KEY_KP_1_NAME},
    {KEY_KP_2_ID, KEY_KP_2_NAME},
    {KEY_KP_3_ID, KEY_KP_3_NAME},
    {KEY_KP_4_ID, KEY_KP_4_NAME},
    {KEY_KP_5_ID, KEY_KP_5_NAME},
    {KEY_KP_6_ID, KEY_KP_6_NAME},
    {KEY_KP_7_ID, KEY_KP_7_NAME},
    {KEY_KP_8_ID, KEY_KP_8_NAME},
    {KEY_KP_9_ID, KEY_KP_9_NAME},
    {KEY_KP_DECIMAL_ID, KEY_KP_DECIMAL_NAME},
    {KEY_KP_DIVIDE_ID, KEY_KP_DIVIDE_NAME},
    {KEY_KP_MULTIPLY_ID, KEY_KP_MULTIPLY_NAME},
    {KEY_KP_SUBTRACT_ID, KEY_KP_SUBTRACT_NAME},
    {KEY_KP_ADD_ID, KEY_KP_ADD_NAME},
    {KEY_KP_ENTER_ID, KEY_KP_ENTER_NAME},
    {KEY_KP_EQUAL_ID, KEY_KP_EQUAL_NAME},
    {KEY_LEFT_SHIFT_ID, KEY_LEFT_SHIFT_NAME},
    {KEY_LEFT_CONTROL_ID, KEY_LEFT_CONTROL_NAME},
    {KEY_LEFT_ALT_ID, KEY_LEFT_ALT_NAME},
    {KEY_LEFT_SUPER_ID, KEY_LEFT_SUPER_NAME},
    {KEY_RIGHT_SHIFT_ID, KEY_RIGHT_SHIFT_NAME},
    {KEY_RIGHT_CONTROL_ID, KEY_RIGHT_CONTROL_NAME},
    {KEY_RIGHT_ALT_ID, KEY_RIGHT_ALT_NAME},
    {KEY_RIGHT_SUPER_ID, KEY_RIGHT_SUPER_NAME},
    {KEY_MENU_ID, KEY_MENU_NAME},
    {KEY_LAST_ID, KEY_LAST_NAME},
};

} // namespace keyboard

#endif // KEYBOARD_TYPES_H