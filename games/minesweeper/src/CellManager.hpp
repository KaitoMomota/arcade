#ifndef MINESWEEPER_CELL_MANAGER_HPP_
#define MINESWEEPER_CELL_MANAGER_HPP_

#include "Cell.hpp"
#include "IDisplayModule.hpp"
#include <cstddef>
#include <vector>
class CellManager {
public:
    CellManager(std::size_t x, std::size_t y);

    void manageLeftClick(std::size_t x, std::size_t y);
    void manageRightClick(std::size_t x, std::size_t y);

    void explode();
    void safeRevealCell(std::size_t x, std::size_t y);
    void showBombs();

    void setRandomBombs(std::size_t count,
                         std::size_t x, std::size_t y);
    void computeBombNeighbourCount();
    std::size_t countBombNeighbours(std::size_t x, std::size_t y);

    bool isExploded() { return _isExploded; }
    bool checkForWin();

    void draw(IDisplayModule &dsp);
protected:
private:
    bool _isExploded = false;
    std::vector<std::vector<Cell>> _cells = {};
};

#endif /* MINESWEEPER_CELL_MANAGER_HPP_ */
