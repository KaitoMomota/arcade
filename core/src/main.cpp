#include <iostream>
#include "logger/Logger.hpp"
#include "ArcadeCore.hpp"

void arcade_select_menu()
{
    return;
}

void arcade_play(EventManager &m, IGameModule *game, IDisplayModule *dsp)
{
    m.pollEvents(dsp);
    m.transmitEvents(nullptr, game);
    dsp->clear();
    game->run(*dsp);
    dsp->display();
}

int main(void)
{
    ArcadeCore ac;

    ac.getLoader().loadFolder(LIBRARY_FOLDER);
    if (!ac.getLoader().hasMinimum()) {
        LOG_ERR << "Loader could not load the required minimum libraries "
        "to start, needed one game library and one display library. Aborting.." << std::endl;
        return 1;
    }
    // TO REMOVE:
    ac.inject((IGameModule *) ac.getLoader().getGames()[0], (IDisplayModule *) ac.getLoader().getGraphics()[0]);
    while (true) {
        if (!ac.canPlay())
            arcade_select_menu();
        else
            arcade_play(ac.getEventManager(), ac.getGame(), ac.getDisplay());
    }
    return 0;
}
