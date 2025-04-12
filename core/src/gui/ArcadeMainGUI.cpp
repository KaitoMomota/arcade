#include <fstream>
#include <iostream>
#include "../ArcadeCore.hpp"
#include "ArcadeMainGUI.hpp"
#include "../logger/Logger.hpp"
#include "components/ModuleSelectionButton.hpp"
#include "events/MainGUICursorListener.hpp"
#include "events/MainGUIDirectionListener.hpp"
#include "events/MainGUIInjectListener.hpp"
#include "events/MainGUIVisibilityListener.hpp"
#include "events/WindowCloseCoreListener.hpp"
#include "events/CoreRestartGameListener.hpp"
#include "events/CoreHotswitchListener.hpp"

ArcadeMainGUI::ArcadeMainGUI(ArcadeCore *core)
{
    this->core = core;
    this->l.push_back(new MainGUICursorListener());
    this->l.push_back(new MainGUIDirectionListener());
    this->l.push_back(new MainGUIInjectListener());
    this->l.push_back(new MainGUIVisibilityListener());
    this->l.push_back(new WindowCloseCoreListener());
    this->l.push_back(new CoreRestartGameListener());
    this->l.push_back(new CoreHotswitchListener());
}

#include "GuiAssets.hpp"

static void initAsset(const Asset &asset)
{
    std::filesystem::create_directories(asset.path.parent_path());
    std::ofstream _stream(asset.path);

    if (!_stream.is_open())
        return;
    _stream.write((char *) asset.data, asset.len);
}

static void initAssets(void)
{
    for (std::size_t i = 0; i < _assetCount; i++)
        initAsset(_assets[i]);
}

void ArcadeMainGUI::init()
{
    initAssets();
    this->createButtons();
    this->setVisible(true);
    if (!this->graphicals.empty())
        graphicals[0].setColor(Color::RED);
    if (!this->games.empty())
        games[0].setColor(Color::RED);
}

void ArcadeMainGUI::run(IDisplayModule &dsp)
{
    this->drawBackground(dsp);
    for (ModuleSelectionButton &btn : this->graphicals)
        btn.draw(dsp);
    for (ModuleSelectionButton &btn : this->games)
        btn.draw(dsp);
}

std::pair<std::size_t, std::size_t> ArcadeMainGUI::getGridSize()
{
    return std::pair<std::size_t, std::size_t>(70, 30);
}

std::map<Color::ColorID, Color::color_t> ArcadeMainGUI::getColorPalette()
{
    return this->colorPalette;
}

std::vector<Listener *> &ArcadeMainGUI::getGameListeners()
{
    return l;
}

const Plugin &ArcadeMainGUI::getPlugin() const
{
    return pl;
}

void ArcadeMainGUI::update() const
{
    this->core->updateDisplay();
}

int ArcadeMainGUI::getScore() const
{
    return 0;
}

std::vector<ModuleSelectionButton> &ArcadeMainGUI::getGraphicalButtons()
{
    return this->graphicals;
}

std::vector<ModuleSelectionButton> &ArcadeMainGUI::getGameButtons()
{
    return this->games;
}

void ArcadeMainGUI::drawBackground(IDisplayModule &dsp)
{
    Rectangle r;
    std::pair<std::size_t, std::size_t> _gridSize = this->getGridSize();

    r.setColor(Color::ColorID::WHITE);
    r.getTransform().getSize().setPosition(_gridSize.first, _gridSize.second);
    dsp.draw(r);
}

void ArcadeMainGUI::inject()
{
    std::vector<IModule *> games = core->getLoader().getGames();
    std::vector<IModule *> graphics = core->getLoader().getGraphics();

    this->setVisible(false);
    core->inject((IGameModule *) games[gameCursor], (IDisplayModule *) graphics[graphicalCursor]);
    LOG << "Switching to (Game: " << games[gameCursor]->getPlugin().getName() << ", Graphics: " <<
        graphics[graphicalCursor]->getPlugin().getName() << ")." << std::endl;
}

void ArcadeMainGUI::destroy()
{
    if (core->getDisplay())
        core->getDisplay()->destroy();
    if (core->getGame())
        core->saveGame();
}

void ArcadeMainGUI::restartGame()
{
    if (core->getGame())
        core->getGame()->init();
}

void ArcadeMainGUI::jumpNextGraphicalModule()
{
    std::vector<ModuleSelectionButton> &btns = this->getGraphicalButtons();
    if (btns.size() < 1)
        return;
    this->graphicalCursor = graphicalCursor + 1 >= btns.size() ? 0 : graphicalCursor + 1;
    this->inject();
}

void ArcadeMainGUI::jumpNextGameModule()
{
    std::vector<ModuleSelectionButton> &btns = this->getGameButtons();
    if (btns.size() < 1)
        return;
    this->gameCursor = gameCursor + 1 >= btns.size() ? 0 : gameCursor + 1;
    this->inject();
}

void ArcadeMainGUI::createButtons()
{
    Position p(10, 5);
    Size s(20, 3);
    int graphicalCount = 0;
    int gameCount = 0;

    this->graphicals.clear();
    this->games.clear();
    for (IModule *m : this->core->getLoader().getGraphics()) {
        this->graphicals.push_back(ModuleSelectionButton(m, p, s,
            Color::ColorID::PURPLE, graphicalCount));
        p += Position(0, 5);
        graphicalCount++;
    }
    p = Position(40, 5);
    for (IModule *m : this->core->getLoader().getGames()) {
        this->games.push_back(ModuleSelectionButton(m, p, s,
            Color::ColorID::PURPLE, gameCount));
        p += Position(0, 5);
        gameCount++;
    }
}
