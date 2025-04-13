#include "SDLCache.hpp"

SDL_Texture *SDLCache::createSprite(const Sprite &sp, SDL_Renderer *renderer)
{
    return IMG_LoadTexture(renderer, (sp.getAssetPath() + ".png").c_str());
}

TTF_Font *SDLCache::createFont(const Text &f, SDL_Renderer *renderer)
{
    (void) renderer;

    return TTF_OpenFont(f.getFontPath().c_str(), f.getTransform().getSize().getY());
}

void SDLCache::reset()
{
    for (auto &sprite : this->_spriteCache)
        SDL_DestroyTexture(sprite.second);
    for (auto &font : this->_fontCache)
        if (font.second)
            TTF_CloseFont(font.second);
    this->_spriteCache.clear();
    this->_fontCache.clear();
}
