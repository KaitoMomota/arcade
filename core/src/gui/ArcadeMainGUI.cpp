#include <iostream>
#include "ArcadeMainGUI.hpp"
#include "../ArcadeCore.hpp"
#include "events/ArcadeButtonListener.hpp"
#include "components/ModuleSelectionButton.hpp"

ArcadeMainGUI::ArcadeMainGUI(ArcadeCore *core)
{
    this->core = core;
    this->l.push_back(new ArcadeButtonListener());
}

void ArcadeMainGUI::init()
{
    this->createButtons();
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

    core->inject((IGameModule *) games[gameCursor], (IDisplayModule *) graphics[graphicalCursor]);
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
    if (graphicalCount > 0)
        graphicals[0].setColor(Color::RED);
    if (gameCount > 0)
        games[0].setColor(Color::RED);
}
