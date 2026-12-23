#include "Minesweeper.hpp"
#include "IDisplayModule.hpp"
#include "MinesweeperGame.hpp"
#include "MinesweeperAssets.hpp"
#include <filesystem>
#include <fstream>

Minesweeper::Minesweeper()
{
    init();
    events.on<MouseButtonPressedEvent>([this](const MouseButtonPressedEvent &event) {
        const Position &pos = event.getPosition();

        if (event.getButton() == ArcadeMouseButton::MOUSE1)
            this->manageLeftClick(pos.getX(), pos.getY());
        else
            this->manageRightClick(pos.getX(), pos.getY());
    });
}

void Minesweeper::init()
{
    game = MinesweeperGame(20, 20, 100);
}

void Minesweeper::run(IDisplayModule &dsp)
{
    game.draw(dsp);
}

int Minesweeper::getScore() const
{
    return game.getScore();
}

void Minesweeper::setBestScore(int score) { (void)score; }

void Minesweeper::manageLeftClick(std::size_t x, std::size_t y)
{
    game.manageLeftClick(x, y);
}

void Minesweeper::manageRightClick(std::size_t x, std::size_t y)
{
    game.manageRightClick(x, y);
}

static void initAsset(const Asset &asset)
{
    std::filesystem::create_directories(asset.path.parent_path());
    std::ofstream _stream(asset.path, std::ios::binary);

    if (!_stream.is_open())
        return;
    _stream.write((char *) asset.data, asset.len);
}

static void initAssets(void)
{
    for (std::size_t i = 0; i < _assetCount; i++)
        initAsset(_assets[i]);
}

extern "C" IGameModule *getGame()
{
    initAssets();
    return new Minesweeper();
}
