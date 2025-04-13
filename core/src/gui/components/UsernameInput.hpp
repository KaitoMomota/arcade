#ifndef USERNAMEINPUT_HPP_
    #define USERNAMEINPUT_HPP_

    #include <unordered_map>
    #include "IDisplayModule.hpp"
    #include "Objects.hpp"

    #define FONT_PATH "assets/minecraft.ttf"
    #define DEFAULT_USERNAME "User"

class UsernameInput {
    public:
        UsernameInput(const Position &pos, const Size &size, Color::ColorID color);
        std::string getUsername() const;
        void addCharacter(ArcadeKey key);
        void removeCharacter();
        void toggleCaps();
        void draw(IDisplayModule &dsp);
    protected:
        Rectangle rect;
        Text txt;
    private:
        bool caps = false;
        const std::unordered_map<ArcadeKey, char> keys = {
            {ArcadeKey::A, 'A'},
            {ArcadeKey::B, 'B'},
            {ArcadeKey::C, 'C'},
            {ArcadeKey::D, 'D'},
            {ArcadeKey::E, 'E'},
            {ArcadeKey::F, 'F'},
            {ArcadeKey::G, 'G'},
            {ArcadeKey::H, 'H'},
            {ArcadeKey::I, 'I'},
            {ArcadeKey::J, 'J'},
            {ArcadeKey::K, 'K'},
            {ArcadeKey::L, 'L'},
            {ArcadeKey::M, 'M'},
            {ArcadeKey::N, 'N'},
            {ArcadeKey::O, 'O'},
            {ArcadeKey::P, 'P'},
            {ArcadeKey::Q, 'Q'},
            {ArcadeKey::R, 'R'},
            {ArcadeKey::S, 'S'},
            {ArcadeKey::T, 'T'},
            {ArcadeKey::U, 'U'},
            {ArcadeKey::V, 'V'},
            {ArcadeKey::W, 'W'},
            {ArcadeKey::X, 'X'},
            {ArcadeKey::Y, 'Y'},
            {ArcadeKey::Z, 'Z'},
            {ArcadeKey::SPACE, ' '},
            {ArcadeKey::ZERO, '0'},
            {ArcadeKey::ONE, '1'},
            {ArcadeKey::TWO, '2'},
            {ArcadeKey::THREE, '3'},
            {ArcadeKey::FOUR, '4'},
            {ArcadeKey::FIVE, '5'},
            {ArcadeKey::SIX, '6'},
            {ArcadeKey::SEVEN, '7'},
            {ArcadeKey::EIGHT, '8'},
            {ArcadeKey::NINE, '9'}
        };
        std::string text;
};

#endif /* !USERNAMEINPUT_HPP_ */
