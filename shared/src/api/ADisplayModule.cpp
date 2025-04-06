#include "ADisplayModule.hpp"
#include <cstddef>

ADisplayModule::ADisplayModule() {}

void ADisplayModule::setGridSize(std::size_t x, std::size_t y)
{
    this->_gridSize = {x, y};
}

void ADisplayModule::setColorPalette(const std::map<Color::ColorID,
                                     Color::color_t> &colorPalette)
{
    this->_colorPaletteMap = colorPalette;
    this->loadColorPalette();
}
