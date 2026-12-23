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

IModule *get_start_library(ArcadeLoader &loader, const char *path)
{
    IModule *library = nullptr;
    std::vector<IModule *> graphics;

    if (path)
        return loader.loadLibrary(path) ? loader.getModuleByLibraryPath(path) : nullptr;
    library = loader.getModuleByLibraryPath(DEFAULT_LIBRARY);
    graphics = loader.getGraphics();
    if (!library && !graphics.empty())
        library = graphics.front();
    return library;
}

int main(int argc, char **argv)
{
    ArcadeCore ac;
    IModule *library = nullptr;

    if (argc > 2) {
        LOG_ERR << TOO_MUCH_ARGS << std::endl;
        return 1;
    }
    ac.getLoader().loadFolder(LIBRARY_FOLDER);
    library = get_start_library(ac.getLoader(), argv[1]);
    if (!library) {
        LOG_ERR << (argc == 2 ? BAD_LAUNCH_TIME_GRAPHICAL_LIBRARY : NO_LIBRARY) << std::endl;
        return 1;
    }
    LOG << FOUND_LAUNCH_TIME_LIBRARY << " \"" << library->getPlugin().getName() << "\"." << std::endl;
    if (!ac.getLoader().hasMinimum()) {
        LOG_ERR << COULD_NOT_LOAD_MINIMUM << std::endl;
        return 1;
    }
    ac.inject(ac.getMainGUI(), dynamic_cast<IDisplayModule *>(library));
    return arcade_loop(ac);
}
