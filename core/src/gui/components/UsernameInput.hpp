#ifndef USERNAMEINPUT_HPP_
    #define USERNAMEINPUT_HPP_

    #include <string>
    #include "IDisplayModule.hpp"
    #include "Inputs.hpp"

    #define DEFAULT_USERNAME "USER"
    #define USERNAME_LENGTH 8

class UsernameInput {
    public:
        std::string getUsername() const;
        void addCharacter(ArcadeKey key);
        void removeCharacter();
        void draw(IDisplayModule &dsp, double x, double y, double time) const;
    private:
        std::string text = DEFAULT_USERNAME;
};

#endif /* !USERNAMEINPUT_HPP_ */
