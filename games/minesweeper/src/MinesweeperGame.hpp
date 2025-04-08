#ifndef MINESWEEPER_GAME_HPP_
#define MINESWEEPER_GAME_HPP_

#include <cstddef>

#include "CellManager.hpp"
#include "Listener.hpp"

class MinesweeperGame {
public:
    enum Status {
        INGAME = 0,
        LOSE,
        VICTORY
    };

    MinesweeperGame();
    ~MinesweeperGame();

    bool isFirstMove() { return _firstMove; }
    void updateStatus();
    void manageLeftClick(std::size_t x, std::size_t y);
    void manageRightClick(std::size_t x, std::size_t y);
    Listener *getListener();
private:
    bool _firstMove = true;
    CellManager _manager;
    Listener _listener;
};

#endif /* MINESWEEPER_GAME_HPP_ */
