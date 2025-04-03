#include <fstream>
#include <memory>
#include "../logger/Logger.hpp"
#include "IDisplayModule.hpp"
#include "IGameModule.hpp"
#include "../utils/FileUtils.hpp"
#include "ArcadeLoader.hpp"

bool ArcadeLoader::loadLibrary(const std::string &path)
{
    std::unique_ptr<Loadable> l = nullptr;
    IModule *mod = nullptr;

    if (!FileUtils::doesFileExist(path)) {
        LOG_ERR << "Could not load " << path << ": Path not found." << std::endl;
        return false;
    }
    l = std::make_unique<Loadable>(std::filesystem::path(path));
    if (!l->isOpen()) {
        LOG_ERR << "Could not load " << path << ": Not a shared library." << std::endl;
        return false;
    }
    mod = this->resolveModule(l.get());
    if (!mod) {
        LOG_ERR << "Could not load " << path << ": Unknown library." << std::endl;
        return false;
    }
    return this->addLibrary(l.get(), mod);
}

ArcadeLoader::~ArcadeLoader()
{
    for (Loadable *l : this->loadedLibraries)
        l->close();
    for (IModule *m : this->loadedModules)
        delete m;
}

IModule *ArcadeLoader::resolveModule(const Loadable *l) const
{
    IDisplayModule *(*graphics)() = (IDisplayModule *(*)()) l->resolve("getGraphics");
    if (graphics)
        return graphics();
    IGameModule *(*game)() = (IGameModule *(*)()) l->resolve("getGame");
    if (game)
        return game();
    return nullptr;
}

bool ArcadeLoader::addLibrary(Loadable *l, IModule *m)
{
    // this->loadedLibraries.push_back(l);
    //this->loadedModules.push_back(m);
    LOG << "Loaded library \"" << m->getPlugin().getName() << "\" by " << m->getPlugin().getAuthor() << "!" << std::endl;
    return true;
}
