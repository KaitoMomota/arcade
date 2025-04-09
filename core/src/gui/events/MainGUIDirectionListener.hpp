#ifndef MAINGUIDIRECTIONLISTENER_HPP_
    #define MAINGUIDIRECTIONLISTENER_HPP_

    #include "Listener.hpp"

class MainGUIDirectionListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !MAINGUIDIRECTIONLISTENER_HPP_ */
