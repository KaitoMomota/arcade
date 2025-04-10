#include "MinesweeperListener.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
#include "Minesweeper.hpp"
#include "Transform.hpp"

void MinesweeperListener::onMouseButtonPressed(IGameModule *game,
                                               MouseButtonPressedEvent *event)
{
    Position pos = event->getPosition();
    Minesweeper *m_game = dynamic_cast<Minesweeper *>(game);

    if (!m_game)
        return;
    switch (event->getButton()) {
    case ArcadeMouseButton::MOUSE1:
        m_game->manageLeftClick(pos.getX(), pos.getY());
        return;
    case ArcadeMouseButton::MOUSE2:
        m_game->manageRightClick(pos.getX(), pos.getY());
        return;
    }
}

void MinesweeperRestartListener::onKeyPressed(IGameModule *game,
                                              KeyPressedEvent *event)
{
    Minesweeper *m_game = dynamic_cast<Minesweeper *>(game);

    if (event->getKey() == ArcadeKey::R)
        m_game->init();
}
