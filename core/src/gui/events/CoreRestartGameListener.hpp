#ifndef CORERESTARTLISTENER_HPP_
    #define CORERESTARTLISTENER_HPP_

    #include "Listener.hpp"

class CoreRestartGameListener : public Listener {
    public:
        virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !CORERESTARTLISTENER_HPP_ */
