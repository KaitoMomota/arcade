#include <iostream>
#include "gui/GUIButton.hpp"

GUIButton::GUIButton(const Position &pos, const Size &size, const std::string &text, Color::ColorID color)
{
    rect.getTransform().getPosition().setPosition(pos.getX(), pos.getY());
    rect.getTransform().getSize().setX(size.getX());
    rect.getTransform().getSize().setY(size.getY());
    rect.setColor(color);
    this->txt = Text(text, FONT_BUTTON);
    txt.getTransform().getSize().setY(0.8);
    txt.getTransform().getPosition().setX(pos.getX() + size.getX() / 2 - text.size() / 4 - 0.5);
    txt.getTransform().getPosition().setY(pos.getY() + size.getY() / 2 - 0.4);
}

void GUIButton::draw(IDisplayModule &dsp)
{
    dsp.draw(this->rect);
    dsp.draw(txt);
}

bool GUIButton::isHover(Position pos) const
{
    const Transform &t = this->rect.getTransform();
    const Position &p = t.getPosition();
    const Size &s = t.getSize();

    return pos.getX() >= p.getX() && pos.getX() <= p.getX() + s.getX() 
        && pos.getY() >= p.getY() && pos.getY() <= p.getY() + s.getY();
}
