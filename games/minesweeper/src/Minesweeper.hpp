#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "Color.hpp"
#include "IGameModule.hpp"
#include "IModule.hpp"
#include "MinesweeperGame.hpp"
#include "MinesweeperListener.hpp"

typedef std::pair<std::size_t, std::size_t> gridSize_t;
typedef std::map<Color::ColorID, Color::color_t> colorPalette_t;

class Minesweeper : public IGameModule {
public:
    Minesweeper();

    void init();
    void run(IDisplayModule &dsp);
    std::pair<std::size_t, std::size_t> getGridSize() { return _gridSize; }
    std::map<Color::ColorID, Color::color_t> getColorPalette()  { return _palette; };
    std::vector<Listener *> &getGameListeners() { return _listeners; }
    int getScore() const;
    void setBestScore(int score);
    const Plugin &getPlugin() const { return pl; }

    void manageLeftClick(std::size_t x, std::size_t y);
    void manageRightClick(std::size_t x, std::size_t y);
private:
    Plugin pl = Plugin("Minesweeper", "0.0.1", "Mani Gillier", "");
    gridSize_t _gridSize = {20, 24};
    colorPalette_t _palette = {
        {Color::BACKGROUND, {0, 0, 0, 255}},
        {Color::WHITE, {255, 255, 255, 255}},
        {Color::YELLOW, {255, 255, 0, 255}},
        {Color::ORANGE, {255, 100, 20, 255}},
        {Color::PURPLE, {255, 0, 255, 255}},
        {Color::GREEN, {0, 255, 0, 255}},
        {Color::RED, {255, 0, 0, 255}},
    };
    std::vector<Listener *> _listeners = {};

    MinesweeperGame game;
    MinesweeperRestartListener restartListener;
};

#endif /* MINESWEEPER_HPP_ */
