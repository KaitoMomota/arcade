#ifndef ARCADELOADER_HPP_
    #define ARCADELOADER_HPP_

    #include "Loadable.hpp"
    #include "IModule.hpp"
    #include <vector>

class ArcadeLoader {
    public:
        bool loadLibrary(const std::string &path);
        IModule *getModuleByName(const std::string &name);
        IModule *getGraphics();
        IModule *getGames();
        ~ArcadeLoader();
    private:
        IModule *resolveModule(const Loadable *l) const;
        bool addLibrary(Loadable *l, IModule *);
        std::vector<Loadable *> loadedLibraries;
        std::vector<IModule *> loadedModules;
};

#endif /* !ARCADELOADER_HPP_ */
