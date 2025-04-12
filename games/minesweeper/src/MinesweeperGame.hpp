#ifndef MINESWEEPER_GAME_HPP_
#define MINESWEEPER_GAME_HPP_

#include <cstddef>
#include <ctime>

#include "CellManager.hpp"
#include "Color.hpp"
#include "IDisplayModule.hpp"
#include "Listener.hpp"
#include "MinesweeperListener.hpp"

static const std::time_t DEFAULT_REMAINING_TIME = 1200;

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
protected:
    void printRemainingBombs(std::size_t y_off, IDisplayModule &dsp);
    void printScore(std::size_t y_off, IDisplayModule &dsp);
    void printResult(std::size_t y_off, IDisplayModule &dsp);
    void printRestart(std::size_t y_off, IDisplayModule &dsp);
    void printRemainingTime(std::size_t y_off, IDisplayModule &dsp,
                            std::size_t remainingTime);
    void updateScore();
private:
    CellManager _manager;
    std::size_t _bombCount;
    std::size_t _flagCount = 0;
    bool _firstMove = true;
    Status _state = INGAME;
    MinesweeperListener _listener;
    std::size_t _score = 0;
    std::vector<Color::ColorID> _losingColorArr = {
        Color::YELLOW, Color::RED, Color::PURPLE
    };
    std::size_t _losingColorIndex = 0;
    std::time_t _losingColorTimestamp = time(nullptr);
    std::time_t _maxTimestamp = time(nullptr) + DEFAULT_REMAINING_TIME;
    std::time_t _endTimestamp = time(nullptr);
};

#endif /* MINESWEEPER_GAME_HPP_ */
