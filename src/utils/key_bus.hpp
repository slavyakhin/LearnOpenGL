#ifndef KEY_BUS_HPP
#define KEY_BUS_HPP

#include<vector>
#include<unordered_map>
#include<functional>

template<typename Key, typename Value>
class KeyBus
{
public:
    using Handler = std::function<void (const Value&)>;

    void subscribe(Key key, Handler handler) {
        m_subscribers[key].push_back(std::move(handler));
    }

    void publish(Key key, const Value& value) const {
        auto it = m_subscribers.find(key);
        if (it == m_subscribers.end()) {
            return;
        }
        for (const auto& handler : it->second) {
            handler(value);
        }
    }
private:
    std::unordered_map<Key, std::vector<Handler>> m_subscribers;
};

#endif // KEY_BUS_HPP