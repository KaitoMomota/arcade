#include "gui/components/ModuleSelectionButton.hpp"

ModuleSelectionButton::ModuleSelectionButton(IModule *m, const Position &pos,
    const Size &size, Color::ColorID color, int index)  : GUIButton(pos, size, m->getPlugin().getName() + "-" + m->getPlugin().getVersion(), color)
{
    this->index = index;
}

int ModuleSelectionButton::getIndex() const
{
    return this->index;
}

void ModuleSelectionButton::setColor(Color::ColorID _color)
{
    rect.setColor(_color);
}
