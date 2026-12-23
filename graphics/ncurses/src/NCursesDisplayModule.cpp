#include <algorithm>
#include <clocale>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <ncurses.h>
#include <ostream>
#include <string>
#include <term.h>
#include <unistd.h>

#include "NCursesDisplayModule.hpp"
#include "Color.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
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
    // getch is non-blocking
    (void) timeout(30);
    //(void) raw();
    (void) set_escdelay(20);
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    mouseinterval(0);
    setlocale(LC_ALL, "en_US.UTF-8");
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
    this->x_off = std::max(0, (COLS - (int) this->_gridSize.first * 2) / 2);
    this->y_off = std::max(0, (LINES - (int) this->_gridSize.second - 1) / 2);
}

void NCursesDisplayModule::display()
{
    attron(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
    for (std::size_t x = x_off - 1; x < (COLS - x_off) + 1; x++) {
        if (x == x_off - 1) {
            mvaddch(y_off - 1, x, ACS_ULCORNER);
            mvaddch(LINES - y_off - 2 + (LINES % 2), x, ACS_LLCORNER);
            continue;
        }
        if (x == COLS - x_off) {
            mvaddch(y_off - 1, x, ACS_URCORNER);
            mvaddch(LINES - y_off - 2 + (LINES % 2), x, ACS_LRCORNER);
            continue;
        }
        mvaddch(y_off - 1, x, ACS_HLINE);
        mvaddch(LINES - y_off - 2 + (LINES % 2), x, ACS_HLINE);
    }
    for (std::size_t y = y_off; y < (LINES - y_off) - 2 + (LINES % 2); y++) {
        mvaddch(y, x_off - 1, ACS_VLINE);
        mvaddch(y, COLS - x_off, ACS_VLINE);
    }
    attroff(COLOR_PAIR(NCURSES_COLOR_NUMBER(Color::WHITE, Color::BACKGROUND)));
    refresh();
}

std::queue<IEvent *> NCursesDisplayModule::pollEvents()
{
    this->manageEvents();
    std::queue<IEvent *> return_value = _currentEvents;

    while (!_currentEvents.empty())
        _currentEvents.pop();
    return return_value;
}

void NCursesDisplayModule::draw(const Text &text)
{
    const Position &pos = text.getTransform().getPosition();
    short color_nbr = NCURSES_COLOR_NUMBER(text.getColor(), Color::BACKGROUND);

    attron(COLOR_PAIR(color_nbr));
    this->print(pos.getY() + y_off, pos.getX() * 2 + x_off, text.getText());
    attroff(COLOR_PAIR(color_nbr));
}

void NCursesDisplayModule::draw(const Sprite &sprite)
{
    const Position &pos = sprite.getTransform().getPosition();
    std::vector<std::string> text = _cacheManager.cacheSprite(sprite);
    short color_nbr = NCURSES_COLOR_NUMBER(sprite.getColor(), Color::BACKGROUND);

    attron(COLOR_PAIR(color_nbr));
    for (std::size_t i = 0; i < text.size(); i++)
        this->print(pos.getY() + i + y_off, pos.getX() * 2 + x_off, text[i]);
    attroff(COLOR_PAIR(color_nbr));
}

void NCursesDisplayModule::draw(const Rectangle &rect)
{
    if (rect.isFilled())
        drawFilledRect(rect);
    else
        drawNotFilledRect(rect);
}

void NCursesDisplayModule::print(int y, int x, const std::string &str)
{
    mvaddnstr(y, x, str.c_str(), std::max(0, COLS - x));
}

void NCursesDisplayModule::drawFilledRect(const Rectangle &rect)
{
    const Position &pos = rect.getTransform().getPosition();
    const Size &size = rect.getTransform().getSize();
    std::string str(std::ceil(size.getX() * 2), ' ');
    short color_nbr = NCURSES_COLOR_NUMBER(rect.getColor(), rect.getColor());

    attron(COLOR_PAIR(color_nbr));
    for (std::size_t i = 0; i < size.getY(); i++)
        this->print(pos.getY() + i + y_off, pos.getX() * 2 + x_off, str);
    attroff(COLOR_PAIR(color_nbr));
}
void NCursesDisplayModule::drawNotFilledRect(const Rectangle &rect)
{
    const Position &pos = rect.getTransform().getPosition();
    const Size &size = rect.getTransform().getSize();
    short color_nbr = NCURSES_COLOR_NUMBER(rect.getColor(), Color::BACKGROUND);

    attron(COLOR_PAIR(color_nbr));
    for (std::size_t i = 0; i < size.getX() * 2; i++) {
        if (i == 0) {
            mvaddch(pos.getY() + y_off, i + (pos.getX() * 2) + x_off,
                    ACS_ULCORNER);
            mvaddch(pos.getY() + size.getY() - 1 + y_off,
                    i + (pos.getX() * 2) + x_off,
                    ACS_LLCORNER);
            continue;
        }
        if (i == size.getX() * 2 - 1) {
            mvaddch(pos.getY() + y_off, i + (pos.getX() * 2) + x_off,
                    ACS_URCORNER);
            mvaddch(pos.getY() + size.getY() - 1 + y_off,
                    i + (pos.getX() * 2) + x_off,
                    ACS_LRCORNER);
            continue;
        }
        mvaddch(pos.getY() + y_off, i + (pos.getX() * 2) + x_off,
                ACS_HLINE);
        mvaddch(pos.getY() + size.getY() - 1 + y_off,
                i + (pos.getX() * 2) + x_off,
                ACS_HLINE);
    }
    for (std::size_t i = 0; i < size.getY(); i++) {
        if (i == 0)
            continue;
        if (i == size.getY() - 1)
            continue;
        mvaddch(i + y_off + pos.getY(), pos.getX() * 2 + x_off, ACS_VLINE);
        mvaddch(i + y_off + pos.getY(), (pos.getX() + size.getX()) * 2 + x_off - 1,
                ACS_VLINE);
    }
    attroff(COLOR_PAIR(color_nbr));
}

void NCursesDisplayModule::loadColorPalette(void)
{
    clearok(stdscr, TRUE);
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

void NCursesDisplayModule::manageEvents()
{
    int c = getch();

    while (c != ERR) {
        this->manageSingleEvent(c);
        c = getch();
    }
    _keyEventManager.updateKeys();
}

static const std::map<int, ArcadeKey> _keyEvents = {
    {'\n', RETURN},
    {'\r', RETURN},
    {KEY_ENTER, RETURN},
    {27, ESCAPE},
    {KEY_BACKSPACE, BACKSPACE},
    {KEY_BTAB, TAB},
    {' ', SPACE},
    {'!', EXCLAIM},
    {'"', QUOTEDBL},
    {'#', HASH},
    {'%', PERCENT},
    {'$', DOLLAR},
    {'&', AMPERSAND},
    {'\'', QUOTE},
    {'(', LEFTPAREN},
    {')', RIGHTPAREN},
    {'*', ASTERISK},
    {'+', PLUS},
    {',', COMMA},
    {'-', MINUS},
    {'.', PERIOD},
    {'/', SLASH},
    {'0', ZERO},
    {'1', ONE},
    {'2', TWO},
    {'3', THREE},
    {'4', FOUR},
    {'5', FIVE},
    {'6', SIX},
    {'7', SEVEN},
    {'8', EIGHT},
    {'9', NINE},
    {':', COLON},
    {';', SEMICOLON},
    {'<', LESS},
    {'=', EQUALS},
    {'>', GREATER},
    {'?', QUESTION},
    {'@', AT},
    {'[', LEFTBRACKET},
    {'\\', BACKSLASH},
    {']', RIGHTBRACKET},
    {'^', CARET},
    {'_', UNDERSCORE},
    {'`', BACKQUOTE},
    {'A', A},
    {'B', B},
    {'C', C},
    {'D', D},
    {'E', E},
    {'F', F},
    {'G', G},
    {'H', H},
    {'I', I},
    {'J', J},
    {'K', K},
    {'L', L},
    {'M', M},
    {'N', N},
    {'O', O},
    {'P', P},
    {'Q', Q},
    {'R', R},
    {'S', S},
    {'T', T},
    {'U', U},
    {'V', V},
    {'W', W},
    {'X', X},
    {'Y', Y},
    {'Z', Z},
    {'a', A},
    {'b', B},
    {'c', C},
    {'d', D},
    {'e', E},
    {'f', F},
    {'g', G},
    {'h', H},
    {'i', I},
    {'j', J},
    {'k', K},
    {'l', L},
    {'m', M},
    {'n', N},
    {'o', O},
    {'p', P},
    {'q', Q},
    {'r', R},
    {'s', S},
    {'t', T},
    {'u', U},
    {'v', V},
    {'w', W},
    {'x', X},
    {'y', Y},
    {'z', Z},
    {KEY_F(1), F1},
    {KEY_F(2), F2},
    {KEY_F(3), F3},
    {KEY_F(4), F4},
    {KEY_F(5), F5},
    {KEY_F(6), F6},
    {KEY_F(7), F7},
    {KEY_F(8), F8},
    {KEY_F(9), F9},
    {KEY_F(10), F10},
    {KEY_F(11), F11},
    {KEY_F(12), F12},
    {KEY_PRINT, PRINTSCREEN},
    {KEY_SUSPEND, PAUSE},
    {KEY_IC, INSERT},
    {KEY_HOME, HOME},
    {KEY_DC, DELETE},
    {KEY_END, END},
    {KEY_RIGHT, RIGHT},
    {KEY_LEFT, LEFT},
    {KEY_DOWN, DOWN},
    {KEY_UP, UP}
};

ArcadeKey NCursesDisplayModule::getArcadeKeyByKeyCode(int code)
{
    if (_keyEvents.contains(code)) {
        return _keyEvents.at(code);
    }
    return UNKNOWN;
}

void NCursesDisplayModule::manageSingleEvent(int c)
{
    ArcadeKey key;

    switch (c) {
    case KEY_MOUSE:
        this->manageSingleMouseEvent();
        return;
    default:
        key = this->getArcadeKeyByKeyCode(c);
        if (key == UNKNOWN)
            return;
        _keyEventManager.tickKey(key);
    };
}

void NCursesDisplayModule::manageSingleMouseEvent()
{
    MEVENT event;
    int result = getmouse(&event);

    event.x -= x_off;
    event.x /= 2;
    event.y -= y_off;
    if (result == ERR)
        return;
    switch (event.bstate) {
    case BUTTON1_PRESSED:
        _currentEvents.push(new MouseButtonPressedEvent(MOUSE1, event.x, event.y));
        break;
    case BUTTON1_RELEASED:
        _currentEvents.push(new MouseButtonReleasedEvent(MOUSE1, event.x, event.y));
        break;
    case BUTTON3_PRESSED:
        _currentEvents.push(new MouseButtonPressedEvent(MOUSE2, event.x, event.y));
        break;
    case BUTTON3_RELEASED:
        _currentEvents.push(new MouseButtonReleasedEvent(MOUSE2, event.x, event.y));
        break;
    default:
        break;
    };
}

extern "C" IDisplayModule *getGraphics()
{
    int error = 0;

    if (!isatty(STDOUT_FILENO) || setupterm(nullptr, STDOUT_FILENO, &error) == ERR)
        return nullptr;
    return new NCursesDisplayModule();
}
