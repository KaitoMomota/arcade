#include "Minesweeper.hpp"
#include "IDisplayModule.hpp"
#include "MinesweeperGame.hpp"
#include <iostream>

Minesweeper::Minesweeper()
{
    init();
}

void Minesweeper::init()
{
    game = MinesweeperGame(20, 20, 10);
    _listeners.clear();
    _listeners.push_back(game.getListener());
    _listeners.push_back(&this->restartListener);
}

void Minesweeper::run(IDisplayModule &dsp)
{
    game.draw(dsp);
}

int Minesweeper::getScore() const
{
    return game.getScore();
}

void Minesweeper::setBestScore(int score) { (void)score; }

void Minesweeper::manageLeftClick(std::size_t x, std::size_t y)
{
    game.manageLeftClick(x, y);
}

void Minesweeper::manageRightClick(std::size_t x, std::size_t y)
{
    game.manageRightClick(x, y);
}

extern "C" IGameModule *getGame()
{
    return new Minesweeper();
}
