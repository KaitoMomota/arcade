#include <ncurses.h>

#include "NCursesDisplayModule.hpp"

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
}

void NCursesDisplayModule::destroy()
{
    endwin();
}

void NCursesDisplayModule::clear()
{
    erase();
}

void NCursesDisplayModule::display()
{
    refresh();
}

void NCursesDisplayModule::draw(const Text &text)
{
    const Position &pos = text.getTransform().getPosition();

    mvaddstr(pos.getY(), pos.getX(), text.getText().c_str());
}

extern "C" IDisplayModule *getGraphics()
{
    return new NCursesDisplayModule();
}
