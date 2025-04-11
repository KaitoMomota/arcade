#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "Color.hpp"
#include "IGameModule.hpp"
#include "IModule.hpp"
#include "MinesweeperGame.hpp"
#include "MinesweeperListener.hpp"
#include <filesystem>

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

struct Asset {
    std::filesystem::path path;
    unsigned char *data;
    unsigned int len;
};

#include "../assets/0_png.h"
#include "../assets/0_txt.h"
#include "../assets/1_png.h"
#include "../assets/1_txt.h"
#include "../assets/2_png.h"
#include "../assets/2_txt.h"
#include "../assets/3_png.h"
#include "../assets/3_txt.h"
#include "../assets/4_png.h"
#include "../assets/4_txt.h"
#include "../assets/5_png.h"
#include "../assets/5_txt.h"
#include "../assets/6_png.h"
#include "../assets/6_txt.h"
#include "../assets/7_png.h"
#include "../assets/7_txt.h"
#include "../assets/8_png.h"
#include "../assets/8_txt.h"
#include "../assets/hidden_png.h"
#include "../assets/hidden_txt.h"
#include "../assets/exploded_png.h"
#include "../assets/exploded_txt.h"
#include "../assets/flag_png.h"
#include "../assets/flag_txt.h"

#include "../assets/minecraft_ttf.h"

static const Asset _assets[] = {
    {"assets/minesweeper/0.png", assets_minesweeper_0_png,
     assets_minesweeper_0_png_len},
    {"assets/minesweeper/0.txt", assets_minesweeper_0_txt,
     assets_minesweeper_0_txt_len},
    {"assets/minesweeper/1.png", assets_minesweeper_1_png,
     assets_minesweeper_1_png_len},
    {"assets/minesweeper/1.txt", assets_minesweeper_1_txt,
     assets_minesweeper_1_txt_len},
    {"assets/minesweeper/2.png", assets_minesweeper_2_png,
     assets_minesweeper_2_png_len},
    {"assets/minesweeper/2.txt", assets_minesweeper_2_txt,
     assets_minesweeper_2_txt_len},
    {"assets/minesweeper/3.png", assets_minesweeper_3_png,
     assets_minesweeper_3_png_len},
    {"assets/minesweeper/3.txt", assets_minesweeper_3_txt,
     assets_minesweeper_3_txt_len},
    {"assets/minesweeper/4.png", assets_minesweeper_4_png,
     assets_minesweeper_4_png_len},
    {"assets/minesweeper/4.txt", assets_minesweeper_4_txt,
     assets_minesweeper_4_txt_len},
    {"assets/minesweeper/5.png", assets_minesweeper_5_png,
     assets_minesweeper_5_png_len},
    {"assets/minesweeper/5.txt", assets_minesweeper_5_txt,
     assets_minesweeper_5_txt_len},
    {"assets/minesweeper/6.png", assets_minesweeper_6_png,
     assets_minesweeper_6_png_len},
    {"assets/minesweeper/6.txt", assets_minesweeper_6_txt,
     assets_minesweeper_6_txt_len},
    {"assets/minesweeper/7.png", assets_minesweeper_7_png,
     assets_minesweeper_7_png_len},
    {"assets/minesweeper/7.txt", assets_minesweeper_7_txt,
     assets_minesweeper_7_txt_len},
    {"assets/minesweeper/8.png", assets_minesweeper_8_png,
     assets_minesweeper_8_png_len},
    {"assets/minesweeper/8.txt", assets_minesweeper_8_txt,
     assets_minesweeper_8_txt_len},
    {"assets/minesweeper/hidden.png", assets_minesweeper_hidden_png,
     assets_minesweeper_hidden_png_len},
    {"assets/minesweeper/hidden.txt", assets_minesweeper_hidden_txt,
     assets_minesweeper_hidden_txt_len},
    {"assets/minesweeper/exploded.png", assets_minesweeper_exploded_png,
     assets_minesweeper_exploded_png_len},
    {"assets/minesweeper/exploded.txt", assets_minesweeper_exploded_txt,
     assets_minesweeper_exploded_txt_len},
    {"assets/minesweeper/flag.png", assets_minesweeper_flag_png,
     assets_minesweeper_flag_png_len},
    {"assets/minesweeper/flag.txt", assets_minesweeper_flag_txt,
     assets_minesweeper_flag_txt_len},
    {"assets/minecraft.ttf", assets_minecraft_ttf, assets_minecraft_ttf_len}
};
static const std::size_t _assetCount = sizeof(_assets) / sizeof(_assets[0]);

#endif /* MINESWEEPER_HPP_ */
