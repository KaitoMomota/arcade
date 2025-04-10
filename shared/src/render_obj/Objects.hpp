#ifndef OBJECTS_HPP_
#define OBJECTS_HPP_

#include <string>
#include <optional>
#include "Transform.hpp"
#include "Color.hpp"

/**
 * @class Sprite
 * @details Contains a path to an assset (.jpg, .png, .txt, ..), and a @{Transform}
 */
class Sprite {
public:
    /**
     *  Default constructor
     */
    Sprite() = default;
    
    /**
     * Base constructor, creates a sprite with an asseet path and a default @{Transforms}
     */
    Sprite(const std::string &assetPath);
    
    /** 
     * Copy constructor, create a sprite from a preexisting other Sprite instance
     */
    Sprite(const Sprite &other);
    
    /**
     * Set current asset path to new specified asset path
     * @param assetPath
     */
    void setAssetPath(const std::string &assetPath);
    
    /**
     * Get current assetPath as const
     * @return assetPath
     */
    const std::string &getAssetPath() const;
    
    /**
     * Get current transform
     * @return transform
     */
    Transform &getTransform();
    
    /**
     * Get current transform as const
     * @return transform
     */
    const Transform &getTransform() const;
    
    /**
     * Set sprite color
     * @param color
     */
    void setColor(const Color::ColorID color);

    /**
     * Get current sprite color as const
     * @return sprite color
     */
    const Color::ColorID &getColor() const;

    /**
     * Sets its asset path and transform to the `other` path and transform
     * @param other The sprite whose values will be copied.
     */
    void operator=(const Sprite &other);
private:
    std::string _assetPath = {};
    Transform _transform = {};
    Color::ColorID _color = {};
};

/**
 * @class Text
 * @details Contains a  text, a path to a font and a @{Transform}
 */
class Text {
public:
    /**
     *  Default constructor
     */
    Text() = default;
    
    /**
     *  Base constructor, sets a text and a fontPath if specified, otherwise use default
     */
    Text(const std::string &text, const std::string &fontPath, Color::ColorID color=Color::WHITE);
    /**
     * Copy constructor
     */
    Text(const Text &other);
    
    /**
     * Default destructor
     */
    ~Text() = default;
    
    /**
     * Changes text into new text
     * @param text new text
     */
    void setText(const std::string &text);
    
    /**
     * Get current text value
     * @return text
     */
    const std::string &getText() const;
    
    /**
     * Changes font into new font
     * @param text new text
     */    
    void setFontPath(const std::string &fontPath);
    
    /**
     * Get current font path
     * @return text
     */
    const std::string &getFontPath() const;
    
    /**
     * Get current transform
     * @return transform
     */
    Transform &getTransform();
    
    /**
     * Get current transform as const
     * @return transform
     */
    const Transform &getTransform() const;

    void setColor(Color::ColorID color);

    Color::ColorID getColor() const;
    
    /**
     * Sets its asset text, font, and transform to the `other` text, font and transform
     * @param other The text whose values will be copied.
     */
    void operator=(const Text &text);
private:
    std::string _text;
    std::string _fontPath;
    Transform _transform = {};
    Color::ColorID _colorID;
};

/**
 * @class Rectangle
 * @details Wraps a Rectangle
 */
class Rectangle {
public:
    /**
     * Default constructor
     */
    Rectangle() = default;
    
    /**
     * Copy constructor
     */
    Rectangle(const Rectangle &rectangle);
    
    /**
     * Default deconstructor
     */
    ~Rectangle() = default;
    
    /**
     * Get current transform
     * @return transform
     */
    Transform &getTransform();
    
    /**
     * Get current transform as const
     * @return transform
     */
    const Transform &getTransform() const;

    void setColor(Color::ColorID color);

    Color::ColorID getColor() const;

    void fillRect(bool fill);

    bool isFilled() const;

    /**
     * Sets its transform to the `other` transform
     * @param other The rectangle whose values will be copied.
     */
    void operator=(const Rectangle &rectangle);
private:
    Transform _transform = {};
    Color::ColorID _colorID;
    bool _fill = true;
};

#endif /* !OBJECTS_HPP_ */
