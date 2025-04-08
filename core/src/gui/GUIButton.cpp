#include <iostream>
#include "GUIButton.hpp"

GUIButton::GUIButton(const Position &pos, const Size &size, const std::string &text, Color::ColorID color)
{
    rect.getTransform().getPosition().setPosition(pos.getX(), pos.getY());
    rect.getTransform().getSize().setX(size.getX());
    rect.getTransform().getSize().setY(size.getY());
    rect.setColor(color);
    this->text = text;
}

void GUIButton::draw(IDisplayModule &dsp)
{
    dsp.draw(this->rect);
}

bool GUIButton::isHover(Position pos)
{
    return false;
}
