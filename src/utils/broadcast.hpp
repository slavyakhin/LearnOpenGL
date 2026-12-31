#ifndef BROADCAST_HPP
#define BROADCAST_HPP

#include<vector>
#include<functional>

template<typename Value>
class Broadcast
{
public:
    using Handler = std::function<void (const Value&)>;

    void subscribe(Handler handler) {
        m_subscribers.push_back(std::move(handler));
    }

    void publish(const Value& value) const {
        for (const auto& handler : m_subscribers) {
            handler(value);
        }
    }
private:
    std::vector<Handler> m_subscribers;
};

#endif // BROADCAST_HPP