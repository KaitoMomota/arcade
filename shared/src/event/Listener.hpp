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
    virtual ~Listener() = default;
    virtual void onKeyPressed(IGameModule *, KeyPressedEvent *) {};
    virtual void onKeyReleased(IGameModule *, KeyReleasedEvent *) {};
    virtual void onMouseButtonPressed(IGameModule *, MouseButtonPressedEvent *) {};
    virtual void onMouseButtonReleased(IGameModule *, MouseButtonReleasedEvent *) {};
    virtual void onMouseMove(IGameModule *, MouseMoveEvent *) {};
    virtual void onWindowClosed(IGameModule *, WindowClosedEvent *) {};
    virtual void onWindowMove(IGameModule *, WindowMoveEvent *) {};
    virtual void onWindowResize(IGameModule *, WindowResizeEvent *) {};
};

#endif /* !LISTENER_HPP_ */
