#ifndef MODULESELECTIONBUTTON_HPP_
    #define MODULESELECTIONBUTTON_HPP_

    #include "../GUIButton.hpp"
    #include "IModule.hpp"

class ModuleSelectionButton : public GUIButton {
    public:
        ModuleSelectionButton(IModule *m, const Position &pos, const Size &size, Color::ColorID color);
        IModule *getModule();
    private:
        IModule *module = nullptr;
};

#endif /* !MODULESELECTIONBUTTON_HPP_ */
