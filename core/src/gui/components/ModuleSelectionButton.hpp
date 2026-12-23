#ifndef MODULESELECTIONBUTTON_HPP_
    #define MODULESELECTIONBUTTON_HPP_

    #include "gui/GUIButton.hpp"
    #include "IModule.hpp"

class ModuleSelectionButton : public GUIButton {
    public:
        ModuleSelectionButton(IModule *m, const Position &pos, const Size &size, Color::ColorID color, int index);
        int getIndex() const;
        void setColor(Color::ColorID _color);
    private:
        int index = 0;
};

#endif /* !MODULESELECTIONBUTTON_HPP_ */
