#ifndef MINESWEEPER_CELL_HPP_
#define MINESWEEPER_CELL_HPP_

#include <cstddef>
#include <cstdint>

class Cell {
public:
    Cell(std::size_t x, std::size_t y);

    enum State {
        HIDDEN = 0,
        EXPLODED,
        REVEALED
    };

    void onClick();
    State getStatus();
    std::uint8_t getBombNeighbourCount();

    /* Admin methods */
    bool isBomb();
    void setBomb();
private:
    bool _isBomb;
    State _state = HIDDEN;
};

#endif /* MINESWEEPER_CELL_HPP_ */
