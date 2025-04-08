#ifndef MINESWEEPER_CELL_MANAGER_HPP_
#define MINESWEEPER_CELL_MANAGER_HPP_

#include "Cell.hpp"
#include <cstddef>
#include <vector>
class CellManager {
public:
    CellManager(std::size_t x, std::size_t y);

    void manageLeftClick(std::size_t x, std::size_t y);
    void manageRightClick(std::size_t x, std::size_t y);

    void updateAfterClick(std::size_t x, std::size_t y);

    void explode();
    void safeRevealCell(std::size_t x, std::size_t y);
    void showBombs();
protected:
private:
    std::vector<std::vector<Cell>> _cells = {};
};

#endif /* MINESWEEPER_CELL_MANAGER_HPP_ */
