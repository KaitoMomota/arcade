#include <iostream>
#include "logger/Logger.hpp"
#include "ArcadeCore.hpp"

void arcade_select_menu()
{
    return;
}

void arcade_play(EventManager &m, IGameModule *game, IDisplayModule *dsp, GUI *gui)
{
    m.pollEvents(dsp);
    m.transmitEvents(gui, game);
    dsp->clear();
    game->run(*dsp);
    dsp->display();
}

int main(void)
{
    ArcadeCore ac;
    ArcadeMainGUI *mainGui = ac.getMainGUI();

    ac.getLoader().loadFolder(LIBRARY_FOLDER);
    if (!ac.getLoader().hasMinimum()) {
        LOG_ERR << "Loader could not load the required minimum libraries "
        "to start, needed one game library and one display library. Aborting.." << std::endl;
        return 1;
    }
    // TO REMOVE:
    ac.inject(mainGui, (IDisplayModule *) ac.getLoader().getGraphics()[0]);
    while (true) {
        if (!ac.canPlay() || mainGui->isVisible())
            arcade_play(ac.getEventManager(), mainGui, ac.getDisplay(), mainGui);
        else
            arcade_play(ac.getEventManager(), ac.getGame(), ac.getDisplay(), mainGui);
    }
    return 0;
}
