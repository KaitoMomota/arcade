#ifndef MINESWEEPER_GAME_HPP_
#define MINESWEEPER_GAME_HPP_

#include <cstddef>

#include "CellManager.hpp"
#include "IDisplayModule.hpp"
#include "Listener.hpp"
#include "MinesweeperListener.hpp"

class MinesweeperGame {
public:
    enum Status {
        INGAME = 0,
        LOSE,
        VICTORY
    };

    MinesweeperGame();
    MinesweeperGame(std::size_t x, std::size_t y, std::size_t count);
    ~MinesweeperGame() = default;

    bool isFirstMove() { return _firstMove; }

    int getScore() const;
    void checkWin();
    void manageLeftClick(std::size_t x, std::size_t y);
    void manageRightClick(std::size_t x, std::size_t y);
    Listener *getListener() { return &_listener; }

    void draw(IDisplayModule &dsp);
private:
    CellManager _manager;
    std::size_t _bombCount;
    std::size_t _flagCount = 0;
    bool _firstMove = true;
    Status _state = INGAME;
    MinesweeperListener _listener;
    std::size_t _score = 0;
};

#endif /* MINESWEEPER_GAME_HPP_ */
