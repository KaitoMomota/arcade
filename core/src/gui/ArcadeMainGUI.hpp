#ifndef ARCADEMAINGUI_HPP_
    #define ARCADEMAINGUI_HPP_

    #include <chrono>
    #include "GUI.hpp"
    #include "gui/components/Aliens.hpp"
    #include "gui/components/Logo.hpp"
    #include "gui/components/ModuleList.hpp"
    #include "gui/components/Starfield.hpp"
    #include "gui/components/UsernameInput.hpp"
    #include "loader/ArcadeLoader.hpp"

    #define INJECT_KEY ArcadeKey::RETURN
    #define GUI_MENU_KEY ArcadeKey::ESCAPE
    #define QUIT_KEY ArcadeKey::F12

class ArcadeCore;

class ArcadeMainGUI : public GUI {
public:
    enum CursorDirection {LEFT=0, RIGHT=1};
    ArcadeMainGUI(ArcadeCore *core);
    ~ArcadeMainGUI() = default;
    void init();
    void run(IDisplayModule &dsp);
    std::pair<std::size_t, std::size_t> getGridSize();
    std::map<Color::ColorID, Color::color_t> getColorPalette();
    const Plugin &getPlugin() const;
    void update() const;
    void setBestScore(int) {}
    int getScore() const;
    void inject();
    void destroy();
    void restartGame();
    void jumpNextGraphicalModule();
    void jumpNextGameModule();
private:
    void onKeyPressed(ArcadeKey key);
    void onMenuKey(ArcadeKey key);
    void onGameKey(ArcadeKey key);
    void onClick(const Position &position);
    void open();
    ModuleList &getActiveList();
    void drawBackground(IDisplayModule &dsp);
    void drawHeader(IDisplayModule &dsp, double time);
    void drawArrow(IDisplayModule &dsp, double time);
    void drawFooter(IDisplayModule &dsp, double time);
    ArcadeCore *core = nullptr;
    ModuleList games;
    ModuleList graphicals;
    UsernameInput username;
    Starfield stars;
    Logo logo;
    Aliens aliens;
    CursorDirection direction = CursorDirection::LEFT;
    std::chrono::steady_clock::time_point openedAt;
    Plugin pl = Plugin("ArcadeMainGUI", "b1.0", "KaitoMomota", "");
};

#endif /* !ARCADEMAINGUI_HPP_ */
