#ifndef MINESWEEPER_LISTENER_HPP_
#define MINESWEEPER_LISTENER_HPP_

#include "Listener.hpp"

class MinesweeperListener : public Listener {
public:
    void onMouseButtonPressed(IGameModule *, MouseButtonPressedEvent *) override;
};

class MinesweeperRestartListener : public Listener {
public:
    void onKeyPressed(IGameModule *, KeyPressedEvent *) override;
};

#endif /* MINESWEEPER_LISTENER_HPP_ */
