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
    Rectangle rs;

    rs.getTransform().getPosition().setPosition(0, 0);
    rs.getTransform().getSize().setX(10);
    rs.getTransform().getSize().setY(8);
    rs.setColor(Color::ColorID::PURPLE);
    dsp.draw(rs);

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

void ArcadeMainGUI::createButtons()
{
    Position p(0, 0);
    Size s(10, 8);

    this->graphicals.clear();
    this->games.clear();
    for (IModule *m : this->core->getLoader().getGraphics()) {
        this->graphicals.push_back(ModuleSelectionButton(m, p, s, Color::ColorID::RED));
        p += Position(0, 10);
    }
    p = Position(60, 0);
    for (IModule *m : this->core->getLoader().getGames()) {
        this->games.push_back(ModuleSelectionButton(m, p, s, Color::ColorID::PURPLE));
        p += Position(0, 10);
    }
}
