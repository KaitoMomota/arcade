#ifndef NCURSES_DISPLAY_MODULE_HPP_
#define NCURSES_DISPLAY_MODULE_HPP_

#include "ADisplayModule.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
#include "Objects.hpp"

class NCursesDisplayModule : public ADisplayModule
{
public:
    // x and y will be ignored for the ncurses part.
    void init(int x, int y);

    void clear();

    void draw(const Sprite &sprite) {}
    void draw(const Text &text);
    void draw(const Rectangle &rectangle) {}

    void display();

    void destroy();

    std::queue<IEvent *> pollEvents() { return {}; }

    ArcadeKey getArcadeKeyByKeyCode(int keyCode) { return {}; }

    const Plugin &getPlugin() const { return this->_plugin; }
protected:
    void loadColorPalette(void) {}
private:
    Plugin _plugin = Plugin("ncurses", "0.0.1", "Mani Gillier", "");
};

#endif /* NCURSES_DISPLAY_MODULE_HPP_ */
