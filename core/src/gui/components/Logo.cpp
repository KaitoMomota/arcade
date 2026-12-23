#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include "gui/Theme.hpp"
#include "gui/components/Logo.hpp"

#define LOGO_X 2
#define LOGO_Y 2
#define SHADOW_OFFSET 0.375
#define FALL_HEIGHT 9
#define SHINE_PERIOD 5.0

static const std::array<std::string, 5> LOGO = {
    " ###  ####   ####  ###  ####  #####",
    "#   # #   # #     #   # #   # #    ",
    "##### ####  #     ##### #   # #### ",
    "#   # #  #  #     #   # #   # #    ",
    "#   # #   #  #### #   # ####  #####"
};

void Logo::draw(IDisplayModule &dsp, double time) const
{
    double progress = 0.0;
    double fall = 0.0;

    for (int layer = 0; layer < 2; layer++) {
        for (int y = 0; y < (int) LOGO.size(); y++) {
            for (int x = 0; x < (int) LOGO[y].size(); x++) {
                if (LOGO[y][x] != '#')
                    continue;
                progress = std::clamp((time - x * 0.012 - (4 - y) * 0.05) / 0.4, 0.0, 1.0);
                fall = std::pow(1 - progress, 2) * FALL_HEIGHT;
                if (layer == 0 && progress == 1.0)
                    this->drawPixel(dsp, x + SHADOW_OFFSET, y + SHADOW_OFFSET, Theme::DARK);
                if (layer == 1 && progress > 0.0)
                    this->drawPixel(dsp, x, y - fall, this->getColor(x, y, time));
            }
        }
    }
}

void Logo::drawPixel(IDisplayModule &dsp, double x, double y, Color::ColorID color) const
{
    Rectangle pixel;

    if (LOGO_Y + y < 0)
        return;
    pixel.setColor(color);
    pixel.getTransform().getPosition().setPosition(LOGO_X + x, LOGO_Y + y);
    pixel.getTransform().getSize().setPosition(1, 1);
    dsp.draw(pixel);
}

Color::ColorID Logo::getColor(int x, int y, double time) const
{
    double shine = std::fmod(time, SHINE_PERIOD) * 40 - 40;

    return std::abs(x + y - shine) < 1.5 ? Theme::TEXT : Theme::LOGO[y];
}
