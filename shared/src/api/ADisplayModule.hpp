#ifndef ADISPLAYMODULE_HPP_
#define ADISPLAYMODULE_HPP_

#include "Color.hpp"
#include "IDisplayModule.hpp"
#include <cstddef>
#include <map>
#include <utility>

class ADisplayModule : public IDisplayModule
{
public:
    ADisplayModule();

    //void draw(const Sprite &sprite);
    //void draw(const Text &text);
    //void draw(const Rectangle &rectangle);

    // I cannot do draw as I would need to template this class

    void setGridSize(std::size_t x, std::size_t y);
    void setColorPalette(const std::map<Color::ColorID, Color::color_t>
                         &colorPalette);
protected:
    std::pair<std::size_t, std::size_t> _gridSize;
    std::map<Color::ColorID, Color::color_t> _colorPaletteMap;
    /**
     * @brief Loads a color palette
     * For example, in ncurses, calls @ref init_pair
     */
    virtual void loadColorPalette(void) = 0;

    /**
     * @brief Maps an ArcadeKey to a key code
     * @return ArcadeKe
     */
    virtual ArcadeKey getArcadeKeyByKeyCode(int keyCode) = 0;
};

#endif /* ADISPLAYMODULE_HPP_ */
