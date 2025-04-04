#include "AllegroLibrary.hpp"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "Color.hpp"
#include <allegro5/allegro_ttf.h>

AllegroLibrary::AllegroLibrary() : pl(Plugin("Allegro", "5", "KaitoMomota", ""))
{
    return;
}

const Plugin &AllegroLibrary::getPlugin() const
{
    return this->pl;
}

void AllegroLibrary::init(int x, int y)
{
    al_init();
    this->dsp = al_create_display(x, y);
    this->width = x;
    this->height = y;
    al_set_window_title(this->dsp, "Allegro5");
    al_init_font_addon();
    al_init_ttf_addon();
}

void AllegroLibrary::clear()
{
    al_clear_to_color(al_map_rgb(0,0,0));
}


void AllegroLibrary::draw(const Sprite &sprite)
{
    ALLEGRO_BITMAP *img = this->cache.cacheSprite(sprite.getAssetPath());
    Position p = sprite.getTransform().getPosition();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;

    al_draw_bitmap(img, xPosition, yPosition, 0);
}

void AllegroLibrary::draw(const Text &text)
{
    ALLEGRO_FONT *font = this->cache.cacheFont(text.getFontPath());
    Color::color_t &m = this->_colorPaletteMap[text.getColor()];
    Position p = text.getTransform().getPosition();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;

    al_draw_text(font, al_map_rgb(m.r, m.g, m.b), xPosition, yPosition, 0, text.getText().c_str());
}

void AllegroLibrary::display()
{
    al_flip_display();
}

void AllegroLibrary::destroy()
{
    al_destroy_display(dsp);
}

// Events
std::queue<IEvent *> AllegroLibrary::pollEvents()
{
    return std::queue<IEvent *>();
}

// Keys
ArcadeKey AllegroLibrary::getArcadeKeyByKeyCode(int keyCode)
{
    return ArcadeKey();
}
