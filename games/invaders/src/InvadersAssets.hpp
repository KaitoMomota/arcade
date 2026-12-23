#ifndef INVADERS_ASSETS_HPP_
#define INVADERS_ASSETS_HPP_

#include <filesystem>

#include "assets/crab_0_png.h"
#include "assets/crab_0_txt.h"
#include "assets/crab_1_png.h"
#include "assets/crab_1_txt.h"
#include "assets/squid_0_png.h"
#include "assets/squid_0_txt.h"
#include "assets/squid_1_png.h"
#include "assets/squid_1_txt.h"
#include "assets/ship_png.h"
#include "assets/ship_txt.h"

struct Asset {
    std::filesystem::path path;
    unsigned char *data;
    unsigned int len;
};

static const Asset _assets[] = {
    {"assets/invaders/crab_0.png", assets_invaders_crab_0_png, assets_invaders_crab_0_png_len},
    {"assets/invaders/crab_0.txt", assets_invaders_crab_0_txt, assets_invaders_crab_0_txt_len},
    {"assets/invaders/crab_1.png", assets_invaders_crab_1_png, assets_invaders_crab_1_png_len},
    {"assets/invaders/crab_1.txt", assets_invaders_crab_1_txt, assets_invaders_crab_1_txt_len},
    {"assets/invaders/squid_0.png", assets_invaders_squid_0_png, assets_invaders_squid_0_png_len},
    {"assets/invaders/squid_0.txt", assets_invaders_squid_0_txt, assets_invaders_squid_0_txt_len},
    {"assets/invaders/squid_1.png", assets_invaders_squid_1_png, assets_invaders_squid_1_png_len},
    {"assets/invaders/squid_1.txt", assets_invaders_squid_1_txt, assets_invaders_squid_1_txt_len},
    {"assets/invaders/ship.png", assets_invaders_ship_png, assets_invaders_ship_png_len},
    {"assets/invaders/ship.txt", assets_invaders_ship_txt, assets_invaders_ship_txt_len}
};

#endif /* INVADERS_ASSETS_HPP_ */
