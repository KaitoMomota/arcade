#include "../ArcadeMainGUI.hpp"
#include "CoreHotswitchListener.hpp"

void CoreHotswitchListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = (ArcadeMainGUI *) game;

    if (gui->isVisible())
        return;
    if (event->getKey() == ArcadeKey::F1)
        gui->jumpNextGraphicalModule();
    if (event->getKey() == ArcadeKey::F2)
        gui->jumpNextGameModule();
}
