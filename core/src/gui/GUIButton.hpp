#ifndef GUI_BUTTON_HPP_
    #define GUIBUTTON_HPP_

    #include "IDisplayModule.hpp"
    #include "Color.hpp"
    #include "Objects.hpp"

class GUIButton {
    public:
        GUIButton(const Position &pos, const Size &size, const std::string &text, Color::ColorID color);
        void draw(IDisplayModule &dsp);
        bool isHover(Position pos);
    private:
        Rectangle rect;
        std::string text;
};

#endif /* !GUIBUTTON_HPP_ */
