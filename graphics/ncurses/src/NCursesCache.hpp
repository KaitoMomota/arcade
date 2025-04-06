#ifndef NCURSES_CACHE_HPP_
#define NCURSES_CACHE_HPP_

#include "CacheManager.hpp"
#include "Objects.hpp"
#include <vector>

class NCursesCacheManager
    : public CacheManager<std::vector<std::string>, void *> {
protected:
    std::vector<std::string> createSprite(const Sprite &sprite);
    void deleteSprite(std::vector<std::string> sprite) { (void) sprite; }
    // Does nothing
    void *createFont(const Text &f) { (void) f; return nullptr; }
    // does nothing
    void deleteFont(void *font) { (void) font; }
};

#endif /* NCURSES_CACHE_HPP_ */
