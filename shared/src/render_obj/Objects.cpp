#include "Objects.hpp"

Sprite::Sprite(const std::string &assetPath) : _assetPath(assetPath)
{
    return;
}

Sprite::Sprite(const Sprite &other) : _assetPath(other.getAssetPath()), _transform(other.getTransform())
{
    return;
}

void Sprite::setAssetPath(const std::string &assetPath)
{
    this->_assetPath = assetPath;
}

const std::string &Sprite::getAssetPath() const
{
    return this->_assetPath;
}

Transform &Sprite::getTransform()
{
    return this->_transform;
}

const Transform &Sprite::getTransform() const
{
    return this->_transform;
}

void Sprite::setColor(const Color::ColorID color)
{
    this->_color = color;
}

const Color::ColorID &Sprite::getColor() const
{
    return this->_color;
}

void Sprite::operator=(const Sprite &other)
{
    this->_assetPath = other.getAssetPath();
    this->_transform = other.getTransform();
}

Text::Text(const std::string &text, const std::string &fontPath,
    Color::ColorID color) : _text(text), _fontPath(fontPath), _colorID(color)
{
    return;
}

Text::Text(const Text &other)
{
    this->_text = other.getText();
    this->_fontPath = other.getFontPath();
    this->_colorID = other.getColor();
    this->_transform = other.getTransform();
}

void Text::setText(const std::string &text)
{
    this->_text = text;
}

const std::string &Text::getText() const
{
    return this->_text;
}

void Text::setFontPath(const std::string &fontPath)
{
    this->_fontPath = fontPath;
}

const std::string &Text::getFontPath() const
{
    return this->_fontPath;
}

Transform &Text::getTransform()
{
    return this->_transform;
}

const Transform &Text::getTransform() const
{
    return this->_transform;
}

void Text::setColor(Color::ColorID color)
{
    this->_colorID = color;
}

Color::ColorID Text::getColor() const
{
    return this->_colorID;
}

void Text::operator=(const Text &text)
{
    this->_text = text.getText();
    this->_fontPath = text.getFontPath();
    this->_colorID = text.getColor();
    this->_transform = text.getTransform();
}

Rectangle::Rectangle(const Rectangle &rectangle)
{
    this->_colorID = rectangle.getColor();
    this->_fill = rectangle.isFilled();
    this->_transform = rectangle.getTransform();
}

Transform &Rectangle::getTransform()
{
    return this->_transform;
}

const Transform &Rectangle::getTransform() const
{
    return this->_transform;
}

void Rectangle::setColor(Color::ColorID color)
{
    this->_colorID = color;
}

Color::ColorID Rectangle::getColor() const
{
    return this->_colorID;
}

void Rectangle::fillRect(bool fill)
{
    this->_fill = fill;
}

bool Rectangle::isFilled() const
{
    return this->_fill;
}

void Rectangle::operator=(const Rectangle &rectangle)
{
    this->_colorID = rectangle.getColor();
    this->_fill = rectangle.isFilled();
    this->_transform = rectangle.getTransform();
}
