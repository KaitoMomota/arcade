#include "NCursesCache.hpp"
#include "Objects.hpp"
#include <fstream>
#include <iostream>
#include <ncurses.h>

std::vector<std::string> NCursesCacheManager::createSprite(const Sprite &sprite)
{
    std::ifstream file = std::ifstream(sprite.getAssetPath() + ".txt");
    std::vector<std::string> result = {};
    std::string buf = "";

    if (!file.is_open())
        return {"!"};
    while (!getline(file, buf).eof()) {
        result.push_back(buf);
        buf.clear();
    }
    return result;
}
