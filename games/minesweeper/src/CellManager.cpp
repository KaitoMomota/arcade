#include <algorithm>
#include <cstddef>
#include <random>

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

void CellManager::manageRightClick(std::size_t x, std::size_t y)
{
    _cells[x][y].onRightClick();
}

void CellManager::explode()
{
    this->_isExploded = true;
    this->showBombs();
}

void CellManager::safeRevealCell(std::size_t x, std::size_t y)
{
    std::size_t start_x = x;
    std::size_t end_x = x;
    std::size_t start_y = y;
    std::size_t end_y = y;
    std::size_t size_x = _cells.size();
    std::size_t size_y = size_x > 0 ? _cells[0].size() : 0;

    if (_cells[x][y].getStatus() == Cell::REVEALED)
        return;
    _cells[x][y].safeReveal();
    if (!_cells[x][y].shouldRevealAround())
        return;
    if (x > 0)
        start_x = x - 1;
    if (x < size_x - 1)
        end_x = x + 1;
    if (y > 0)
        start_y = y - 1;
    if (y < size_y - 1)
        end_y = y + 1;
    for (std::size_t i = start_x; i <= end_x; i++)
        for (std::size_t j = start_y; j <= end_y; j++)
            this->safeRevealCell(i, j);
}

void CellManager::showBombs()
{
    for (auto &line : _cells)
        for (auto &cell : line)
            if (cell.isBomb())
                cell.explode();
}

void CellManager::setRandomBombs(std::size_t count,
                                  std::size_t x, std::size_t y)
{
    std::vector<Cell *> temp = {};
    std::default_random_engine generator;

    for (std::size_t i = 0; i < _cells.size(); i++)
        for (std::size_t j = 0; j < _cells[i].size(); j++)
            if (i != x && j != y)
                temp.push_back(&_cells[x][y]);
    std::shuffle(temp.begin(), temp.end(), generator);
    if (count > temp.size())
        count = temp.size();
    for (std::size_t i = 0; i < count; i++)
        temp[i]->setBomb();
}
