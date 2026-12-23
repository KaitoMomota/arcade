#include <iostream>
#include <memory>
#include <thread>
#include "logger/Logger.hpp"
#include "ArcadeCore.hpp"

#define FRAME_DELAY_MS 10

void handle_events(ArcadeCore &core, IGameModule *game, GUI *gui)
{
    std::queue<IEvent *> events = core.getDisplay()->pollEvents();

    while (!events.empty()) {
        std::unique_ptr<IEvent> event(events.front());

        events.pop();
        if (game)
            game->getEventManager().emit(*event);
        gui->getEventManager().emit(*event);
    }
}

void arcade_play(ArcadeCore &core, IGameModule *game, GUI *gui)
{
    handle_events(core, game, gui);
    if (!core.isRunning())
        return;
    core.getDisplay()->clear();
    if (game)
        game->run(*core.getDisplay());
    else
        gui->run(*core.getDisplay());
    core.getDisplay()->display();
}

int arcade_loop(ArcadeCore &ac)
{
    ArcadeMainGUI *mainGui = ac.getMainGUI();

    if (!ac.getDisplay()) {
        LOG_ERR << LAUNCH_TIME_GRAPHICAL_LIBRARY_IS_GAME << std::endl;
        return 1;
    }
    ac.loadSaves();
    while (ac.isRunning()) {
        if (!ac.canPlay() || mainGui->isVisible())
            arcade_play(ac, nullptr, mainGui);
        else
            arcade_play(ac, ac.getGame(), mainGui);
        std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_DELAY_MS));
    }
    return 0;
}

int main(int argc, char **argv)
{
    ArcadeCore ac;

    if (argc == 1 || argc > 2) {
        LOG_ERR << (argc == 1 ? NO_ARGS : TOO_MUCH_ARGS) << std::endl;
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
