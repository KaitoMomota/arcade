
#ifndef SDLLIBRARY_HPP_
    #define SDLLIBRARY_HPP_

    #include <SDL2/SDL.h>
    #include <unordered_map>
    #include "SDLCache.hpp"
    #include "ADisplayModule.hpp"

    #define OUTLINE_WIDTH 4

class SDLLibrary : public ADisplayModule {
    public:
        SDLLibrary();
        ~SDLLibrary() = default;
        void loadColorPalette(void) {};
        void init(int x, int y);
        void setWindowSize(int x, int y);
        void clear();
        void draw(const Sprite &sprite);
        void draw(const Text &text);
        void draw(const Rectangle &rectangle);
        void display();
        void destroy();
        std::queue<IEvent *> pollEvents();
        ArcadeKey getArcadeKeyByKeyCode(int keyCode);
        ArcadeKey getArcadeKeyByKeysym(const SDL_Keysym &keysym);
        const Plugin &getPlugin() const;
    private:
        void drawOutline(SDL_Rect rect);
        bool isInside(int x, int y) const;
        const std::unordered_map<int, ArcadeKey> keyMap = {
            { SDL_SCANCODE_A, ArcadeKey::A },
            { SDL_SCANCODE_B, ArcadeKey::B },
            { SDL_SCANCODE_C, ArcadeKey::C },
            { SDL_SCANCODE_D, ArcadeKey::D },
            { SDL_SCANCODE_E, ArcadeKey::E },
            { SDL_SCANCODE_F, ArcadeKey::F },
            { SDL_SCANCODE_G, ArcadeKey::G },
            { SDL_SCANCODE_H, ArcadeKey::H },
            { SDL_SCANCODE_I, ArcadeKey::I },
            { SDL_SCANCODE_J, ArcadeKey::J },
            { SDL_SCANCODE_K, ArcadeKey::K },
            { SDL_SCANCODE_L, ArcadeKey::L },
            { SDL_SCANCODE_M, ArcadeKey::COMMA },
            { SDL_SCANCODE_N, ArcadeKey::N },
            { SDL_SCANCODE_O, ArcadeKey::O },
            { SDL_SCANCODE_P, ArcadeKey::P },
            { SDL_SCANCODE_Q, ArcadeKey::Q },
            { SDL_SCANCODE_R, ArcadeKey::R },
            { SDL_SCANCODE_S, ArcadeKey::S },
            { SDL_SCANCODE_T, ArcadeKey::T },
            { SDL_SCANCODE_U, ArcadeKey::U },
            { SDL_SCANCODE_V, ArcadeKey::V },
            { SDL_SCANCODE_W, ArcadeKey::W },
            { SDL_SCANCODE_X, ArcadeKey::X },
            { SDL_SCANCODE_Y, ArcadeKey::Y },
            { SDL_SCANCODE_Z, ArcadeKey::Z },
            { SDL_SCANCODE_0, ArcadeKey::ZERO },
            { SDL_SCANCODE_1, ArcadeKey::ONE },
            { SDL_SCANCODE_2, ArcadeKey::TWO },
            { SDL_SCANCODE_3, ArcadeKey::THREE },
            { SDL_SCANCODE_4, ArcadeKey::FOUR },
            { SDL_SCANCODE_5, ArcadeKey::FIVE },
            { SDL_SCANCODE_6, ArcadeKey::SIX },
            { SDL_SCANCODE_7, ArcadeKey::SEVEN },
            { SDL_SCANCODE_8, ArcadeKey::EIGHT },
            { SDL_SCANCODE_9, ArcadeKey::NINE },
            { SDL_SCANCODE_F1, ArcadeKey::F1 },
            { SDL_SCANCODE_F2, ArcadeKey::F2 },
            { SDL_SCANCODE_F3, ArcadeKey::F3 },
            { SDL_SCANCODE_F4, ArcadeKey::F4 },
            { SDL_SCANCODE_F5, ArcadeKey::F5 },
            { SDL_SCANCODE_F6, ArcadeKey::F6 },
            { SDL_SCANCODE_F7, ArcadeKey::F7 },
            { SDL_SCANCODE_F8, ArcadeKey::F8 },
            { SDL_SCANCODE_F9, ArcadeKey::F9 },
            { SDL_SCANCODE_F10, ArcadeKey::F10 },
            { SDL_SCANCODE_F11, ArcadeKey::F11 },
            { SDL_SCANCODE_F12, ArcadeKey::F12 },
            { SDL_SCANCODE_ESCAPE, ArcadeKey::ESCAPE },
            { SDL_SCANCODE_TAB, ArcadeKey::TAB },
            { SDL_SCANCODE_SPACE, ArcadeKey::SPACE },
            { SDL_SCANCODE_MINUS, ArcadeKey::MINUS },
            { SDL_SCANCODE_EQUALS, ArcadeKey::EQUALS },
            { SDL_SCANCODE_BACKSPACE, ArcadeKey::BACKSPACE },
            { SDL_SCANCODE_RETURN, ArcadeKey::RETURN },
            { SDL_SCANCODE_SEMICOLON, ArcadeKey::SEMICOLON },
            { SDL_SCANCODE_APOSTROPHE, ArcadeKey::QUOTE },
            { SDL_SCANCODE_BACKSLASH, ArcadeKey::BACKSLASH },
            { SDL_SCANCODE_COMMA, ArcadeKey::COMMA },
            { SDL_SCANCODE_PERIOD, ArcadeKey::PERIOD },
            { SDL_SCANCODE_SLASH, ArcadeKey::SLASH },
            { SDL_SCANCODE_INSERT, ArcadeKey::INSERT },
            { SDL_SCANCODE_DELETE, ArcadeKey::DELETE },
            { SDL_SCANCODE_HOME, ArcadeKey::HOME },
            { SDL_SCANCODE_END, ArcadeKey::END },
            { SDL_SCANCODE_RIGHT, ArcadeKey::RIGHT },
            { SDL_SCANCODE_LEFT, ArcadeKey::LEFT },
            { SDL_SCANCODE_DOWN, ArcadeKey::DOWN },
            { SDL_SCANCODE_UP, ArcadeKey::UP },
            { SDL_SCANCODE_PRINTSCREEN, ArcadeKey::PRINTSCREEN },
            { SDL_SCANCODE_PAUSE, ArcadeKey::PAUSE }
        };
        SDLCache cache;
        SDL_Window *dsp = nullptr;
        SDL_Renderer* renderer = nullptr;
        Plugin pl = Plugin("SDL", "2", "KaitoMomota", "");
        int width;
        int height;
        bool resized = false;
};

#endif /* !SDLLIBRARY_HPP_ */
