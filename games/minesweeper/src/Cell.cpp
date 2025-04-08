#include "Cell.hpp"
#include <cstddef>

Cell::Cell(std::size_t x, std::size_t y) : _x(x), _y(y) {}

void Cell::onLeftClick()
{
    if (this->getStatus() != Cell::HIDDEN)
        return;
    if (this->isBomb())
        this->reveal();
    else
        this->explode();
}

void Cell::onRightClick()
{
    switch (this->getStatus()) {
    case HIDDEN:
        this->_state = FLAGGED;
        break;
    case FLAGGED:
        this->_state = HIDDEN;
        break;
    default:
        return;
    }
}

void Cell::safeReveal()
{
    if (this->isBomb())
        return;
    this->_state = REVEALED;
}

void Cell::reveal()
{
    if (this->isBomb()) {
        this->explode();
        return;
    }
    this->_state = REVEALED;
}

void Cell::explode()
{
    this->_state = EXPLODED;
}

bool Cell::shouldRevealAround()
{
    if (this->isBomb())
        return false;
    return _bombNeighbourCount == 0;
}
