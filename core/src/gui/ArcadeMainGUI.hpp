#ifndef ARCADEMAINGUI_HPP_
    #define ARCADEMAINGUI_HPP_

    #include "GUI.hpp"
    #include "components/ModuleSelectionButton.hpp"
    #include "../loader/ArcadeLoader.hpp"

class ArcadeCore;

class ArcadeMainGUI : public GUI {
public:
    ArcadeMainGUI(ArcadeCore *core);
    ~ArcadeMainGUI() = default;
    void init();
    void run(IDisplayModule &dsp);
    std::pair<std::size_t, std::size_t> getGridSize();
    std::map<Color::ColorID, Color::color_t> getColorPalette();
    std::vector<Listener *> &getGameListeners();
    const Plugin &getPlugin() const;
    int getScore() const;
private:
    ArcadeCore *core = nullptr;
    void createButtons();
    std::vector<ModuleSelectionButton> graphicals;
    std::vector<ModuleSelectionButton> games;
    Plugin pl = Plugin("ArcadeMainGUI", "b1.0", "KaitoMomota", "");
    std::map<Color::ColorID, Color::color_t> colorPalette = {
        {Color::ColorID::BACKGROUND, {0, 0, 0, 255}},
        {Color::ColorID::WHITE, {250, 250, 250, 255}},
        {Color::ColorID::PURPLE, {64, 2, 108, 255}},
        {Color::ColorID::RED, {107, 0, 0, 255}}
    };
    std::vector<Listener *> l;
};

#endif /* !ARCADEMAINGUI_HPP_ */
