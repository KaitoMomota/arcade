#ifndef CACHEMANAGER_HPP_
#define CACHEMANAGER_HPP_

#include <map>
#include <string>

template<typename TSprite, typename TFont>
class CacheManager {
public:
    CacheManager() = default;
    ~CacheManager();
    /**
     * @brief Caches a single sprite
     * @param assetPath (const @ref std::string &) -- the path without the extension
     * @return @ref TSprite & -- The sprite (as a template) either new or cached
     * @note Implementation : call @ref createSprite to create a sprite and
     * put it in the map.  
     * This method will return the cached sprite, or if there are none,
     * will create a new one and cache it.
     */
    TSprite &cacheSprite(const std::string &assetPath);
    /**
     * @brief Caches a single font
     * @param fontPath (const @ref std::string &) -- the path without the extension
     * @return @ref TFont & -- The font (as a template) either new or cached
     * @note Implementation : call @ref createFont to create a font and
     * put it in the map.  
     * This method will return the cached font, or if there are none,
     * will create a new one and cache it.
     */
    TFont &cacheFont(const std::string &fontPath);
protected:
    /**
     * @brief This method returns a new sprite with the path given in parameter
     * @important This method must be overriten by inheritance
     */
    virtual TSprite createSprite(const std::string &assetPath) = 0;
    /**
     * @brief This method returns a new font with the path given in parameter
     * @important This method must be overriten by inheritance
     */
    virtual TFont createFont(const std::string &fontPath) = 0;

    /**
     * @brief This method is used to delete a sprite
     * @note She will be called by the destructor @ref ~CacheManager
     */
    virtual void deleteSprite(TSprite &sprite) = 0;
    /**
     * @brief This method is used to delete a font
     * @note She will be called by the destructor @ref ~CacheManager
     */
    virtual void deleteFont(TFont &font) = 0;
private:
    std::map<std::string, TSprite> _spriteCache;
    std::map<std::string, TFont> _fontCache;
};

#endif /* !CACHEMANAGER_HPP_ */