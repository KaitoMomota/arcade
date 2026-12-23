#ifndef ALLEGROLIBRARY_HPP_
    #define ALLEGROLIBRARY_HPP_

    #include <allegro5/allegro.h>
    #include <unordered_map>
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
        void setWindowSize(int x, int y);
        std::queue<IEvent *> pollEvents();
        ArcadeKey getArcadeKeyByKeyCode(int keyCode);
        const Plugin &getPlugin() const;
    private:
        void toggleEvents();
        void updateView();
        bool toGrid(float x, float y, Position &position) const;
        const std::unordered_map<int, ArcadeKey> keyMap = {
            { ALLEGRO_KEY_A, ArcadeKey::A },
            { ALLEGRO_KEY_B, ArcadeKey::B },
            { ALLEGRO_KEY_C, ArcadeKey::C },
            { ALLEGRO_KEY_D, ArcadeKey::D },
            { ALLEGRO_KEY_E, ArcadeKey::E },
            { ALLEGRO_KEY_F, ArcadeKey::F },
            { ALLEGRO_KEY_G, ArcadeKey::G },
            { ALLEGRO_KEY_H, ArcadeKey::H },
            { ALLEGRO_KEY_I, ArcadeKey::I },
            { ALLEGRO_KEY_J, ArcadeKey::J },
            { ALLEGRO_KEY_K, ArcadeKey::K },
            { ALLEGRO_KEY_L, ArcadeKey::L },
            { ALLEGRO_KEY_M, ArcadeKey::M },
            { ALLEGRO_KEY_N, ArcadeKey::N },
            { ALLEGRO_KEY_O, ArcadeKey::O },
            { ALLEGRO_KEY_P, ArcadeKey::P },
            { ALLEGRO_KEY_Q, ArcadeKey::Q },
            { ALLEGRO_KEY_R, ArcadeKey::R },
            { ALLEGRO_KEY_S, ArcadeKey::S },
            { ALLEGRO_KEY_T, ArcadeKey::T },
            { ALLEGRO_KEY_U, ArcadeKey::U },
            { ALLEGRO_KEY_V, ArcadeKey::V },
            { ALLEGRO_KEY_W, ArcadeKey::W },
            { ALLEGRO_KEY_X, ArcadeKey::X },
            { ALLEGRO_KEY_Y, ArcadeKey::Y },
            { ALLEGRO_KEY_Z, ArcadeKey::Z },
            { ALLEGRO_KEY_0, ArcadeKey::ZERO },
            { ALLEGRO_KEY_1, ArcadeKey::ONE },
            { ALLEGRO_KEY_2, ArcadeKey::TWO },
            { ALLEGRO_KEY_3, ArcadeKey::THREE },
            { ALLEGRO_KEY_4, ArcadeKey::FOUR },
            { ALLEGRO_KEY_5, ArcadeKey::FIVE },
            { ALLEGRO_KEY_6, ArcadeKey::SIX },
            { ALLEGRO_KEY_7, ArcadeKey::SEVEN },
            { ALLEGRO_KEY_8, ArcadeKey::EIGHT },
            { ALLEGRO_KEY_9, ArcadeKey::NINE },
            { ALLEGRO_KEY_F1, ArcadeKey::F1 },
            { ALLEGRO_KEY_F2, ArcadeKey::F2 },
            { ALLEGRO_KEY_F3, ArcadeKey::F3 },
            { ALLEGRO_KEY_F4, ArcadeKey::F4 },
            { ALLEGRO_KEY_F5, ArcadeKey::F5 },
            { ALLEGRO_KEY_F6, ArcadeKey::F6 },
            { ALLEGRO_KEY_F7, ArcadeKey::F7 },
            { ALLEGRO_KEY_F8, ArcadeKey::F8 },
            { ALLEGRO_KEY_F9, ArcadeKey::F9 },
            { ALLEGRO_KEY_F10, ArcadeKey::F10 },
            { ALLEGRO_KEY_F11, ArcadeKey::F11 },
            { ALLEGRO_KEY_F12, ArcadeKey::F12 },
            { ALLEGRO_KEY_ESCAPE, ArcadeKey::ESCAPE },
            { ALLEGRO_KEY_TAB, ArcadeKey::TAB },
            { ALLEGRO_KEY_SPACE, ArcadeKey::SPACE },
            { ALLEGRO_KEY_MINUS, ArcadeKey::MINUS },
            { ALLEGRO_KEY_EQUALS, ArcadeKey::EQUALS },
            { ALLEGRO_KEY_BACKSPACE, ArcadeKey::BACKSPACE },
            { ALLEGRO_KEY_ENTER, ArcadeKey::RETURN },
            { ALLEGRO_KEY_SEMICOLON, ArcadeKey::SEMICOLON },
            { ALLEGRO_KEY_QUOTE, ArcadeKey::QUOTE },
            { ALLEGRO_KEY_BACKSLASH, ArcadeKey::BACKSLASH },
            { ALLEGRO_KEY_COMMA, ArcadeKey::COMMA },
            { ALLEGRO_KEY_FULLSTOP, ArcadeKey::PERIOD },
            { ALLEGRO_KEY_SLASH, ArcadeKey::SLASH },
            { ALLEGRO_KEY_INSERT, ArcadeKey::INSERT },
            { ALLEGRO_KEY_DELETE, ArcadeKey::DELETE },
            { ALLEGRO_KEY_HOME, ArcadeKey::HOME },
            { ALLEGRO_KEY_END, ArcadeKey::END },
            { ALLEGRO_KEY_RIGHT, ArcadeKey::RIGHT },
            { ALLEGRO_KEY_LEFT, ArcadeKey::LEFT },
            { ALLEGRO_KEY_DOWN, ArcadeKey::DOWN },
            { ALLEGRO_KEY_UP, ArcadeKey::UP },
            { ALLEGRO_KEY_PRINTSCREEN, ArcadeKey::PRINTSCREEN },
            { ALLEGRO_KEY_PAUSE, ArcadeKey::PAUSE }
        };
        ALLEGRO_DISPLAY *dsp = nullptr;
        ALLEGRO_EVENT_QUEUE *eventQueue = nullptr;
        AllegroCache cache;
        Plugin pl;
        int width;
        int height;
        bool resized = false;
        ALLEGRO_TRANSFORM view;
        ALLEGRO_TRANSFORM inverseView;
};

#endif /* !ALLEGROLIBRARY_HPP_ */
