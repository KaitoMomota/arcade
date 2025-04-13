#ifndef CACHEMANAGER_HPP_
#define CACHEMANAGER_HPP_

#include <map>
#include <string>
#include "../render_obj/Objects.hpp"

template<typename TSprite, typename TFont>
class CacheManager {
public:
    CacheManager() = default;
    
    virtual ~CacheManager() = default;
    /**
     * @brief Deletes every cached sprite and font
     * @note Must be called while the library is still initialized, so in
     * @ref IDisplayModule::destroy
     */
    void clear() {
        for (auto &sprite : this->_spriteCache)
            this->deleteSprite(sprite.second);
        for (auto &font : this->_fontCache)
            this->deleteFont(font.second);
        this->_spriteCache.clear();
        this->_fontCache.clear();
    }
    /**
     * @brief Caches a single sprite
     * @param sp (const @ref Sprite) -- the sprite
     * @return @ref TSprite & -- The sprite (as a template) either new or cached
     * @note Implementation : call @ref createSprite to create a sprite and
     * put it in the map.  
     * This method will return the cached sprite, or if there are none,
     * will create a new one and cache it.
     */
    TSprite cacheSprite(const Sprite &sp) {
        TSprite sprite;
        std::string assetPath = sp.getAssetPath();
    
        if (this->_spriteCache.contains(assetPath))
            return this->_spriteCache[assetPath];
        sprite = this->createSprite(sp);
        this->_spriteCache[assetPath] = sprite;
        return sprite;
    }
    /**
     * @brief Caches a single font
     * @param f (const @ref Text) -- the text that has the font
     * @return @ref TFont & -- The font (as a template) either new or cached
     * @note Implementation : call @ref createFont to create a font and
     * put it in the map.  
     * This method will return the cached font, or if there are none,
     * will create a new one and cache it.
     */
    TFont cacheFont(const Text &f) {
        TFont font;
        std::string fontPath = f.getFontPath();
        int fontSize = f.getTransform().getSize().getY();
        std::pair<std::string, int> key = std::make_pair(fontPath, fontSize);
    
        if (this->_fontCache.contains(key))
            return this->_fontCache[key];
        font = this->createFont(f);
        this->_fontCache[key] = font;
        return font;
    }
protected:
    /**
     * @brief This method returns a new sprite with the path given in parameter
     * @important This method must be overriten by inheritance
     */
    virtual TSprite createSprite(const Sprite &sp) = 0;
    /**
     * @brief This method returns a new font with the path given in parameter
     * @important This method must be overriten by inheritance
     */
    virtual TFont createFont(const Text &f) = 0;

    /**
     * @brief This method is used to delete a sprite
     * @note It is called by @ref clear
     */
    virtual void deleteSprite(TSprite sprite) = 0;
    /**
     * @brief This method is used to delete a font
     * @note It is called by @ref clear
     */
    virtual void deleteFont(TFont font) = 0;
private:
    std::map<std::string, TSprite> _spriteCache;
    std::map<std::pair<std::string, int>, TFont> _fontCache;
};

#endif /* !CACHEMANAGER_HPP_ */
