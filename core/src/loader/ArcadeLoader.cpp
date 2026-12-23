#include <fstream>
#include <memory>
#include <set>
#include "logger/Logger.hpp"
#include "IDisplayModule.hpp"
#include "IGameModule.hpp"
#include "utils/FileUtils.hpp"
#include "loader/ArcadeLoader.hpp"

static bool isSameLibrary(const std::filesystem::path &a, const std::filesystem::path &b)
{
    std::error_code error;

    return std::filesystem::equivalent(a, b, error);
}

bool ArcadeLoader::loadFolder(const std::string &path)
{
    std::set<std::filesystem::path> files;
    bool result = true;

    if (!FileUtils::doesFolderExist(path)) {
        LOG << path << " does not exist, could not load any library." << std::endl;
        return false;
    }
    for (const auto &entry : std::filesystem::directory_iterator(path))
        files.insert(entry.path());
    for (const auto &file : files)
        result = this->loadLibrary(file.generic_string()) && result;
    return result;
}

bool ArcadeLoader::loadLibrary(const std::string &path)
{
    std::unique_ptr<Loadable> l = nullptr;
    IModule *mod = nullptr;

    if (hasLoaded(path))
        return true;
    if (!FileUtils::doesFileExist(path)) {
        LOG_ERR << "Could not load " << path << ": Path not found." << std::endl;
        return false;
    }
    l = std::make_unique<Loadable>(std::filesystem::path(path));
    if (!l->isOpen()) {
        LOG_ERR << "Could not load " << path << ": " << l->getError() << std::endl;
        return false;
    }
    mod = this->resolveModule(l.get());
    if (!mod) {
        LOG_ERR << "Could not load " << path << ": Unknown library." << std::endl;
        return false;
    }
    return this->addLibrary(l, mod);
}

bool ArcadeLoader::hasLoaded(const std::string &path)
{
    for (std::unique_ptr<Loadable> &l : this->loadedLibraries) {
        if (isSameLibrary(l->getPath(), path))
            return true;
    }
    return false;
}

IModule *ArcadeLoader::getModuleByLibraryPath(const std::string &path)
{
    for (std::size_t i = 0; i < this->loadedLibraries.size(); i++) {
        if (isSameLibrary(this->loadedLibraries[i]->getPath(), path))
            return this->loadedModules[i];
    }
    return nullptr;
}

bool ArcadeLoader::hasMinimum()
{
    return this->getGraphics().size() > 0 && this->getGames().size() > 0;
}

IModule *ArcadeLoader::getModuleByName(const std::string &name)
{
    for (IModule *m : this->loadedModules) {
        if (m->getPlugin().getName() == name)
            return m;
    }
    return nullptr;
}

std::vector<IModule *> ArcadeLoader::getGraphics()
{
    std::vector<IModule *> g;

    for (IModule *m : this->loadedModules) {
        IDisplayModule *dsp = dynamic_cast<IDisplayModule *>(m);
        if(dsp)
            g.push_back(dsp);
    }
    return g;
}

std::vector<IModule *> ArcadeLoader::getGames()
{
    std::vector<IModule *> g;

    for (IModule *m : this->loadedModules) {
        IGameModule *game = dynamic_cast<IGameModule *>(m);
        if(game)
            g.push_back(game);
    }
    return g;
}

ArcadeLoader::~ArcadeLoader()
{
    for (IModule *m : this->loadedModules)
        delete m;
    for (std::unique_ptr<Loadable> &l : this->loadedLibraries) {
        l->close();
        l.reset();
    }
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

bool ArcadeLoader::addLibrary(std::unique_ptr<Loadable> &l, IModule *m)
{
    this->loadedLibraries.push_back(std::move(l));
    this->loadedModules.push_back(m);
    LOG << "Loaded library \"" << m->getPlugin().getName() << "\" by " << m->getPlugin().getAuthor() << "!" << std::endl;
    return true;
}
