#ifndef NCURSES_DISPLAY_MODULE_HPP_
#define NCURSES_DISPLAY_MODULE_HPP_

#include "ADisplayModule.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
#include "KeyEventManager.hpp"
#include "NCursesCache.hpp"
#include "Objects.hpp"
#include <cstddef>
#include <iterator>
#include <sys/types.h>

std::size_t const NCURSES_COLOR_OFFSET = 16;
std::size_t const NCURSES_COLOR_OFFSET_BACKGROUND = 16;
#define NCURSES_COLOR_NUMBER(f, b) ((f) + (NCURSES_COLOR_OFFSET_BACKGROUND * (b)))
#define NCURSES_COLOR_CONVERT(c) ((((int) c) * 1000) / 256)

class NCursesDisplayModule : public ADisplayModule
{
public:
    NCursesDisplayModule() : _keyEventManager(_currentEvents) {}

    // x and y will be ignored for the ncurses part.
    void init(int x, int y);

    void clear();

    void draw(const Sprite &sprite);
    void draw(const Text &text);
    void draw(const Rectangle &rectangle);

    void display();

    void destroy();

    std::queue<IEvent *> pollEvents();

    void setWindowSize(int, int) {};

    ArcadeKey getArcadeKeyByKeyCode(int);

    const Plugin &getPlugin() const { return this->_plugin; }
protected:
    void manageEvents();
    void manageSingleEvent(int c);
    void manageSingleMouseEvent();
    void loadColorPalette(void);
    void print(int y, int x, const std::string &str);
    void drawFilledRect(const Rectangle &rectangle);
    void drawNotFilledRect(const Rectangle &rectangle);
private:
    Plugin _plugin = Plugin("ncurses", "0.0.1", "Mani Gillier", "");
    NCursesCacheManager _cacheManager = {};
    std::size_t x_off = 0;
    std::size_t y_off = 0;
    std::queue<IEvent *> _currentEvents;
    KeyEventManager _keyEventManager;
};

#endif /* NCURSES_DISPLAY_MODULE_HPP_ */
