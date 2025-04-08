#include <iostream>
#include "ArcadeButtonListener.hpp"

void ArcadeButtonListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    std::cout << "Reality !" << std::endl;
}
