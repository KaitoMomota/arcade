#include <algorithm>
#include <cstddef>
#include <random>
#include <utility>

#include "CellManager.hpp"
#include "Cell.hpp"
#include "IDisplayModule.hpp"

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
    if (x >= _cells.size())
        return;
    if (y >= _cells[0].size())
        return;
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
    if (x >= _cells.size())
        return;
    if (y >= _cells[0].size())
        return;
    if (_flagCount == _bombCount
        && _cells[x][y].getStatus() != Cell::FLAGGED)
        return;
    _cells[x][y].onRightClick();
    switch (_cells[x][y].getStatus()) {
    case Cell::HIDDEN:
        _flagCount--;
        break;
    case Cell::FLAGGED:
        _flagCount++;
        break;
    default:
        return;
    };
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
        for (std::size_t j = start_y; j <= end_y; j++) {
            if (_cells[i][j].getStatus() != Cell::HIDDEN)
                continue;
            this->safeRevealCell(i, j);
        }
}

void CellManager::showBombs()
{
    for (auto &line : _cells)
        for (auto &cell : line)
            if (cell.isBomb())
                cell.explode();
}

static bool isNeighbouring(std::size_t x0, std::size_t y0,
                           std::size_t x1, std::size_t y1)
{
    std::size_t dx = 0;
    std::size_t dy = 0;

    if (x0 > x1)
        std::swap(x0, x1);
    if (y0 > y1)
        std::swap(y0, y1);
    dx = x1 - x0;
    dy = y1 - y0;
    return (dx <= 1 && dy <= 1);
}

void CellManager::setRandomBombs(std::size_t count,
                                  std::size_t x, std::size_t y)
{
    std::vector<Cell *> temp = {};
    std::default_random_engine generator(std::random_device{}());

    for (std::size_t i = 0; i < _cells.size(); i++)
        for (std::size_t j = 0; j < _cells[i].size(); j++)
            if (!isNeighbouring(x, y, i, j))
                temp.push_back(&_cells[i][j]);
    std::shuffle(temp.begin(), temp.end(), generator);
    if (count > temp.size())
        count = temp.size();
    _bombCount = count;
    for (std::size_t i = 0; i < count; i++)
        temp[i]->setBomb();
    computeBombNeighbourCount();
}

std::size_t CellManager::countBombNeighbours(std::size_t x, std::size_t y)
{
    std::size_t start_x = x;
    std::size_t end_x = x;
    std::size_t start_y = y;
    std::size_t end_y = y;
    std::size_t size_x = _cells.size();
    std::size_t size_y = size_x > 0 ? _cells[0].size() : 0;
    std::size_t count = 0;

    if (x > 0)
        start_x = x - 1;
    if (x < size_x - 1)
        end_x = x + 1;
    if (y > 0)
        start_y = y - 1;
    if (y < size_y - 1)
        end_y = y + 1;
    for (std::size_t i = start_x; i <= end_x; i++)
        for (std::size_t j = start_y; j <= end_y; j++) {
            if (i == x && j == y)
                continue;
            count += _cells[i][j].isBomb();
        }
    return count;
}

void CellManager::computeBombNeighbourCount()
{
    for (std::size_t i = 0; i < _cells.size(); i++) {
        for (std::size_t j = 0; j < _cells[i].size(); j++) {
            if (_cells[i][j].isBomb())
                continue;
            _cells[i][j].setBombNeighbourCount(countBombNeighbours(i, j));
        }
    }
}

bool CellManager::checkForWin()
{
    for (auto &line : _cells)
        for (auto &cell : line) {
            switch (cell.getStatus()) {
            case Cell::HIDDEN:
            case Cell::FLAGGED:
                if (cell.isBomb())
                    break;
                return false;
            case Cell::EXPLODED:
                return false;
            default:
                break;
            }
        }
    return true;
}

void CellManager::draw(IDisplayModule &dsp)
{
    for (auto &line : _cells)
        for (auto &cell : line)
            cell.draw(dsp);
}

std::size_t CellManager::getYOffset()
{
    if (_cells.empty())
        return 0;
    return _cells[0].size();
}

std::size_t CellManager::computeRevealedCellCount()
{
    std::size_t revealedCount = 0;

    for (auto &line : _cells)
        for (auto &cell : line)
            revealedCount += cell.getStatus() == Cell::REVEALED;
    return revealedCount;
}
