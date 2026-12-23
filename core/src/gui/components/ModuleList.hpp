#ifndef MODULELIST_HPP_
    #define MODULELIST_HPP_

    #include <string>
    #include <vector>
    #include "gui/components/Aliens.hpp"
    #include "IDisplayModule.hpp"
    #include "IModule.hpp"

class ModuleList {
    public:
        ModuleList(const std::string &title, const Position &position, Color::ColorID color,
            Aliens::Kind alien);
        void setModules(const std::vector<IModule *> &modules);
        void select(const IModule *module);
        void moveCursor(int offset);
        void next();
        bool click(const Position &position);
        IModule *getSelected() const;
        void draw(IDisplayModule &dsp, bool active, double time) const;
    private:
        std::size_t getFirstVisible() const;
        void drawModule(IDisplayModule &dsp, std::size_t index, bool active, double time) const;
        std::string title;
        Position position;
        Color::ColorID color;
        Aliens::Kind alien;
        std::vector<IModule *> modules;
        std::size_t cursor = 0;
        Aliens aliens;
};

#endif /* !MODULELIST_HPP_ */
