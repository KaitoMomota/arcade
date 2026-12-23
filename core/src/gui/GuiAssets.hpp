#ifndef GUI_ASSETS_HPP_
#define GUI_ASSETS_HPP_

#include <cstddef>
#include <filesystem>

#include "gui/assets/arrow_down_png.h"
#include "gui/assets/arrow_down_txt.h"
#include "gui/assets/arrow_up_png.h"
#include "gui/assets/arrow_up_txt.h"
#include "gui/assets/arrow_left_png.h"
#include "gui/assets/arrow_left_txt.h"
#include "gui/assets/arrow_right_png.h"
#include "gui/assets/arrow_right_txt.h"
#include "gui/assets/crab_0_png.h"
#include "gui/assets/crab_0_txt.h"
#include "gui/assets/crab_1_png.h"
#include "gui/assets/crab_1_txt.h"
#include "gui/assets/squid_0_png.h"
#include "gui/assets/squid_0_txt.h"
#include "gui/assets/squid_1_png.h"
#include "gui/assets/squid_1_txt.h"
#include "gui/assets/minecraft_ttf.h"

struct Asset {
    std::filesystem::path path;
    unsigned char *data;
    unsigned int len;
};

static const Asset _assets[] = {
    {"assets/minecraft.ttf", assets_minecraft_ttf, assets_minecraft_ttf_len},
    {"assets/menu/arrow_down.png", assets_menu_arrow_down_png, assets_menu_arrow_down_png_len},
    {"assets/menu/arrow_down.txt", assets_menu_arrow_down_txt, assets_menu_arrow_down_txt_len},
    {"assets/menu/arrow_up.png", assets_menu_arrow_up_png, assets_menu_arrow_up_png_len},
    {"assets/menu/arrow_up.txt", assets_menu_arrow_up_txt, assets_menu_arrow_up_txt_len},
    {"assets/menu/arrow_left.png", assets_menu_arrow_left_png, assets_menu_arrow_left_png_len},
    {"assets/menu/arrow_left.txt", assets_menu_arrow_left_txt, assets_menu_arrow_left_txt_len},
    {"assets/menu/arrow_right.png", assets_menu_arrow_right_png, assets_menu_arrow_right_png_len},
    {"assets/menu/arrow_right.txt", assets_menu_arrow_right_txt, assets_menu_arrow_right_txt_len},
    {"assets/menu/crab_0.png", assets_menu_crab_0_png, assets_menu_crab_0_png_len},
    {"assets/menu/crab_0.txt", assets_menu_crab_0_txt, assets_menu_crab_0_txt_len},
    {"assets/menu/crab_1.png", assets_menu_crab_1_png, assets_menu_crab_1_png_len},
    {"assets/menu/crab_1.txt", assets_menu_crab_1_txt, assets_menu_crab_1_txt_len},
    {"assets/menu/squid_0.png", assets_menu_squid_0_png, assets_menu_squid_0_png_len},
    {"assets/menu/squid_0.txt", assets_menu_squid_0_txt, assets_menu_squid_0_txt_len},
    {"assets/menu/squid_1.png", assets_menu_squid_1_png, assets_menu_squid_1_png_len},
    {"assets/menu/squid_1.txt", assets_menu_squid_1_txt, assets_menu_squid_1_txt_len}
};
static const std::size_t _assetCount = sizeof(_assets) / sizeof(*_assets);

#endif /* GUI_ASSETS_HPP_ */
