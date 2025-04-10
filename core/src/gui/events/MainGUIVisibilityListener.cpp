#include "MainGUIVisibilityListener.hpp"
#include "../../ArcadeCore.hpp"
#include "../ArcadeMainGUI.hpp"

void MainGUIVisibilityListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = dynamic_cast<ArcadeMainGUI *>(game);

    if (event->getKey() == GUI_MENU_KEY) {
        gui->setVisible(true);
        gui->update();
    }
}
