#include <algorithm>
#include <cctype>
#include "gui/Theme.hpp"

void Theme::drawText(IDisplayModule &dsp, const std::string &text, double x, double y,
    Color::ColorID color)
{
    Text txt(text, MENU_FONT, color);

    txt.getTransform().getPosition().setPosition(x, y);
    txt.getTransform().getSize().setPosition(TEXT_HEIGHT, TEXT_HEIGHT);
    dsp.draw(txt);
}

void Theme::drawTextRight(IDisplayModule &dsp, const std::string &text, double x, double y,
    Color::ColorID color)
{
    drawText(dsp, text, x - text.size() * CHARACTER_WIDTH, y, color);
}

void Theme::drawTextCentered(IDisplayModule &dsp, const std::string &text, double y,
    Color::ColorID color)
{
    drawText(dsp, text, (MENU_WIDTH - text.size() * CHARACTER_WIDTH) / 2, y, color);
}

void Theme::drawSprite(IDisplayModule &dsp, const std::string &asset, double x, double y,
    Color::ColorID color)
{
    Sprite sprite(asset);

    sprite.setColor(color);
    sprite.getTransform().getPosition().setPosition(x, y);
    sprite.getTransform().getSize().setPosition(1.5, 1);
    dsp.draw(sprite);
}

std::string Theme::toUpper(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return text;
}
