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
TSprite CacheManager<TSprite, TFont>::cacheSprite(const Sprite &sp)
{
    TSprite sprite;
    std::string assetPath = sp.getAssetPath();

    if (this->_spriteCache.contains(assetPath))
        return this->_spriteCache[assetPath];
    sprite = this->createSprite(sp);
    this->_spriteCache[assetPath] = sprite;
    return sprite;
}

template <typename TSprite, typename TFont>
TFont CacheManager<TSprite, TFont>::cacheFont(const Text &f)
{
    TFont font;
    std::string fontPath = f.getFontPath();

    if (this->_fontCache.contains(fontPath))
        return this->_fontCache[fontPath];
    font = this->createFont(f);
    this->_fontCache[fontPath] = font;
    return font;
}
