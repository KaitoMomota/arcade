#ifndef MAINGUIINJECTLISTENER_HPP_
    #define MAINGUIINJECTLISTENER_HPP_

    #include "Listener.hpp"

class MainGUIInjectListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !MAINGUIINJECTLISTENER_HPP_ */
