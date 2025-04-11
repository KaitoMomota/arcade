#include "WindowCloseCoreListener.hpp"
#include "../ArcadeMainGUI.hpp"

void WindowCloseCoreListener::onWindowClosed(IGameModule *game, WindowClosedEvent *)
{
    ArcadeMainGUI *gui = (ArcadeMainGUI *) game;

    gui->destroy();
    exit(0);
}

void WindowCloseCoreListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    if (event->getKey() == ArcadeKey::BACKSPACE)
        this->onWindowClosed(game, nullptr);
}
