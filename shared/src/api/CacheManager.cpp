#include "CacheManager.hpp"

template <typename TSprite, typename TFont>
TSprite &CacheManager<TSprite, TFont>::cacheSprite(const std::string &assetPath)
{
    TSprite sprite;

    if (this->_spriteCache.contains(assetPath))
        return this->_spriteCache[assetPath];
    sprite = this->createSprite(assetPath);
    this->_spriteCache[assetPath] = sprite;
    return sprite;

}

template <typename TSprite, typename TFont>
TFont CacheManager<TSprite, TFont>::createFont(const std::string &fontPath)
{
    TFont font;

    if (this->_fontCache.contains(fontPath))
        return this->_fontCache[fontPath];
    font = this->createFont(fontPath);
    this->_fontCache[fontPath] = font;
    return font;
}
