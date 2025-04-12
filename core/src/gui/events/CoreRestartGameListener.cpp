#include "../ArcadeMainGUI.hpp"
#include "CoreRestartGameListener.hpp"

void CoreRestartGameListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = (ArcadeMainGUI *) game;

    if (event->getKey() == ArcadeKey::R && !gui->isVisible())
        gui->restartGame();
}
