#include <allegro5/allegro_ttf.h>
#include "AllegroCache.hpp"

ALLEGRO_BITMAP *AllegroCache::createSprite(const Sprite &sp)
{
    return al_load_bitmap((sp.getAssetPath() + ".png").c_str());
}

ALLEGRO_FONT *AllegroCache::createFont(const Text &f)
{
    return al_load_ttf_font(f.getFontPath().c_str(), f.getTransform().getSize().getY(), 0);
}

void AllegroCache::deleteSprite(ALLEGRO_BITMAP *sprite)
{
    al_destroy_bitmap(sprite);
}

void AllegroCache::deleteFont(ALLEGRO_FONT *font)
{
    if (font)
        al_destroy_font(font);
}
