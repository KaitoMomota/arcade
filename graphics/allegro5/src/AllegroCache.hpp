#ifndef ALLEGROCACHE_HPP_
    #define ALLEGROCACHE_HPP_

    #include <allegro5/allegro_image.h>
    #include <allegro5/allegro_font.h>
    #include "CacheManager.hpp"

class AllegroCache : public CacheManager<ALLEGRO_BITMAP *, ALLEGRO_FONT *> {
    protected:
        ALLEGRO_BITMAP *createSprite(const std::string &assetPath);
        ALLEGRO_FONT *createFont(const std::string &fontPath);
        void deleteSprite(ALLEGRO_BITMAP *sprite);
        void deleteFont(ALLEGRO_FONT *font);
};

#endif /* !ALLEGROCACHE_HPP_ */
