#include "EventManager.hpp"

void EventManager::emit(const IEvent &event) const
{
    auto handlers = this->_handlers.find(typeid(event));

    if (handlers == this->_handlers.end())
        return;
    for (const std::unique_ptr<IEventHandler> &handler : handlers->second)
        handler->handle(event);
}
