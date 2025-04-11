#include <iostream>
#include "../ArcadeMainGUI.hpp"
#include "MainGUIDirectionListener.hpp"

void MainGUIDirectionListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = dynamic_cast<ArcadeMainGUI *>(game);
    ArcadeKey eventKey = event->getKey();
    
    if (!gui->isVisible())
        return;
    if (eventKey == ArcadeKey::RIGHT)
        gui->direction = ArcadeMainGUI::CursorDirection::RIGHT;
    if (eventKey == ArcadeKey::LEFT)
        gui->direction = ArcadeMainGUI::CursorDirection::LEFT;
}
