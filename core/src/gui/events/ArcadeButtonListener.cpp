#include <iostream>
#include "../ArcadeMainGUI.hpp"
#include "ArcadeButtonListener.hpp"

void ArcadeButtonListener::onKeyPressed(IGameModule *game, KeyPressedEvent *event)
{
    ArcadeMainGUI *gui = dynamic_cast<ArcadeMainGUI *>(game);
    ArcadeKey eventKey = event->getKey();

    if (eventKey == ArcadeKey::RIGHT)
        gui->direction = ArcadeMainGUI::CursorDirection::RIGHT;
    if (eventKey == ArcadeKey::LEFT)
        gui->direction = ArcadeMainGUI::CursorDirection::LEFT;
    if (gui->direction == ArcadeMainGUI::CursorDirection::LEFT && (eventKey == ArcadeKey::UP || eventKey == ArcadeKey::DOWN))
        this->onGraphicalCursorChange(gui, event);
    if (gui->direction == ArcadeMainGUI::CursorDirection::RIGHT && (eventKey == ArcadeKey::UP || eventKey == ArcadeKey::DOWN))
        this->onGameCursorChange(gui, event);
    if (eventKey == ArcadeKey::A)
        gui->inject();
}

void ArcadeButtonListener::onGraphicalCursorChange(ArcadeMainGUI *gui,
    KeyPressedEvent *event)
{
    std::vector<ModuleSelectionButton> &btns = gui->getGraphicalButtons();

    if (event->getKey() == ArcadeKey::UP) {
        if (gui->graphicalCursor == 0)
            return;
        btns[gui->graphicalCursor].setColor(Color::ColorID::PURPLE);
        btns[gui->graphicalCursor - 1].setColor(Color::ColorID::RED);
        gui->graphicalCursor--;
    }
    if (event->getKey() == ArcadeKey::DOWN) {
        if (gui->graphicalCursor + 1 >= btns.size())
            return;
        btns[gui->graphicalCursor].setColor(Color::ColorID::PURPLE);
        btns[gui->graphicalCursor + 1].setColor(Color::ColorID::RED);
        gui->graphicalCursor++;
    }
}

void ArcadeButtonListener::onGameCursorChange(ArcadeMainGUI *gui,
    KeyPressedEvent *event)
{
    std::vector<ModuleSelectionButton> &btns = gui->getGameButtons();

    if (event->getKey() == ArcadeKey::UP) {
        if (gui->gameCursor == 0)
            return;
        btns[gui->gameCursor].setColor(Color::ColorID::PURPLE);
        btns[gui->gameCursor - 1].setColor(Color::ColorID::RED);
        gui->gameCursor--;
    }
    if (event->getKey() == ArcadeKey::DOWN) {
        if (gui->gameCursor + 1 >= btns.size())
            return;
        btns[gui->gameCursor].setColor(Color::ColorID::PURPLE);
        btns[gui->gameCursor + 1].setColor(Color::ColorID::RED);
        gui->gameCursor++;
    }
}
