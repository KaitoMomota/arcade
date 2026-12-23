#ifndef EVENTS_HPP_
#define EVENTS_HPP_

#include "Objects.hpp"
#include "Inputs.hpp"

class IEvent {
public:
    virtual ~IEvent() = default;
};

class KeyPressedEvent : public IEvent {
public:
    KeyPressedEvent(ArcadeKey key) : _key(key) {};
    ArcadeKey getKey() const { return this->_key; }
private:
    ArcadeKey _key;
};

class KeyReleasedEvent : public KeyPressedEvent {
public:
    KeyReleasedEvent(ArcadeKey key) : KeyPressedEvent(key) {};
};

class MouseButtonPressedEvent : public IEvent {
public:
    MouseButtonPressedEvent(ArcadeMouseButton btn, double x, double y) : _btn(btn), _pos(x, y) {};
    ArcadeMouseButton getButton() const { return this->_btn; }
    const Position &getPosition() const { return this->_pos; }
private:
    ArcadeMouseButton _btn;
    Position _pos;
};

class MouseButtonReleasedEvent : public MouseButtonPressedEvent {
public:
    MouseButtonReleasedEvent(ArcadeMouseButton btn, double x, double y) : MouseButtonPressedEvent(btn, x, y) {};
};

class MouseMoveEvent : public IEvent {
public:
    MouseMoveEvent(const Position &pos) : _pos(pos) {};
    
    const Position &getPosition() const {
        return this->_pos;
    }
private:
    Position _pos;
};

class WindowClosedEvent : public IEvent {
public:
    WindowClosedEvent() {};
};

class WindowMoveEvent : public IEvent {
public:
    WindowMoveEvent(const Position &pos) : _pos(pos) {};
    const Position &getPosition() const {
        return this->_pos;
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
private:
    Size _size;
};

#endif /* !EVENTS_HPP_ */
