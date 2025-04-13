#include "EventManager.hpp"

void EventManager::pollEvents(IDisplayModule *display)
{
    std::queue<IEvent *> e = display->pollEvents();

    while (!e.empty()) {
        this->_events.push(e.front());
        e.pop();
    }
}

void EventManager::clear()
{
    this->_listeners.clear();
}

void EventManager::registerGameListeners(IGameModule *game)
{
    for (Listener *l : game->getGameListeners())
        this->registerListener(l);
}

void EventManager::unregisterGameListeners(IGameModule *game)
{
    for (Listener *l : game->getGameListeners())
        this->unregisterListener(l);
}

void EventManager::registerListener(Listener *listener)
{
    this->_listeners.push_back(listener);
}

void EventManager::unregisterListener(Listener *listener)
{
    for (auto it = this->_listeners.begin(); it != this->_listeners.end(); it++) {
        if (*it == listener) {
            this->_listeners.erase(it);
            break;
        }
    }
}

void EventManager::transmitEvents(GUI *gui, IGameModule *game)
{
    IEvent *e = nullptr;

    while (!this->_events.empty()) {
        e = this->_events.front();
        if (game) {
            for (Listener *l : this->_listeners)
                this->transmitEvent(game, e, l);
        }
        for (Listener *l: this->_listenersGui)
            this->transmitEvent(gui, e, l);
        delete e;
        this->_events.pop();
    }
}

void EventManager::registerGuiListeners(GUI *gui)
{
    for (Listener *l : gui->getGameListeners())
        this->registerGuiListener(l);
}

void EventManager::registerGuiListener(Listener *l)
{
    this->_listenersGui.push_back(l);
}

void EventManager::unregisterGuiListeners(GUI *gui)
{
    for (Listener *l : gui->getGameListeners())
        this->unregisterGuiListener(l);
}

void EventManager::unregisterGuiListener(Listener *listener)
{
    for (auto it = this->_listenersGui.begin(); it != this->_listenersGui.end(); it++) {
        if (*it == listener) {
            this->_listenersGui.erase(it);
            break;
        }
    }
}

void EventManager::transmitEvent(IGameModule *game, IEvent *event, Listener *l)
{
    event->dispatch(game, l);
}
