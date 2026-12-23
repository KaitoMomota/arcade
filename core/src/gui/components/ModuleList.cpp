#include <algorithm>
#include <cmath>
#include "gui/Theme.hpp"
#include "gui/components/ModuleList.hpp"

#define LIST_WIDTH 17
#define VISIBLE_MODULES 3
#define MODULE_HEIGHT 3
#define NAME_X 3.5
#define VERSION_X 14
#define SCROLL_X 8

ModuleList::ModuleList(const std::string &title, const Position &position,
    Color::ColorID color, Aliens::Kind alien)
    : title(title), position(position), color(color), alien(alien)
{
}

void ModuleList::setModules(const std::vector<IModule *> &modules)
{
    this->modules = modules;
    this->cursor = 0;
}

void ModuleList::select(const IModule *module)
{
    auto found = std::find(this->modules.begin(), this->modules.end(), module);

    if (found != this->modules.end())
        this->cursor = found - this->modules.begin();
}

void ModuleList::moveCursor(int offset)
{
    if (this->cursor + offset < this->modules.size())
        this->cursor += offset;
}

void ModuleList::next()
{
    this->cursor = (this->cursor + 1) % this->modules.size();
}

bool ModuleList::click(const Position &click)
{
    int x = click.getX() - this->position.getX();
    int y = click.getY() - std::floor(this->position.getY()) - 1;
    std::size_t index = 0;

    if (x < 0 || x >= LIST_WIDTH || y < 0 || y >= VISIBLE_MODULES * MODULE_HEIGHT)
        return false;
    index = this->getFirstVisible() + y / MODULE_HEIGHT;
    if (index >= this->modules.size())
        return false;
    this->cursor = index;
    return true;
}

IModule *ModuleList::getSelected() const
{
    return this->modules[this->cursor];
}

std::size_t ModuleList::getFirstVisible() const
{
    if (this->modules.size() <= VISIBLE_MODULES || this->cursor == 0)
        return 0;
    return std::min(this->cursor - 1, this->modules.size() - VISIBLE_MODULES);
}

void ModuleList::draw(IDisplayModule &dsp, bool active, double time) const
{
    std::size_t first = this->getFirstVisible();
    std::size_t last = std::min(first + VISIBLE_MODULES, this->modules.size());
    std::string count = std::to_string(this->cursor + 1) + "/" + std::to_string(this->modules.size());

    Theme::drawText(dsp, this->title, this->position.getX(), this->position.getY(),
        active ? this->color : Theme::TEXT);
    Theme::drawTextRight(dsp, count, this->position.getX() + LIST_WIDTH, this->position.getY(),
        Theme::MUTED);
    if (first > 0)
        Theme::drawSprite(dsp, "assets/menu/arrow_up", this->position.getX() + SCROLL_X,
            this->position.getY(), this->color);
    if (last < this->modules.size())
        Theme::drawSprite(dsp, "assets/menu/arrow_down", this->position.getX() + SCROLL_X,
            this->position.getY() + 1 + VISIBLE_MODULES * MODULE_HEIGHT, this->color);
    for (std::size_t i = first; i < last; i++)
        this->drawModule(dsp, i, active, time);
}

void ModuleList::drawModule(IDisplayModule &dsp, std::size_t index, bool active, double time) const
{
    const Plugin &plugin = this->modules[index]->getPlugin();
    bool selected = index == this->cursor;
    double x = this->position.getX();
    double y = std::floor(this->position.getY()) + 2 + (index - this->getFirstVisible()) * MODULE_HEIGHT;
    double textY = y + 0.1;
    Rectangle frame;

    if (selected) {
        frame.fillRect(false);
        frame.setColor(active ? this->color : Theme::MUTED);
        frame.getTransform().getPosition().setPosition(x, y - 1);
        frame.getTransform().getSize().setPosition(LIST_WIDTH, MODULE_HEIGHT);
        dsp.draw(frame);
    }
    if (selected && active)
        this->aliens.drawAlien(dsp, this->alien, x + 1, y, time);
    Theme::drawText(dsp, Theme::toUpper(plugin.getName()), x + NAME_X, textY,
        selected ? Theme::TEXT : Theme::MUTED);
    Theme::drawText(dsp, plugin.getVersion(), x + VERSION_X, textY, Theme::MUTED);
}
