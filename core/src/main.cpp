#include <iostream>
#include "logger/Logger.hpp"
#include "ArcadeCore.hpp"

void arcade_select_menu()
{
    return;
}

void arcade_play(ArcadeCore &core, IGameModule *game, IDisplayModule *dsp, GUI *gui)
{
    core.getEventManager().pollEvents(dsp);
    core.getEventManager().transmitEvents(gui, game);
    dsp->clear();
    if (game)
        game->run(*dsp);
    else
        gui->run(*dsp);
    dsp->display();
    if (core.getDisplay() != dsp)
        dsp->destroy();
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
    ac.inject(mainGui, (IDisplayModule *) ac.getLoader().getGraphics()[1]);
    while (true) {
        if (!ac.canPlay() || mainGui->isVisible())
            arcade_play(ac, nullptr, ac.getDisplay(), mainGui);
        else if (ac.getGame())
            arcade_play(ac, ac.getGame(), ac.getDisplay(), mainGui);
    }
    return 0;
}
