#ifndef LISTENER_HPP_
#define LISTENER_HPP_

#include "IGameModule.hpp"

class KeyPressedEvent;
class KeyReleasedEvent;
class MouseButtonPressedEvent;
class MouseButtonReleasedEvent;
class MouseMoveEvent;
class WindowClosedEvent;
class WindowMoveEvent;
class WindowResizeEvent;

/**
 * @class Listener
 * @brief A listener class with function called
 * @note Just override each function you want the listener to react to
 */
class Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event) {};
    virtual void onKeyReleased(IGameModule *game, KeyReleasedEvent *event) {};
    virtual void onMouseButtonPressed(IGameModule *game, MouseButtonPressedEvent *event) {};
    virtual void onMouseButtonReleased(IGameModule *game, MouseButtonReleasedEvent *event) {};
    virtual void onMouseMove(IGameModule *game, MouseMoveEvent *event) {};
    virtual void onWindowClosed(IGameModule *game, WindowClosedEvent *event) {};
    virtual void onWindowMove(IGameModule *game, WindowMoveEvent *event) {};
    virtual void onWindowResize(IGameModule *game, WindowResizeEvent *event) {};
};

#endif /* !LISTENER_HPP_ */
