#include "CacheManager.hpp"

template <typename TSprite, typename TFont>
CacheManager<TSprite, TFont>::~CacheManager()
{
    for (const auto& [key, font] : this->_fontCache)
        this->deleteFont(font);
    for (const auto& [key, sprite] : this->_spriteCache)
        this->deleteSprite(sprite);
}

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
TFont &CacheManager<TSprite, TFont>::cacheFont(const std::string &fontPath)
{
    TFont font;

    if (this->_fontCache.contains(fontPath))
        return this->_fontCache[fontPath];
    font = this->createFont(fontPath);
    this->_fontCache[fontPath] = font;
    return font;
}
