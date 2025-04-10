#include "MinesweeperGame.hpp"
#include "Color.hpp"
#include "IDisplayModule.hpp"
#include "Minesweeper.hpp"
#include <iostream>
#include <sstream>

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
    this->updateScore();
}

void MinesweeperGame::manageRightClick(std::size_t x, std::size_t y)
{
    if (_state != INGAME)
        return;
    _manager.manageRightClick(x, y);
    _flagCount = _manager.getFlagCount();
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
    std::size_t y_off = _manager.getYOffset();
    if (_state == INGAME)
        _endTimestamp = time(nullptr);
    std::size_t _remainingTime = _maxTimestamp < _endTimestamp ? 0
        : _maxTimestamp - _endTimestamp;

    if (_remainingTime == 0)
        _state = LOSE;
    _manager.draw(dsp);
    if (_state == INGAME)
        this->printRemainingBombs(y_off, dsp);
    else
        this->printResult(y_off, dsp);
    this->printScore(y_off + 1, dsp);
    this->printRestart(y_off + 2, dsp);
    this->printRemainingTime(y_off + 3, dsp, _remainingTime);
}

void MinesweeperGame::printRemainingTime(std::size_t y_off,
                                         IDisplayModule &dsp,
                                         std::size_t remainingTime)
{
    std::stringstream str = {};
    Text text = {};

    str << "Remaining time : " << remainingTime << "s";
    text.setFontPath("assets/minecraft.ttf");
    text.setText(str.str());
    text.setColor(Color::ColorID::WHITE);
    text.getTransform().getPosition().setPosition(0, y_off);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}

void MinesweeperGame::printRemainingBombs(std::size_t y_off,
                                            IDisplayModule &dsp)
{
    std::stringstream str = {};
    Text text = {};

    str << "Remaining Bombs : " << _bombCount - _flagCount;
    text.setFontPath("assets/minecraft.ttf");
    text.setText(str.str());
    text.setColor(Color::ColorID::WHITE);
    text.getTransform().getPosition().setPosition(0, y_off);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}

void MinesweeperGame::printRestart(std::size_t y_off,
                                   IDisplayModule &dsp)
{
    Text text = {};

    text.setFontPath("assets/minecraft.ttf");
    text.setText("Press 'R' to restart :)");
    text.setColor(Color::ColorID::WHITE);
    text.getTransform().getPosition().setPosition(0, y_off);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}

void MinesweeperGame::updateScore()
{
    std::size_t _revealedCells = _manager.computeRevealedCellCount();
    std::size_t _remainingTime = _maxTimestamp < _endTimestamp ? 0
        : _maxTimestamp - _endTimestamp;

    _score = _revealedCells * 5;
    if (_state == VICTORY)
        _score += _remainingTime * 10;
}

void MinesweeperGame::printScore(std::size_t y_off,
                                 IDisplayModule &dsp)
{
    std::stringstream str = {};
    Text text = {};

    str << "Score : " << _score;
    text.setFontPath("assets/minecraft.ttf");
    text.setText(str.str());
    text.setColor(Color::ColorID::WHITE);
    text.getTransform().getPosition().setPosition(0, y_off);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}

void MinesweeperGame::printResult(std::size_t y_off, IDisplayModule &dsp)
{
    std::string str = _state == VICTORY ? "VICTORY !" : "LOSER :D";
    Color::ColorID color = _state == VICTORY ? Color::GREEN
        : _losingColorArr[_losingColorIndex];
    Text text = {};

    if (time(nullptr) - _losingColorTimestamp > 0) {
        _losingColorTimestamp = time(nullptr);
        _losingColorIndex = (_losingColorIndex + 1) % _losingColorArr.size();
    }
    text.setFontPath("assets/minecraft.ttf");
    text.setText(str);
    text.setColor(color);
    text.getTransform().getPosition().setPosition(0, y_off);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}
