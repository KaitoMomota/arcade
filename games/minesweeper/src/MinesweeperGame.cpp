#include "MinesweeperGame.hpp"
#include "IDisplayModule.hpp"
#include "Minesweeper.hpp"
#include <iostream>

MinesweeperGame::MinesweeperGame()
    : _manager(0, 0), _bombCount(0)
{}

MinesweeperGame::MinesweeperGame(std::size_t x, std::size_t y,
                                 std::size_t count)
    : _manager(x, y), _bombCount(count)
{}

void MinesweeperGame::manageLeftClick(std::size_t x, std::size_t y)
{
    if (_state != INGAME)
        return;
    if (this->isFirstMove()) {
        _firstMove = false;
        _manager.setRandomBombs(_bombCount, x, y);
    }
    _manager.manageLeftClick(x, y);
    if (_manager.isExploded()) {
        std::cerr << "EXPLODED" << std::endl;
        _state = LOSE;
        return;
    }
    this->checkWin();
}

void MinesweeperGame::manageRightClick(std::size_t x, std::size_t y)
{
    std::cerr << "RIGHT CLICK 2" << std::endl;
    if (_state != INGAME)
        return;
    _manager.manageRightClick(x, y);
}

void MinesweeperGame::checkWin()
{
    bool won = _manager.checkForWin();

    if (won) {
        std::cerr << "WON !" << std::endl;
        _state = VICTORY;
        return;
    }
}

void MinesweeperGame::draw(IDisplayModule &dsp)
{
    _manager.draw(dsp);
}
