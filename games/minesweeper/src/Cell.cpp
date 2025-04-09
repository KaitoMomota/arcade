#include "Cell.hpp"
#include "Color.hpp"
#include "IDisplayModule.hpp"
#include "Objects.hpp"
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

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
    Text text = {};

    text.setFontPath("assets/minecraft.ttf");
    text.getTransform().getPosition().setPosition(_x, _y);
    text.getTransform().getSize().setPosition(0.1, 1.f);
    switch (_state) {
    case HIDDEN:
        text.setText("# ");
        text.setColor(Color::ColorID::WHITE);
        break;
    case EXPLODED:
        text.setText("B ");
        text.setColor(Color::ColorID::RED);
        break;
    case FLAGGED:
        text.setText("X ");
        text.setColor(Color::ColorID::PURPLE);
        break;
    default:
        std::array<std::string, 9> _char = {
            "  ",
            "1 ",
            "2 ",
            "3 ",
            "4 ",
            "5 ",
            "6 ",
            "7 ",
            "8 "
        };
        std::array<Color::ColorID, 9> _color = {
            Color::ColorID::TRANSPARENT,
            Color::ColorID::GREEN,
            Color::ColorID::YELLOW,
            Color::ColorID::ORANGE,
            Color::ColorID::ORANGE,
            Color::ColorID::RED,
            Color::ColorID::RED,
            Color::ColorID::PURPLE,
            Color::ColorID::PURPLE,
        };
        text.setText(_char[_bombNeighbourCount]);
        text.setColor(_color[_bombNeighbourCount]);
        break;
    }
    dsp.draw(text);
}
