#include "WindowCloseCoreListener.hpp"
#include "../ArcadeMainGUI.hpp"

void WindowCloseCoreListener::onWindowClosed(IGameModule *, WindowClosedEvent *)
{
    exit(0);
}
