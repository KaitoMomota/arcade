#ifndef MAINGUIVISIBILITYLISTENER_HPP_
    #define MAINGUIVISIBILITYLISTENER_HPP_

    #include "Listener.hpp"

class MainGUIVisibilityListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};;

#endif /* !MAINGUIVISIBILITYLISTENER_HPP_ */
