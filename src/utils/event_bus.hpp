#ifndef EVENT_BUS_HPP
#define EVENT_BUS_HPP

#include<unordered_map>
#include<typeindex>
#include<vector>
#include<functional>
#include<any>

class EventBus
{
private:
    std::unordered_map<
        std::type_index,
        std::vector<std::function<void(const std::any&)>>
    > subscribers_;
public:
    EventBus() = default;

    EventBus(const EventBus&) = delete;
    EventBus& operator=(const EventBus&) = delete;
    EventBus(EventBus&&) = delete;
    EventBus& operator=(EventBus&&) = delete;

    ~EventBus() noexcept = default;

    template<typename EventType>
    using Handler = std::function<void(const EventType&)>;

    template<typename EventType>
    void subscribe(Handler<EventType> handler) {
        auto& handlers = subscribers_[typeid(EventType)];
        handlers.push_back(
            [h = std::move(handler)](const std::any& event) {
                h(std::any_cast<const EventType&>(event));
            }
        );
    };
    
    template<typename EventType>
    void publish(const EventType& event) {
        auto it = subscribers_.find(typeid(EventType));
        if (it == subscribers_.end()) {
            return;
        }
        
        std::any wrapped = event;
        for (auto& handler : it->second) {
            handler(wrapped);
        }
    };
};

#endif // EVENT_BUS_HPP