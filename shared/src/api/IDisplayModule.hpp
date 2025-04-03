#ifndef IDISPLAYMODULE_HPP_
#define IDISPLAYMODULE_HPP_

#include <queue>
#include <map>
#include "IModule.hpp"
#include "Objects.hpp"
#include "Events.hpp"

#include "../render_obj/Color.hpp"

/**
 * @class IDisplayModule
 * @details Class returned by every Arcade Display Library,
 * used to abstract libraries draw functions
 */
class IDisplayModule : public IModule {
public:
    /**
     * Default constructor
     */
    IDisplayModule() = default;
    
    /**
     * Default virtual constructor
     */
    virtual ~IDisplayModule() = default;
    
    /**
     * Creates a window with width x and height y
     * @param x width
     * @param y height
     */
    virtual void init(int x, int y) = 0;
    
    /**
     * Clears the window
     */
    virtual void clear() = 0;
    
    /**
     * Allows to draw a \ref Sprite "Sprite" class
     * @param sprite The sprite to draw
     */
    virtual void draw(const Sprite &sprite) = 0;
    
    /**
     * Allows to draw a \ref Text "Text" class
     * @param text The text to draw
     */
    virtual void draw(const Text &text) = 0;
    
    /**
     * Allows to draw a \ref Rectangle "rectangle" class
     * @param rectangle The sprite to draw
     */
    virtual void draw(const Rectangle &rectangle) = 0;
    
    /**
     * @brief Updates the window  
     * This function will display everything that was drawed.  
     * Think of it like flushing the screen buffer
     * @note eg. in CSFML : equivalent to sfRenderWindow_display
     */
    virtual void display() = 0;
    
    /**
     * Destroys the current window
     */
    virtual void destroy() = 0;

    /**
     * Return the list of triggered library event into @{IEvent}
     * @return The list of triggered events as @{IEvent}
     */
    virtual std::queue<IEvent *> pollEvents() = 0;


    /**
     * @brief Maps an ArcadeKey to a key code
     * @return ArcadeKe
     */
    virtual ArcadeKey getArcadeKeyByKeyCode(int keyCode) = 0;

    /**
     * @brief set the grid size
     * @param x the number of cells in the width
     * @param y the number of cells in the height
     * @note this method should be called by the game
     */
    virtual void setGridSize(std::size_t x, std::size_t y) = 0;

    virtual void setColorPalette(const std::map<Color::ColorID, Color::color_t>
                                 &colorPalette) = 0;
};

#endif /* !IDISPLAYMODULE_HPP_ */
