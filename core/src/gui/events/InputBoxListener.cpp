
#include <iostream>
#include "../ArcadeMainGUI.hpp"
#include "../components/UsernameInput.hpp"
#include "InputBoxListener.hpp"

void InputBoxListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = (ArcadeMainGUI *) game;
    std::vector<UsernameInput> &inputs = gui->getTextInputs();

    if (!gui->isVisible() || inputs.empty())
        return;
    if (event->getKey() == ArcadeKey::COMMA) {
        for (UsernameInput &input : inputs)
            input.toggleCaps();
    } else if (event->getKey() == ArcadeKey::BACKSPACE) {
        for (UsernameInput &input : inputs)
            input.removeCharacter();
    } else {
        for (UsernameInput &input : inputs)
            input.addCharacter(event->getKey());
    }
}
