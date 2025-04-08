#include "ModuleSelectionButton.hpp"

ModuleSelectionButton::ModuleSelectionButton(IModule *m, const Position &pos,
    const Size &size, Color::ColorID color)  : GUIButton(pos, size, m->getPlugin().getName() + "-" + m->getPlugin().getVersion(), color)
{
    this->module = module;
}

IModule *ModuleSelectionButton::getModule()
{
    return this->module;
}
