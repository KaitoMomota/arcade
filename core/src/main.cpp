#include <iostream>
#include "logger/Logger.hpp"
#include "ArcadeCore.hpp"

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

int arcade_loop(ArcadeCore &ac)
{
    ArcadeMainGUI *mainGui = ac.getMainGUI();

    if (!ac.getDisplay()) {
        LOG_ERR << LAUNCH_TIME_GRAPHICAL_LIBRARY_IS_GAME << std::endl;
        return 1;
    }
    while (true) {
        if (!ac.canPlay() || mainGui->isVisible())
            arcade_play(ac, nullptr, ac.getDisplay(), mainGui);
        else if (ac.getGame())
            arcade_play(ac, ac.getGame(), ac.getDisplay(), mainGui);
    }
    return 0;
}

int main(int argc, char **argv)
{
    ArcadeCore ac;

    if (argc == 1) {
        LOG_ERR << NO_ARGS << std::endl;
        return 1;
    }
    ac.getLoader().loadFolder(LIBRARY_FOLDER);
    if (!ac.getLoader().loadLibrary(argv[1])) {
        LOG_ERR << BAD_LAUNCH_TIME_GRAPHICAL_LIBRARY << std::endl;
        return 1;
    }
    LOG << FOUND_LAUNCH_TIME_LIBRARY << " \"" << argv[1] << "\"." << std::endl;
    if (!ac.getLoader().hasMinimum()) {
        LOG_ERR << COULD_NOT_LOAD_MINIMUM << std::endl;
        return 1;
    }
    ac.inject(ac.getMainGUI(), dynamic_cast<IDisplayModule *>
        (ac.getLoader().getModuleByLibraryPath(argv[1])));
    return arcade_loop(ac);
}
