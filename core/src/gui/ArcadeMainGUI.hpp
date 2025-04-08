#ifndef ARCADEMAINGUI_HPP_
    #define ARCADEMAINGUI_HPP_

    #include "GUI.hpp"
    #include "../loader/ArcadeLoader.hpp"

class ArcadeCore;

class ArcadeMainGUI : public GUI {
public:
    ArcadeMainGUI(ArcadeCore *core);
    ~ArcadeMainGUI() = default;

    void run(IDisplayModule &dsp);
    std::vector<Listener *> &getGameListeners();
    const Plugin &getPlugin() const;
    int getScore();
private:
    ArcadeCore *core = nullptr;
    Plugin pl = Plugin("ArcadeMainGUI", "b1.0", "KaitoMomota", "");
    std::vector<Listener *> l;
};

#endif /* !ARCADEMAINGUI_HPP_ */
