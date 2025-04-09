#include "Cell.hpp"
#include "Color.hpp"
#include "IDisplayModule.hpp"
#include "Objects.hpp"
#include <cstddef>
#include <iostream>

Cell::Cell(std::size_t x, std::size_t y) : _x(x), _y(y) {}

void Cell::onLeftClick()
{
    std::cerr << "I'm cell " << _x << " " << _y << ". Got touched !"
              << std::endl;
    if (this->getStatus() != Cell::HIDDEN)
        return;
    if (this->isBomb())
        this->explode();
    else
        this->reveal();
}

void Cell::onRightClick()
{
    std::cerr << "I'm cell " << _x << " " << _y << ". Got RIGHT touched !"
              << std::endl;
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

void Cell::draw(IDisplayModule &dsp)
{
    Rectangle rect = {};

    rect.getTransform().getPosition().setPosition(_x, _y);
    rect.getTransform().getSize().setPosition(1.f, 1.f);
    switch (_state) {
    case HIDDEN:
        rect.setColor(Color::PURPLE);
        break;
    case EXPLODED:
        rect.setColor(Color::RED);
        break;
    case FLAGGED:
        rect.setColor(Color::GREEN);
        break;
    default:
        rect.setColor(Color::WHITE);
        break;
    }
    dsp.draw(rect);
}
