#ifndef GUI_ASSETS_HPP_
#define GUI_ASSETS_HPP_

#include <cstddef>
#include <filesystem>

#include "gui/assets/minecraft_ttf.h"

struct Asset {
    std::filesystem::path path;
    unsigned char *data;
    unsigned int len;
};

static const Asset _assets[] = {
    {"assets/minecraft.ttf", assets_minecraft_ttf, assets_minecraft_ttf_len}
};
static const std::size_t _assetCount = sizeof(_assets) / sizeof(*_assets);

#endif /* GUI_ASSETS_HPP_ */
