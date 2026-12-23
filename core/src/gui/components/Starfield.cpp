#include <cmath>
#include <random>
#include "gui/Theme.hpp"
#include "gui/components/Starfield.hpp"

#define STAR_COUNT 40
#define FAST_STAR 1.2

Starfield::Starfield()
{
    std::mt19937 random(std::random_device{}());
    std::uniform_real_distribution<double> x(0, MENU_WIDTH);
    std::uniform_real_distribution<double> y(0, MENU_HEIGHT);
    std::uniform_real_distribution<double> speed(0.4, 1.8);

    for (int i = 0; i < STAR_COUNT; i++)
        this->stars.push_back({x(random), y(random), speed(random)});
}

void Starfield::draw(IDisplayModule &dsp, double time) const
{
    for (const Star &star : this->stars)
        Theme::drawText(dsp, ".", star.x, std::fmod(star.y + time * star.speed, MENU_HEIGHT),
            star.speed > FAST_STAR ? Theme::MUTED : Theme::DARK);
}
