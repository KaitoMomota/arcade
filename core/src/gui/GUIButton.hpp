#ifndef GUI_BUTTON_HPP_
    #define GUIBUTTON_HPP_

    #include "IDisplayModule.hpp"
    #include "Color.hpp"
    #include "Objects.hpp"

    #define FONT_BUTTON "assets/minecraft.ttf"

class GUIButton {
    public:
        GUIButton(const Position &pos, const Size &size, const std::string &text, Color::ColorID color);
        void draw(IDisplayModule &dsp);
        bool isHover(Position pos) const;
    protected:
        Rectangle rect;
        Text txt;
    private:
        std::string text;
};

#endif /* !GUIBUTTON_HPP_ */
