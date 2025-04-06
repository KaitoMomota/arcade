#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <ncurses.h>
#include <ostream>

#include "NCursesDisplayModule.hpp"
#include "Color.hpp"
#include "Objects.hpp"
#include "Transform.hpp"

void NCursesDisplayModule::init(int x, int y)
{
    (void) x;
    (void) y;
    // Init the screen
    (void) initscr();
    // Even arrow are treated as chars
    (void) keypad(stdscr, TRUE);
    // Every char written is sent directly
    (void) cbreak();
    // Hides the written chars
    (void) noecho();
    // Hides the cursor
    (void) curs_set(0);
    // Starts the color
    (void) start_color();
}

void NCursesDisplayModule::destroy()
{
    endwin();
}

void NCursesDisplayModule::clear()
{
    attron(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::BACKGROUND, Color::BACKGROUND)));
    erase();
    attroff(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::BACKGROUND, Color::BACKGROUND)));
    this->x_off = (COLS - (this->_gridSize.first * 2)) / 2;
    this->y_off = (LINES - this->_gridSize.second) / 2;
}

void NCursesDisplayModule::display()
{
    attron(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
    for (std::size_t x = x_off - 1; x < (COLS - x_off) + 1; x++) {
        if (x == x_off - 1) {
            mvaddch(y_off - 1, x, ACS_ULCORNER);
            mvaddch(LINES - y_off, x, ACS_LLCORNER);
            continue;
        }
        if (x == COLS - x_off) {
            mvaddch(y_off - 1, x, ACS_URCORNER);
            mvaddch(LINES - y_off, x, ACS_LRCORNER);
            continue;
        }
        mvaddch(y_off - 1, x, ACS_HLINE);
        mvaddch(LINES - y_off, x, ACS_HLINE);
    }
    for (std::size_t y = y_off; y < (LINES - y_off); y++) {
        mvaddch(y, x_off - 1, ACS_VLINE);
        mvaddch(y, COLS - x_off, ACS_VLINE);
    }
    attroff(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
    refresh();
}

void NCursesDisplayModule::draw(const Text &text)
{
    const Position &pos = text.getTransform().getPosition();
    short color_nbr = NCURSES_COLOR_NUMBER(text.getColor(), Color::BACKGROUND);

    attron(COLOR_PAIR(color_nbr));
    mvaddstr(pos.getY() + y_off, pos.getX() * 2 + x_off, text.getText().c_str());
    attroff(COLOR_PAIR(color_nbr));
}

void NCursesDisplayModule::draw(const Sprite &sprite)
{
    const Position &pos = sprite.getTransform().getPosition();
    std::vector<std::string> text = _cacheManager.cacheSprite(sprite);

    attron(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
    for (std::size_t i = 0; i < text.size(); i++)
        mvaddstr(pos.getY() + i + y_off, pos.getX() * 2 + x_off, text[i].c_str());
    attroff(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
}

void NCursesDisplayModule::draw(const Rectangle &rect)
{
    const Position &pos = rect.getTransform().getPosition();
    const Size &size = rect.getTransform().getSize();
    std::string str = {};
    short color_nbr = NCURSES_COLOR_NUMBER(rect.getColor(), rect.getColor());

    for (std::size_t i = 0; i < size.getX() * 2; i++)
        str.push_back(ACS_BLOCK);
    attron(COLOR_PAIR(color_nbr));
    for (std::size_t i = 0; i < size.getY(); i++)
        mvaddstr(pos.getY() + i + y_off, pos.getX() * 2 + x_off, str.c_str());
    attroff(COLOR_PAIR(color_nbr));
}

void NCursesDisplayModule::loadColorPalette(void)
{
    init_color(COLOR_BLACK,
               NCURSES_COLOR_CONVERT(_colorPaletteMap[Color::BACKGROUND].r)
               , NCURSES_COLOR_CONVERT(_colorPaletteMap[Color::BACKGROUND].g)
               , NCURSES_COLOR_CONVERT(_colorPaletteMap[Color::BACKGROUND].b));
    init_color(COLOR_WHITE,
               NCURSES_COLOR_CONVERT(255)
               , NCURSES_COLOR_CONVERT(255)
               , NCURSES_COLOR_CONVERT(255));
    for (std::size_t j = 0; j < NCURSES_COLOR_OFFSET_BACKGROUND; j++)
        for (std::size_t i = 0; i < NCURSES_COLOR_OFFSET_BACKGROUND; i++)
            init_pair(NCURSES_COLOR_NUMBER(i, j),
                      i + NCURSES_COLOR_OFFSET,
                      j + NCURSES_COLOR_OFFSET
                      + NCURSES_COLOR_OFFSET_BACKGROUND);
    for (auto color : _colorPaletteMap) {
        init_color(color.first + NCURSES_COLOR_OFFSET,
                   NCURSES_COLOR_CONVERT(color.second.r)
                   , NCURSES_COLOR_CONVERT(color.second.g)
                   , NCURSES_COLOR_CONVERT(color.second.b));
        init_color(color.first + NCURSES_COLOR_OFFSET
                   + NCURSES_COLOR_OFFSET_BACKGROUND,
                   NCURSES_COLOR_CONVERT(color.second.r)
                   , NCURSES_COLOR_CONVERT(color.second.g)
                   , NCURSES_COLOR_CONVERT(color.second.b));
    }
}

extern "C" IDisplayModule *getGraphics()
{
    return new NCursesDisplayModule();
}
