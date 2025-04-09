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
    std::cerr << "Exploded ? " << _manager.isExploded() << std::endl;
    _manager.manageLeftClick(x, y);
    std::cerr << "Exploded ? " << _manager.isExploded() << std::endl;
    if (this->isFirstMove()) {
        _firstMove = false;
        _manager.setRandomBombs(_bombCount, x, y);
    }
    std::cerr << "Exploded ? " << _manager.isExploded() << std::endl;
    if (_manager.isExploded()) {
        _state = LOSE;
        return;
    }
    this->checkWin();
    std::cerr << "Won ? " << _manager.checkForWin() << std::endl;
}

void MinesweeperGame::manageRightClick(std::size_t x, std::size_t y)
{
    if (_state != INGAME)
        return;
    _manager.manageRightClick(x, y);
}

void MinesweeperGame::checkWin()
{
    bool won = _manager.checkForWin();

    if (won) {
        _state = VICTORY;
        return;
    }
}

void MinesweeperGame::draw(IDisplayModule &dsp)
{
    _manager.draw(dsp);
}
