#ifndef CLOSEDWINDOWCORELISTENER_HPP_
    #define CLOSEDWINDOWCORELISTENER_HPP_

    #include "Listener.hpp"

class WindowCloseCoreListener : public Listener {
    public:
        virtual void onWindowClosed(IGameModule *game, WindowClosedEvent *event);
        virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !CLOSEDWINDOWCORELISTENER_HPP_ */
