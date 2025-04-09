#include "MainGUIInjectListener.hpp"
#include "../ArcadeMainGUI.hpp"

void MainGUIInjectListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = dynamic_cast<ArcadeMainGUI *>(game);

    if (event->getKey() == INJECT_KEY)
        gui->inject();
}
