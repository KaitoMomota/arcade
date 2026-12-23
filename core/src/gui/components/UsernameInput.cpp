#include "gui/Theme.hpp"
#include "gui/components/UsernameInput.hpp"

std::string UsernameInput::getUsername() const
{
    return this->text.empty() ? DEFAULT_USERNAME : this->text;
}

void UsernameInput::addCharacter(ArcadeKey key)
{
    if (this->text.size() >= USERNAME_LENGTH)
        return;
    if (key >= ArcadeKey::A && key <= ArcadeKey::Z)
        this->text += 'A' + (key - ArcadeKey::A);
    if (key >= ArcadeKey::ZERO && key <= ArcadeKey::NINE)
        this->text += '0' + (key - ArcadeKey::ZERO);
}

void UsernameInput::removeCharacter()
{
    if (!this->text.empty())
        this->text.pop_back();
}

void UsernameInput::draw(IDisplayModule &dsp, double x, double y, double time) const
{
    bool showCaret = (int) (time * 2) % 2 == 0;

    Theme::drawText(dsp, this->text + (showCaret ? "_" : ""), x, y, Theme::TEXT);
}
