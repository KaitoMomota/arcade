#include <iostream>
#include "gui/components/UsernameInput.hpp"

UsernameInput::UsernameInput(const Position &pos, const Size &size, Color::ColorID color)
{
    rect.getTransform().getPosition().setPosition(pos.getX(), pos.getY());
    rect.getTransform().getSize().setX(size.getX());
    rect.getTransform().getSize().setY(size.getY());
    rect.setColor(color);
    this->txt = Text(DEFAULT_USERNAME, FONT_PATH);
    txt.getTransform().getSize().setY(0.8);
    txt.getTransform().getPosition().setX(pos.getX() + size.getX() / 4);
    txt.getTransform().getPosition().setY(pos.getY() + size.getY() / 2 - 0.4);
}

std::string UsernameInput::getUsername() const
{
    return this->txt.getText().empty() ? DEFAULT_USERNAME : this->txt.getText();
}

void UsernameInput::addCharacter(ArcadeKey key)
{
    std::string currentText = this->txt.getText();
    char c = 0;

    if (!this->keys.contains(key) || currentText.size() >= 8)
        return;
    c = this->caps ? this->keys.at(key) : std::tolower(this->keys.at(key));
    this->txt.setText(currentText + c);
}

void UsernameInput::removeCharacter()
{
    std::string currentText = this->txt.getText();

    if (currentText.empty())
        return;
    currentText.pop_back();
    this->txt.setText(currentText);
}

void UsernameInput::toggleCaps()
{
    this->caps = !caps;
}

void UsernameInput::draw(IDisplayModule &dsp)
{
    dsp.draw(this->rect);
    dsp.draw(txt);
}
