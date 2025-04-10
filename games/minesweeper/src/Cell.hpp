#ifndef MINESWEEPER_CELL_HPP_
#define MINESWEEPER_CELL_HPP_

#include "IDisplayModule.hpp"
#include <cstddef>
#include <cstdint>

class Cell {
public:
    Cell(std::size_t x, std::size_t y);

    enum State {
        HIDDEN = 0,
        EXPLODED,
        FLAGGED,
        REVEALED
    };

    /* Game run method */
    void onLeftClick();
    void onRightClick();
    State getStatus() { return _state; }
    bool shouldRevealAround();

    /* Admin methods */
    bool isBomb() { return _isBomb; }
    void setBomb() { _isBomb = true; }
    void setBombNeighbourCount(std::size_t count)
    { _bombNeighbourCount = count; }
    void safeReveal();
    void explode();

    void draw(IDisplayModule &dsp);
    std::size_t _x;
    std::size_t _y;
protected:
    void reveal();
private:
    std::size_t _bombNeighbourCount = 0;
    bool _isBomb = false;
    State _state = HIDDEN;
};

#endif /* MINESWEEPER_CELL_HPP_ */
