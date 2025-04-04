#include "AllegroCache.hpp"

AllegroCache::AllegroCache()
{
    
}

AllegroCache::~AllegroCache()
{
}

ALLEGRO_BITMAP *AllegroCache::createSprite(const std::string &assetPath)
{
    return al_load_bitmap(assetPath.c_str());
}

ALLEGRO_FONT *AllegroCache::createFont(const std::string &fontPath)
{
    return al_load_bitmap_font(fontPath.c_str());
}

void AllegroCache::deleteSprite(ALLEGRO_BITMAP *sprite)
{
    al_destroy_bitmap(sprite);
}

void AllegroCache::deleteFont(ALLEGRO_FONT *font)
{
    al_destroy_font(font);
}
