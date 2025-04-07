#include "GUI.hpp"

void GUI::setVisible(bool visible)
{
    this->_visible = visible;
}

bool GUI::isVisible() const
{
    return this->_visible;
}
