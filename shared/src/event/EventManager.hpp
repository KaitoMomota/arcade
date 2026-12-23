#ifndef EVENTMANAGER_HPP_
#define EVENTMANAGER_HPP_

#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>
#include "EventHandler.hpp"

class EventManager {
public:
    /**
     * @brief Register a function called each time an event of type TEvent is
     * emitted
     */
    template <typename TEvent>
    void on(std::function<void(const TEvent &)> callback) {
        this->_handlers[typeid(TEvent)].push_back(
            std::make_unique<EventHandler<TEvent>>(std::move(callback)));
    }
    /**
     * @brief Call every function registered for the type of this event
     */
    void emit(const IEvent &event) const;
private:
    std::unordered_map<std::type_index, std::vector<std::unique_ptr<IEventHandler>>> _handlers;
};

#endif /* !EVENTMANAGER_HPP_ */
