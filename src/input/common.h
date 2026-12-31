#ifndef COMMON_H
#define COMMON_H

#include<cstdint>
#include<string>
#include<utils/key_bus.hpp>

namespace input {


using ActionId = uint32_t;
using ActionName = std::string_view;

struct Action {
    float x, y, z;
};

using ActionBus = KeyBus<ActionId, Action>;
using DeviceId = size_t;

using InputId = uint32_t;
using InputName = std::string_view;

struct InputEvent {
    DeviceId device_id;
    InputId internal_input_id;
    Action action;
};

// Platform events
struct WindowFocusEvent {
    bool focused;
};


} // namespace input

#endif // COMMON_H