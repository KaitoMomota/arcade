#ifndef ARCADEBUTTONLISTENER_HPP_
    #define ARCADEBUTTONLISTENER_HPP_

    #include "Listener.hpp"

class ArcadeButtonListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !ARCADEBUTTONLISTENER_HPP_ */
