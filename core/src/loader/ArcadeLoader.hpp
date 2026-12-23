#ifndef ARCADELOADER_HPP_
    #define ARCADELOADER_HPP_

    #include "loader/Loadable.hpp"
    #include "IModule.hpp"
    #include <vector>

class ArcadeLoader {
    public:
        bool loadFolder(const std::string &path);
        bool loadLibrary(const std::string &path);
        bool hasLoaded(const std::string &path);
        bool hasMinimum();
        IModule *getModuleByName(const std::string &name);
        IModule *getModuleByLibraryPath(const std::string &path);
        std::vector<IModule *> getGraphics();
        std::vector<IModule *> getGames();
        ~ArcadeLoader();
    private:
        IModule *resolveModule(const Loadable *l) const;
        bool addLibrary(std::unique_ptr<Loadable> &l, IModule *);
        std::vector<std::unique_ptr<Loadable>> loadedLibraries;
        std::vector<IModule *> loadedModules;
};

#endif /* !ARCADELOADER_HPP_ */
