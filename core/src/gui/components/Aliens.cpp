#include "gui/Theme.hpp"
#include "gui/components/Aliens.hpp"

#define ALIEN_COUNT 7
#define ALIEN_GAP 4
#define ALIENS_X 2
#define ALIENS_Y 7.7
#define MARCH_LENGTH 10
#define STEP_DURATION 0.45

void Aliens::draw(IDisplayModule &dsp, double time) const
{
    int position = (int) (time / STEP_DURATION) % (MARCH_LENGTH * 2);

    if (position > MARCH_LENGTH)
        position = MARCH_LENGTH * 2 - position;
    for (int i = 0; i < ALIEN_COUNT; i++)
        this->drawAlien(dsp, i % 2 ? SQUID : CRAB, ALIENS_X + position + i * ALIEN_GAP, ALIENS_Y, time);
}

void Aliens::drawAlien(IDisplayModule &dsp, Kind kind, double x, double y, double time) const
{
    std::string asset = kind == CRAB ? "assets/menu/crab" : "assets/menu/squid";
    std::string frame = (int) (time / STEP_DURATION) % 2 ? "_1" : "_0";

    Theme::drawSprite(dsp, asset + frame, x, y, kind == CRAB ? Theme::PINK : Theme::CYAN);
}
