#ifndef SDLCACHE_HPP_
    #define SDLCACHE_HPP_

    #include <map>
    #include "Objects.hpp"
    #include <SDL2/SDL_image.h>
    #include <SDL2/SDL_ttf.h>

class SDLCache {
public:
    SDLCache() = default;

    ~SDLCache() {};

    SDL_Texture *cacheSprite(const Sprite &sp, SDL_Renderer *renderer) {
        SDL_Texture *sprite;
        std::string assetPath = sp.getAssetPath();
    
        if (this->_spriteCache.contains(assetPath))
            return this->_spriteCache[assetPath];
        sprite = this->createSprite(sp, renderer);
        this->_spriteCache[assetPath] = sprite;
        return sprite;
    }

    TTF_Font *cacheFont(const Text &f, SDL_Renderer *renderer) {
        TTF_Font *font;
        std::string fontPath = f.getFontPath();
    
        if (this->_fontCache.contains(fontPath))
            return this->_fontCache[fontPath];
        font = this->createFont(f, renderer);
        this->_fontCache[fontPath] = font;
        return font;
    }

    SDL_Texture *createSprite(const Sprite &sp, SDL_Renderer *renderer);
    TTF_Font *createFont(const Text &f, SDL_Renderer *renderer);

    void reset();
private:
    std::map<std::string, SDL_Texture *> _spriteCache;
    std::map<std::string, TTF_Font *> _fontCache;
};

#endif /* !SDLCACHE_HPP_ */
