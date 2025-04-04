#ifndef ALLEGROLIBRARY_HPP_
    #define ALLEGROLIBRARY_HPP_

    #include <allegro5/allegro.h>
    #include "ADisplayModule.hpp"
    #include "AllegroCache.hpp"

class AllegroLibrary : public ADisplayModule {
    public:
        AllegroLibrary();
        ~AllegroLibrary() = default;
        void loadColorPalette(void) {};
        void init(int x, int y);
        void clear();
        void draw(const Sprite &sprite);
        void draw(const Text &text);
        void draw(const Rectangle &rectangle);
        void display();
        void destroy();
        std::queue<IEvent *> pollEvents();
        ArcadeKey getArcadeKeyByKeyCode(int keyCode);
        const Plugin &getPlugin() const;
    private:
        ALLEGRO_DISPLAY *dsp = nullptr;
        AllegroCache cache;
        Plugin pl;
        int width;
        int height;
};

#endif /* !ALLEGROLIBRARY_HPP_ */
