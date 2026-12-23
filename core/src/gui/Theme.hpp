#ifndef THEME_HPP_
    #define THEME_HPP_

    #include <array>
    #include <map>
    #include <string>
    #include "Color.hpp"
    #include "IDisplayModule.hpp"

    #define MENU_WIDTH 40
    #define MENU_HEIGHT 22
    #define MENU_FONT "assets/minecraft.ttf"
    #define TEXT_HEIGHT 0.8
    #define CHARACTER_WIDTH 0.54

namespace Theme {
    inline constexpr Color::ColorID NEON = Color::PURPLE;
    inline constexpr Color::ColorID PINK = Color::RED;
    inline constexpr Color::ColorID CYAN = Color::GREEN;
    inline constexpr Color::ColorID TEXT = Color::WHITE;
    inline constexpr Color::ColorID MUTED = Color::BLUE;
    inline constexpr Color::ColorID DARK = Color::BLACK;
    inline constexpr std::array<Color::ColorID, 5> LOGO = {
        Color::YELLOW, Color::RED, Color::PURPLE, Color::PURPLE, Color::ORANGE
    };

    inline const std::map<Color::ColorID, Color::color_t> PALETTE = {
        {Color::BACKGROUND, {13, 4, 28, 255}},
        {Color::WHITE, {247, 236, 255, 255}},
        {Color::BLUE, {146, 104, 200, 255}},
        {Color::BLACK, {66, 24, 118, 255}},
        {Color::YELLOW, {255, 160, 250, 255}},
        {Color::RED, {246, 96, 255, 255}},
        {Color::PURPLE, {204, 44, 255, 255}},
        {Color::ORANGE, {134, 38, 246, 255}},
        {Color::GREEN, {70, 232, 255, 255}}
    };

    void drawText(IDisplayModule &dsp, const std::string &text, double x, double y,
        Color::ColorID color);
    void drawTextRight(IDisplayModule &dsp, const std::string &text, double x, double y,
        Color::ColorID color);
    void drawTextCentered(IDisplayModule &dsp, const std::string &text, double y,
        Color::ColorID color);
    void drawSprite(IDisplayModule &dsp, const std::string &asset, double x, double y,
        Color::ColorID color);
    std::string toUpper(std::string text);
}

#endif /* !THEME_HPP_ */
