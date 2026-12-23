#ifndef EVENTHANDLER_HPP_
#define EVENTHANDLER_HPP_

#include <functional>
#include <utility>
#include "Events.hpp"

/**
 * @class IEventHandler
 * @brief Common base of every @ref EventHandler, so they can be stored together
 */
class IEventHandler {
public:
    virtual ~IEventHandler() = default;
    virtual void handle(const IEvent &event) = 0;
};

/**
 * @class EventHandler
 * @brief Calls a function with the real type of the event
 */
template <typename TEvent>
class EventHandler : public IEventHandler {
public:
    EventHandler(std::function<void(const TEvent &)> callback) : _callback(std::move(callback)) {}

    void handle(const IEvent &event) override {
        this->_callback(static_cast<const TEvent &>(event));
    }
private:
    std::function<void(const TEvent &)> _callback;
};

#endif /* !EVENTHANDLER_HPP_ */
