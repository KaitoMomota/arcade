#ifndef ARCADEMAINGUI_HPP_
    #define ARCADEMAINGUI_HPP_

    #include "GUI.hpp"
    #include "components/ModuleSelectionButton.hpp"
    #include "components/UsernameInput.hpp"
    #include "../loader/ArcadeLoader.hpp"

    #define INJECT_KEY ArcadeKey::RETURN
    #define GUI_MENU_KEY ArcadeKey::ESCAPE

class ArcadeCore;

class ArcadeMainGUI : public GUI {
public:
    enum CursorDirection {LEFT=0, RIGHT=1};
    std::size_t graphicalCursor = 0;
    std::size_t gameCursor = 0;
    enum CursorDirection direction = ArcadeMainGUI::CursorDirection::LEFT;
    ArcadeMainGUI(ArcadeCore *core);
    ~ArcadeMainGUI() = default;
    void init();
    void run(IDisplayModule &dsp);
    std::pair<std::size_t, std::size_t> getGridSize();
    std::map<Color::ColorID, Color::color_t> getColorPalette();
    std::vector<Listener *> &getGameListeners();
    const Plugin &getPlugin() const;
    void update() const;
    void setBestScore(int) {}
    int getGameCount() const;
    int getGraphicalCount() const;
    int getScore() const;
    std::vector<ModuleSelectionButton> &getGraphicalButtons();
    std::vector<ModuleSelectionButton> &getGameButtons();
    std::vector<UsernameInput> &getTextInputs();
    void inject();
    void destroy();
    void restartGame();
    void jumpNextGraphicalModule();
    void jumpNextGameModule();
private:
    void createButtons();
    void createInputTextBoxes();
    void drawBackground(IDisplayModule &dsp);
    std::vector<UsernameInput> inputs;
    ArcadeCore *core = nullptr;
    std::vector<ModuleSelectionButton> graphicals;
    std::vector<ModuleSelectionButton> games;
    Plugin pl = Plugin("ArcadeMainGUI", "b1.0", "KaitoMomota", "");
    std::map<Color::ColorID, Color::color_t> colorPalette = {
        {Color::ColorID::BACKGROUND, {64, 2, 108, 255}},
        {Color::ColorID::WHITE, {250, 250, 250, 255}},
        {Color::ColorID::PURPLE, {64, 2, 108, 255}},
        {Color::ColorID::BLACK, {35, 43, 43, 255}},
        {Color::ColorID::RED, {107, 0, 0, 255}}
    };
    std::vector<Listener *> l;
};

#endif /* !ARCADEMAINGUI_HPP_ */
