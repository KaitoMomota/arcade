#ifndef MAINGUICURSORLISTENER_HPP_
    #define MAINGUICURSORLISTENER_HPP_

    #include "Listener.hpp"
    #include "../ArcadeMainGUI.hpp"

class MainGUICursorListener : public Listener {
public:
    virtual void onKeyPressed(IGameModule *game, KeyPressedEvent *event);
private:
    void onGraphicalCursorChange(ArcadeMainGUI *gui, KeyPressedEvent *event);
    void onGameCursorChange(ArcadeMainGUI *gui, KeyPressedEvent *event);
};

#endif /* !MAINGUICURSORLISTENER_HPP_ */
