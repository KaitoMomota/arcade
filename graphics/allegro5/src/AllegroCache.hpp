#ifndef ALLEGROCACHE_HPP_
    #define ALLEGROCACHE_HPP_

    #include <allegro5/allegro.h>
    #include <allegro5/allegro_font.h>
    #include <allegro5/allegro_image.h>
    #include "CacheManager.hpp"

class AllegroCache : public CacheManager<ALLEGRO_BITMAP *, ALLEGRO_FONT *> {
    public:
        ALLEGRO_BITMAP *createSprite(const Sprite &sp);
        ALLEGRO_FONT *createFont(const Text &f);
        void deleteSprite(ALLEGRO_BITMAP *sprite);
        void deleteFont(ALLEGRO_FONT *font);
};

#endif /* !ALLEGROCACHE_HPP_ */
