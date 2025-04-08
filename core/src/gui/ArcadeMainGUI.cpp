#include "ArcadeMainGUI.hpp"
#include "../ArcadeCore.hpp"
#include "events/ArcadeButtonListener.hpp"

ArcadeMainGUI::ArcadeMainGUI(ArcadeCore *core)
{
    this->core = core;
    this->l.push_back(new ArcadeButtonListener());
}

void ArcadeMainGUI::run(IDisplayModule &dsp)
{
    return;
}

std::vector<Listener *> &ArcadeMainGUI::getGameListeners()
{
    return l;
}

const Plugin &ArcadeMainGUI::getPlugin() const
{
    return pl;
}

int ArcadeMainGUI::getScore()
{
    return 0;
}
