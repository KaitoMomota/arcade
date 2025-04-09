#ifndef ARCADEBUTTONLISTENER_HPP_
    #define ARCADEBUTTONLISTENER_HPP_

    #include "Listener.hpp"

class ArcadeButtonListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
private:
    void onGraphicalCursorChange(ArcadeMainGUI *gui, KeyPressedEvent *event);
    void onGameCursorChange(ArcadeMainGUI *gui, KeyPressedEvent *event);
};

#endif /* !ARCADEBUTTONLISTENER_HPP_ */
