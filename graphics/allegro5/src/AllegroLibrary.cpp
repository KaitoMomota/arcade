#include "Color.hpp"
#include <allegro5/bitmap.h>
#include <iostream>
#include "AllegroLibrary.hpp"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

AllegroLibrary::AllegroLibrary() : pl(Plugin("Allegro", "5", "KaitoMomota", ""))
{
    return;
}

void AllegroLibrary::toggleEvents()
{
    al_register_event_source(this->eventQueue, al_get_mouse_event_source());
    al_register_event_source(this->eventQueue, al_get_keyboard_event_source());
    al_register_event_source(this->eventQueue, al_get_display_event_source(this->dsp));
}

const Plugin &AllegroLibrary::getPlugin() const
{
    return this->pl;
}

void AllegroLibrary::init(int x, int y)
{
    al_init();
    this->dsp = al_create_display(x, y);
    this->eventQueue = al_create_event_queue();
    this->width = x;
    this->height = y;
    al_set_window_title(this->dsp, "Allegro5");
    al_init_font_addon();
    al_init_image_addon();
    al_init_primitives_addon();
    al_init_ttf_addon();
    al_install_mouse();
    al_install_keyboard();
    this->toggleEvents();
}

void AllegroLibrary::clear()
{
    al_clear_to_color(al_map_rgb(0,0,0));
}

void AllegroLibrary::draw(const Sprite &sprite)
{
    ALLEGRO_BITMAP *img = cache.cacheSprite(sprite);
    const Position &p = sprite.getTransform().getPosition();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;

    if (!img)
        return;
    std::size_t img_width = al_get_bitmap_width(img);
    std::size_t img_height = al_get_bitmap_height(img);
    double xSize = sprite.getTransform().getSize().getX()
        * this->width / this->_gridSize.first;
    double ySize = sprite.getTransform().getSize().getY()
        * this->height / this->_gridSize.second;

    al_draw_scaled_bitmap(img, 0, 0, img_width, img_height,
                          xPosition, yPosition, xSize, ySize, 0);
}

void AllegroLibrary::draw(const Text &text)
{
    Text x = text;

    x.getTransform().getSize().setY(x.getTransform().getSize().getY() * this->_gridSize.second);
    ALLEGRO_FONT *font = this->cache.cacheFont(x);
    Color::color_t &m = this->_colorPaletteMap[text.getColor()];
    const Position &p = text.getTransform().getPosition();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;

    if (!font)
        return;
    al_draw_text(font, al_map_rgb(m.r, m.g, m.b), xPosition, yPosition, 0, text.getText().c_str());
}

void AllegroLibrary::draw(const Rectangle &rectangle)
{
    const Position &p = rectangle.getTransform().getPosition();
    const Size &s = rectangle.getTransform().getSize();
    Color::color_t &m = this->_colorPaletteMap[rectangle.getColor()];
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;
    double width = (s.getX() * this->width) / this->_gridSize.first;
    double height = (s.getY() * this->height) / this->_gridSize.second;

    if (rectangle.isFilled())
        al_draw_filled_rectangle(xPosition, yPosition, xPosition + width,
        yPosition + height, al_map_rgb(m.r, m.g, m.b));
    else
        al_draw_rectangle(xPosition, yPosition, xPosition + width,
            yPosition + height, al_map_rgb(m.r, m.g, m.b), 4);
}

void AllegroLibrary::display()
{
    al_flip_display();
}

void AllegroLibrary::destroy()
{
    this->cache.clear();
    if (this->eventQueue)
        al_destroy_event_queue(this->eventQueue);
    if (this->dsp)
        al_destroy_display(this->dsp);
    al_uninstall_system();
    this->eventQueue = nullptr;
    this->dsp = nullptr;
}

void AllegroLibrary::setWindowSize(int x, int y)
{
    if (this->width == x && this->height == y)
        return;
    al_resize_display(this->dsp, x, y);
    this->width = x;
    this->height = y;
}

std::queue<IEvent *> AllegroLibrary::pollEvents()
{
    std::queue<IEvent *> toReturn;
    ALLEGRO_EVENT e;

    while (al_get_next_event(this->eventQueue, &e)) {
        switch (e.type) {
            case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
                toReturn.push(new MouseButtonPressedEvent(e.mouse.button == 1 ?
                    ArcadeMouseButton::MOUSE1 : ArcadeMouseButton::MOUSE2,
                    (e.mouse.x * this->_gridSize.first) / this->width,
                    (e.mouse.y * this->_gridSize.second) / this->height));
                break;
            case ALLEGRO_EVENT_MOUSE_BUTTON_UP:
                toReturn.push(new MouseButtonReleasedEvent(e.mouse.button == 1 ?
                    ArcadeMouseButton::MOUSE1 : ArcadeMouseButton::MOUSE2,
                    (e.mouse.x * this->_gridSize.first) / this->width,
                    (e.mouse.y * this->_gridSize.second) / this->height));
                break;
            case ALLEGRO_EVENT_KEY_UP:
                toReturn.push(new KeyReleasedEvent(this->getArcadeKeyByKeyCode
                    (e.keyboard.keycode)));
                break;
            case ALLEGRO_EVENT_KEY_DOWN:
                toReturn.push(new KeyPressedEvent(this->getArcadeKeyByKeyCode
                    (e.keyboard.keycode)));
                break;
            case ALLEGRO_EVENT_MOUSE_AXES:
                toReturn.push(new MouseMoveEvent(Position(
                    (e.mouse.x * this->_gridSize.first) / this->width,
                    (e.mouse.y * this->_gridSize.second) / this->height)));
                break;
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                toReturn.push(new WindowClosedEvent());
                break;
            case ALLEGRO_EVENT_DISPLAY_RESIZE:
                toReturn.push(new WindowResizeEvent(Size(e.display.width, e.display.height)));
                break;
        }
    }
    return toReturn;
}

ArcadeKey AllegroLibrary::getArcadeKeyByKeyCode(int keyCode)
{
    return this->keyMap.contains(keyCode) ? this->keyMap.at(keyCode) :
        ArcadeKey::UNKNOWN;
}

extern "C" IDisplayModule *getGraphics()
{
    return new AllegroLibrary();
}
