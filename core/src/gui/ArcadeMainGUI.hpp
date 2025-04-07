#ifndef ARCADEMAINGUI_HPP_
    #define ARCADEMAINGUI_HPP_

    #include "GUI.hpp"

class ArcadeMainGUI : public GUI {
public:
    ArcadeMainGUI();
    ~ArcadeMainGUI() = default;

    void run(IDisplayModule &dsp);
    void stop(IDisplayModule &dsp);
    std::vector<Listener *> &getGameListeners();
    const Plugin &getPlugin() const;
private:
    
};

#endif /* !ARCADEMAINGUI_HPP_ */
