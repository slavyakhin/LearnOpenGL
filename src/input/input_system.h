#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include<input/common.h>
#include<utils/event_bus.hpp>
#include<utils/broadcast.hpp>
#include<utils/key_bus.hpp>

#include<map>
#include<vector>
#include<memory>
#include<unordered_map>
#include<unordered_set>
#include<string>

namespace input {


class IDevice
{
public:
    virtual ~IDevice() = default;

    virtual const std::unordered_map<InputId, InputName> &getInputIdToName() const = 0;

    virtual void dispatch() = 0; // For those devices who accumulates actions before sending

protected:
    DeviceId m_device_id;
    Broadcast<InputEvent>* m_internal_broadcast;
    
    void registerToSystem(DeviceId device_id, Broadcast<InputEvent>* internal_broadcast) {
        m_device_id = device_id;
        m_internal_broadcast = internal_broadcast;
    }

private:
    friend class InputSystem;
};

class InputSystem
{
public:
    InputSystem(ActionBus& action_bus) : m_action_bus(action_bus) {
        // Internal broadcast. InputEvents
        m_internal_broadcast.subscribe([this](InputEvent event){
            this->handleInput(event);
        });
    }

    void registerDevice(std::unique_ptr<IDevice> device) {
        const auto& input_pairs = device->getInputIdToName();
        size_t device_id = m_devices.size();
        device->registerToSystem(device_id, &m_internal_broadcast);
        
        m_devices.push_back(std::move(device));

        m_input_device_id_to_system.push_back({});
        
        for (const auto& [input_device_id, name] : input_pairs) {
            m_input_device_id_to_system[device_id][input_device_id] = m_input_id_head;
            m_input_name_to_id[name] = m_input_id_head;
            ++m_input_id_head;
        }
        // assert(m_devices.size() == m_input_device_id_to_system.size());
    }

    void registerAction(ActionId id, ActionName name) {
        m_action_name_to_id[name] = id;
        m_actions[id] = Action{};
    }

    void bind(InputId input_id, ActionId action_id) {
        m_bindings[input_id] = action_id;
    }

    void bind(InputName input_name, ActionName action_name) {
        auto it_input = m_input_name_to_id.find(input_name);
        if (it_input == m_input_name_to_id.end()) { return; }

        auto it_action = m_action_name_to_id.find(action_name);
        if (it_action == m_action_name_to_id.end()) { return; }

        bind(it_input->second, it_action->second);
    }

    void handleInput(const InputEvent& event) {
        if (event.device_id >= m_devices.size()) { return; }

        auto input_map_it = m_input_device_id_to_system[event.device_id].find(event.internal_input_id);
        if (input_map_it == m_input_device_id_to_system[event.device_id].end()) { return; }
        InputId input_id = m_input_device_id_to_system[event.device_id][event.internal_input_id];

        auto binding_it = m_bindings.find(input_id);
        if (binding_it == m_bindings.end()) { return; }
        ActionId action_id = binding_it->second;

        // Store state
        m_actions[action_id] = event.action;
        // Publish event
        m_action_bus.publish(action_id, event.action);
    }

    const Action& getAction(ActionId id) const {
        return m_actions.at(id);
    }

    void update() {
        for (auto& device : m_devices) {
            device->dispatch();
        }
    }

private:
    std::vector<std::unique_ptr<IDevice>> m_devices;
    /**
     * Scenarios:
     * 1. Command `Bind InputName ActionName`
     * InputName to InputId-system; ActionName to ActionId;
     * 2. Bind from in-game menu (device holds InputName "last activated")
     * Next InputEvent binds:
     * InputId-device to InputId-system
     * 3. Handle InputEvent
     * {device-id, InputId-device} to InputId-system
     */
    InputId m_input_id_head = 1; // 0 is reserved for Unknown input
    std::vector<std::unordered_map<InputId, InputId>> m_input_device_id_to_system; // [DeviceId][input-device] = input-system
    std::unordered_map<InputName, InputId> m_input_name_to_id;
    std::unordered_map<ActionName, ActionId> m_action_name_to_id;
    /** @} */
    
    std::unordered_map<ActionId, Action> m_actions;
    std::unordered_map<InputId, ActionId> m_bindings;

    /** @brief Internal InputEvent broadcast. Each device puts input here */
    Broadcast<InputEvent> m_internal_broadcast;

    /** @brief Action bus Event-driven actions */
    ActionBus& m_action_bus;

};


} // namespace closed

#endif // INPUT_SYSTEM_H