#ifndef EVENTMANAGER_HPP_
#define EVENTMANAGER_HPP_

#include "IDisplayModule.hpp"

class EventManager {
public:
    EventManager() = default;
    /**
     * @brief Poll all events from the display module
     * @param display -- the displayModule pointer
     * @note will call the @ref IDisplayModule::pollEvents
     */
    void pollEvents(IDisplayModule *display);
    /**
     * @brief clear event listeners list
     */
    void clear();
    /**
     * @brief Register all listeners from the game and put them in the list
     */
    void registerGameListeners(IGameModule *game);
    /**
     * @brief Register a single listener in the list
     */
    void registerListener(Listener *listener);
    /**
     * @brief Remove a listener from the listener list
     */
    void unregisterListener(Listener *listener);
    /**
     * @brief Transmit all events from a game
     */
    void transmitEvents(IGameModule *game);
private:
    /**
     * @brief Transmit a single event to a game via a listener
     */
    void transmitEvent(IGameModule *game, IEvent *event, Listener *l);
    std::queue<IEvent *> _events;
    std::vector<Listener *> _listeners;
};

#endif /* !EVENTMANAGER_HPP_ */
