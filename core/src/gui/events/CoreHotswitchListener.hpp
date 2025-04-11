#ifndef COREHOTSWITCHLISTENER_HPP_
    #define COREHOTSWITCHLISTENER_HPP_

    #include "Listener.hpp"

class CoreHotswitchListener : public Listener {
    public:
        virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
};

#endif /* !COREHOTSWITCHLISTENER_HPP_ */
