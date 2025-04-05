#ifndef EVENTS_HPP_
#define EVENTS_HPP_

#include "IGameModule.hpp"
#include "Objects.hpp"
#include "Inputs.hpp"
#include "Listener.hpp"

class IEvent {
public:
    virtual ~IEvent() = default;
    /**
     * @brief Used to dispatch en event (this) to the given listener
     * @param game (@ref IGameModule *) the game module used
     * @param listener (@ref Listener *) the listener in question
     * @note This function should be called for each listener of the game
     * @note The game will be passed to the method called in the listener
     */
    virtual void dispatch(IGameModule *game, Listener *listener) = 0;
};

class KeyPressedEvent : public IEvent {
public:
    KeyPressedEvent(ArcadeKey key) : _key(key) {};
    ArcadeKey getKey() const { return this->_key; }
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onKeyPressed(game, this);
    }
private:
    ArcadeKey _key;
};

class KeyReleasedEvent : public KeyPressedEvent {
public:
    KeyReleasedEvent(ArcadeKey key) : KeyPressedEvent(key) {};
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onKeyReleased(game, this);
    }
};

class MouseButtonPressedEvent : public IEvent {
public:
    MouseButtonPressedEvent(ArcadeMouseButton btn, double x, double y) : _btn(btn), _pos(x, y) {};
    ArcadeMouseButton getButton() const { return this->_btn; }
    const Position &getPosition() const { return this->_pos; }
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onMouseButtonPressed(game, this);
    }
private:
    ArcadeMouseButton _btn;
    Position _pos;
};

class MouseButtonReleasedEvent : public MouseButtonPressedEvent {
public:
    MouseButtonReleasedEvent(ArcadeMouseButton btn, double x, double y) : MouseButtonPressedEvent(btn, x, y) {};
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onMouseButtonReleased(game, this);
    }
};

class MouseMoveEvent : public IEvent {
public:
    MouseMoveEvent(const Position &pos) : _pos(pos) {};
    
    const Position &getPosition() const {
        return this->_pos;
    }
    
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onMouseMove(game, this);
    }
private:
    Position _pos;
};

class WindowClosedEvent : public IEvent {
public:
    WindowClosedEvent() {};
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onWindowClosed(game, this);
    }
};

class WindowMoveEvent : public IEvent {
public:
    WindowMoveEvent(const Position &pos) : _pos(pos) {};
    const Position &getPosition() const {
        return this->_pos;
    }
    
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onWindowMove(game, this);
    }
private:
    Position _pos;
};

class WindowResizeEvent : public IEvent {
public:
    WindowResizeEvent(const Size &size) : _size(size) {};
    const Size &getSize() const {
        return this->_size;
    }
    
    virtual void dispatch(IGameModule *game, Listener *listener) {
        listener->onWindowResize(game, this);
    }
private:
    Size _size;
};

#endif /* !EVENTS_HPP_ */
