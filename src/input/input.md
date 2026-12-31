# Input

## Types:
| Type | Underlying type | Initialized by | Description | Note |
| --- | --- | --- | --- | --- |
| **InputName** | `string` | Device (hard-coded) | Used in bind command. Initializer must guarantee uniqueness | May be dynamic (e.g. scancodes) |
| **InternalInputId** | `int32_t` | Dev (hard-coded enum) | Unique bindings key | |
| **InputId** | `uint32_t` | Device, with offset given (on RegisterDevice) | Unique bindings key | |
| **ActionName** | `string` | Action namespace (hard-coded) | Used in bind command. Initializer must guarantee uiniqueness | |
| **ActionId** | `uint32_t` | System (on register) | key for ActionMap | |

## Data Structures:
| Structure | Underlying type | Description | Note |
| --- | --- | --- | --- |
| **Device** | `IDevice` | custom state per device. e.g.<br>• keyboard: bitsets<br>• mouse: float lastX, lastY, delta | Updated on platform callbacks. Converts to actions on `system.update()` |
| **Devices** | `std::vector<IDevice>` | input devices (e.g., keyboard, mouse, gamepad) | |
| **Action** | struct {x, y, z, pressed} | Semantic state. Updated via `system.update()`. Sent to the Action queue (if discrete). Used by controllers | Updates once in a frame |
| **PollingActions** | `std::unordered_map<ActionId, Action>` | Actions state | Updates on `system.update()` |
| **Bindings** | `std::unordered_map<InputId, ActionId>` | User bindings | |
| **EventActionIds** | `std::unordered_set<ActionId>` | Actions that should be pushed in actionQueue at callback | |
| **ActionsQueue** | `std::unordered_map<ActionId, std::function<void (const Action&)>> subscribers` | | |

## Requirements:

### 1. Device interface
`class IDevice` \
Dev must be able to specify list of devices or construct a custom input.

#### 1.1. `RegisterDevice(IDevice)`


### 2. `RegisterAction(ActionName, bool event=false)`
Add {id, Action{}} to ActionMap. If (event) adds the action's Id to eventActions


### 3. Bindings
`inputId -> vector<ActionId>`

Options:

#### 3.0 Member function call
`bind(inputName, actionName)` \
`bind(inputName, actionId)` \
`bind(inputId, actionId)` \

`unbind(inputName, actionName)` \
`unbind(inputName, actionId)` \
`unbind(inputName)` \
`unbind(inputId, actionId)` \
`unbind(inputId)` \

#### 3.1 Console command
`bind "input_name" action_name` — replace bound.

`bind "input_name" +action_name` — append to bound.

#### 3.2 Config file `bindings.cfg`
Config file contains [console commands](#11-console-command)

#### 3.3 In-game menu
User inits 'bind to action A context', next handled input must be bound to the action A.


### 4. Maintain actions table
Provide API for controllers `GetAction(actionId)`

### 5. Publicate discrete actions
Dev may specify which actions should be published in ActionQueue
