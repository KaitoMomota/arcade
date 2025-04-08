#include <cstddef>

#include "CellManager.hpp"
#include "Cell.hpp"

CellManager::CellManager(std::size_t x, std::size_t y)
{
    for (std::size_t i = 0; i < x; i++) {
        _cells.push_back({});
        for (std::size_t j = 0; j < y; j++)
            _cells[i].push_back(Cell(i, j));
    }
}

void CellManager::manageLeftClick(std::size_t x, std::size_t y)
{
    _cells[x][y].onLeftClick();
    switch (_cells[x][y].getStatus()) {
    case Cell::REVEALED:
        this->safeRevealCell(x, y);
        break;
    case Cell::EXPLODED:
        this->explode();
        break;
    default:
        return;
    }
}
