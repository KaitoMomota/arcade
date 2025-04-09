#ifndef EVENTMANAGER_HPP_
#define EVENTMANAGER_HPP_

#include "IDisplayModule.hpp"
#include "GUI.hpp"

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
     * @brief Unregister all listeners from the game
     */
    void unregisterGameListeners(IGameModule *game);
    /**
     * @brief Register a single listener in the list
     */
    void registerListener(Listener *listener);
    /**
     * @brief Remove a listener from the listener list
     */
    void unregisterListener(Listener *listener);
    
    /**
     * @brief Transmit all events from a game and the main gui
     */
    void transmitEvents(GUI *gui, IGameModule *game);
    /**
     * @brief Register all listeners from the GUI and put them in the list
     */
    void registerGuiListeners(GUI *gui);
    /**
     * @brief Register a single listener in the list
     */
    void registerGuiListener(Listener *l);
    /**
     * @brief Unregister all listeners from the GUI
     */
    void unregisterGuiListeners(GUI *gui);
    /**
     * @brief Remove a listener from the GUI listener list
     */
    void unregisterGuiListener(Listener *listener);
private:
    /**
     * @brief Transmit a single event to a game via a listener
     */
    void transmitEvent(IGameModule *game, IEvent *event, Listener *l);
    std::queue<IEvent *> _events;
    std::vector<Listener *> _listeners;
    std::vector<Listener *> _listenersGui;
};

#endif /* !EVENTMANAGER_HPP_ */