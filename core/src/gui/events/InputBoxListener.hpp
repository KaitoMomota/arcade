#ifndef INPUTBOXLISTENER_HPP_
    #define INPUTBOXLISTENER_HPP_

    #include "Listener.hpp"

class InputBoxListener : public Listener {
    public:
        virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !INPUTBOXLISTENER_HPP_ */
