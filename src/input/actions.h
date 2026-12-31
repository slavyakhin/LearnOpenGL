#ifndef ACTIONS_H
#define ACTIONS_H

#include<input/common.h>

#include<array>
#include<utility>

namespace actions {
    constexpr input::ActionId MOVE_FORWARD_ID = 1;
    constexpr input::ActionName MOVE_FORWARD_NAME = "move_forward";
    
    constexpr input::ActionId MOVE_BACKWARD_ID  = 2;
    constexpr input::ActionName MOVE_BACKWARD_NAME = "move_backward";
    
    constexpr input::ActionId STRAFE_LEFT_ID = 3;
    constexpr input::ActionName STRAFE_LEFT_NAME = "strafe_left";
    
    constexpr input::ActionId STRAFE_RIGHT_ID = 4;
    constexpr input::ActionName STRAFE_RIGHT_NAME = "strafe_right";

    constexpr input::ActionId LOOK_ID = 5;
    constexpr input::ActionName LOOK_NAME = "look";

    constexpr input::ActionId ZOOM_ID = 6;
    constexpr input::ActionName ZOOM_NAME = "zoom";

    constexpr input::ActionId TOGGLE_FULLSCREEN_ID = 7;
    constexpr input::ActionName TOGGLE_FULLSCREEN_NAME = "toggle_fullscreen";
    
    constexpr input::ActionId CLOSE_WINDOW_ID = 8;
    constexpr input::ActionName CLOSE_WINDOW_NAME = "close_window";
    
    constexpr std::array<std::pair<input::ActionId, input::ActionName>, 8> actions = {{
        {MOVE_FORWARD_ID, MOVE_FORWARD_NAME},
        {MOVE_BACKWARD_ID, MOVE_BACKWARD_NAME},
        {STRAFE_LEFT_ID, STRAFE_LEFT_NAME},
        {STRAFE_RIGHT_ID, STRAFE_RIGHT_NAME},
        {LOOK_ID, LOOK_NAME},
        {ZOOM_ID, ZOOM_NAME},
        {TOGGLE_FULLSCREEN_ID, TOGGLE_FULLSCREEN_NAME},
        {CLOSE_WINDOW_ID, CLOSE_WINDOW_NAME},
    }};

}


#endif // ACTIONS_H