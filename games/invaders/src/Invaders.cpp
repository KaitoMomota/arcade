#include <algorithm>
#include <fstream>
#include "Invaders.hpp"
#include "InvadersAssets.hpp"

#define WIDTH 28
#define HEIGHT 22
#define SPRITE_WIDTH 2
#define SPRITE_HEIGHT 1.33

#define ALIEN_ROWS 4
#define ALIEN_COLUMNS 8
#define ALIEN_STEP 0.5
#define ALIEN_POINTS 10
#define BOMB_DELAY 1.0
#define BOMB_SPEED 9

#define SHIP_Y 20
#define SHIP_SPEED 13
#define SHOT_SPEED 25
#define SHELTER_Y 17
#define LIVES 3
#define MAX_FRAME_TIME 0.05
#define PAUSE_TIME 0.5

static bool isInside(const Point &point, const Point &pos, double width, double height)
{
    return point.x >= pos.x && point.x < pos.x + width &&
        point.y >= pos.y && point.y < pos.y + height;
}

Invaders::Invaders()
{
    events.on<KeyPressedEvent>([this](const KeyPressedEvent &event) {
        this->onKey(event.getKey(), true);
    });
    events.on<KeyReleasedEvent>([this](const KeyReleasedEvent &event) {
        this->onKey(event.getKey(), false);
    });
    this->init();
}

void Invaders::init()
{
    score = 0;
    lives = LIVES;
    wave = 0;
    ship = (WIDTH - SPRITE_WIDTH) / 2.0;
    this->releaseKeys();
    this->startWave();
}

void Invaders::releaseKeys()
{
    left = false;
    right = false;
    shooting = false;
}

void Invaders::startWave()
{
    wave++;
    direction = 1;
    shots.clear();
    bombs.clear();
    aliens.clear();
    shelters.clear();
    for (int y = 0; y < ALIEN_ROWS; y++)
        for (int x = 0; x < ALIEN_COLUMNS; x++)
            aliens.push_back({{1.0 + x * 3, 2.0 + y * 2}, y < ALIEN_ROWS / 2});
    for (int x = 3; x + 4 < WIDTH; x += 6)
        for (int i = 0; i < 8; i++)
            shelters.push_back({x + i % 4 * 1.0, SHELTER_Y + i / 4 * 1.0});
}

void Invaders::onKey(ArcadeKey key, bool pressed)
{
    if (key == ArcadeKey::LEFT)
        left = pressed;
    if (key == ArcadeKey::RIGHT)
        right = pressed;
    if (key == ArcadeKey::SPACE)
        shooting = pressed;
}

void Invaders::run(IDisplayModule &dsp)
{
    auto now = std::chrono::steady_clock::now();
    double time = std::chrono::duration<double>(now - lastFrame).count();

    lastFrame = now;
    if (time > PAUSE_TIME)
        this->releaseKeys();
    if (!this->isOver())
        this->update(std::min(time, MAX_FRAME_TIME));
    this->draw(dsp);
}

void Invaders::update(double time)
{
    this->moveShip(time);
    this->moveAliens(time);
    this->moveShots(time);
    this->moveBombs(time);
    if (aliens.empty())
        this->startWave();
}

void Invaders::moveShip(double time)
{
    ship += (right - left) * SHIP_SPEED * time;
    ship = std::clamp(ship, 0.0, (double) WIDTH - SPRITE_WIDTH);
    if (shooting && shots.empty())
        shots.push_back({ship + SPRITE_WIDTH / 2.0, SHIP_Y});
}

void Invaders::moveAliens(double time)
{
    bool border = false;

    stepTimer += time * (0.8 + 0.2 * wave);
    if (stepTimer < 0.05 + 0.02 * aliens.size())
        return;
    stepTimer = 0;
    frame = !frame;
    for (const Alien &alien : aliens) {
        double next = alien.pos.x + direction * ALIEN_STEP;

        border = border || next < 0 || next + SPRITE_WIDTH > WIDTH;
    }
    for (Alien &alien : aliens) {
        if (border)
            alien.pos.y++;
        else
            alien.pos.x += direction * ALIEN_STEP;
        if (alien.pos.y >= SHELTER_Y)
            lives = 0;
    }
    if (border)
        direction = -direction;
}

void Invaders::moveShots(double time)
{
    for (Point &shot : shots)
        shot.y -= SHOT_SPEED * time;
    std::erase_if(shots, [this](const Point &shot) {
        auto alien = std::find_if(aliens.begin(), aliens.end(), [&](const Alien &alien) {
            return isInside(shot, alien.pos, SPRITE_WIDTH, SPRITE_HEIGHT);
        });

        if (alien != aliens.end()) {
            aliens.erase(alien);
            score += ALIEN_POINTS;
            return true;
        }
        return shot.y < 1 || this->hitShelter(shot);
    });
}

void Invaders::moveBombs(double time)
{
    bombTimer += time;
    if (bombTimer > BOMB_DELAY && !aliens.empty()) {
        const Point &pos = aliens[random() % aliens.size()].pos;

        bombs.push_back({pos.x + SPRITE_WIDTH / 2.0, pos.y + 1});
        bombTimer = 0;
    }
    for (Point &bomb : bombs)
        bomb.y += BOMB_SPEED * time;
    std::erase_if(bombs, [this](const Point &bomb) {
        return bomb.y > HEIGHT || this->hitShelter(bomb);
    });
    for (const Point &bomb : bombs)
        if (isInside(bomb, {ship, SHIP_Y}, SPRITE_WIDTH, SPRITE_HEIGHT))
            return this->loseLife();
}

void Invaders::loseLife()
{
    lives--;
    bombs.clear();
    shots.clear();
}

bool Invaders::hitShelter(const Point &point)
{
    auto shelter = std::find_if(shelters.begin(), shelters.end(), [&](const Point &pos) {
        return isInside(point, pos, 1, 1);
    });

    if (shelter == shelters.end())
        return false;
    shelters.erase(shelter);
    return true;
}

void Invaders::draw(IDisplayModule &dsp) const
{
    for (const Point &shelter : shelters)
        this->drawRectangle(dsp, shelter, 1, 1, Color::PURPLE);
    for (const Alien &alien : aliens)
        this->drawSprite(dsp, std::string(alien.squid ? "squid_" : "crab_") + (frame ? "1" : "0"),
            alien.pos, alien.squid ? Color::BLUE : Color::RED);
    for (const Point &shot : shots)
        this->drawRectangle(dsp, {shot.x - 0.1, shot.y}, 0.2, 0.7, Color::WHITE);
    for (const Point &bomb : bombs)
        this->drawRectangle(dsp, {bomb.x - 0.1, bomb.y}, 0.2, 0.7, Color::YELLOW);
    if (!this->isOver())
        this->drawSprite(dsp, "ship", {ship, SHIP_Y}, Color::GREEN);
    else {
        this->drawText(dsp, "GAME OVER", 11.5, 12);
        this->drawText(dsp, "PRESS R TO RESTART", 9, 14);
    }
    this->drawText(dsp, "SCORE " + std::to_string(score), 1, 0.4);
    this->drawText(dsp, "WAVE " + std::to_string(wave), 12, 0.4);
    this->drawText(dsp, "LIVES " + std::to_string(lives), 23, 0.4);
}

void Invaders::drawSprite(IDisplayModule &dsp, const std::string &asset, const Point &pos,
    Color::ColorID color) const
{
    Sprite sprite("assets/invaders/" + asset);

    sprite.setColor(color);
    sprite.getTransform().getPosition().setPosition(pos.x, pos.y);
    sprite.getTransform().getSize().setPosition(SPRITE_WIDTH, SPRITE_HEIGHT);
    dsp.draw(sprite);
}

void Invaders::drawRectangle(IDisplayModule &dsp, const Point &pos, double width, double height,
    Color::ColorID color) const
{
    Rectangle rectangle;

    rectangle.setColor(color);
    rectangle.getTransform().getPosition().setPosition(pos.x, pos.y);
    rectangle.getTransform().getSize().setPosition(width, height);
    dsp.draw(rectangle);
}

void Invaders::drawText(IDisplayModule &dsp, const std::string &str, double x, double y) const
{
    Text text(str, "assets/minecraft.ttf", Color::WHITE);

    text.getTransform().getPosition().setPosition(x, y);
    text.getTransform().getSize().setPosition(1, 1);
    dsp.draw(text);
}

std::pair<std::size_t, std::size_t> Invaders::getGridSize()
{
    return {WIDTH, HEIGHT};
}

std::map<Color::ColorID, Color::color_t> Invaders::getColorPalette()
{
    return {
        {Color::BACKGROUND, {13, 4, 28, 255}},
        {Color::WHITE, {247, 236, 255, 255}},
        {Color::RED, {246, 96, 255, 255}},
        {Color::BLUE, {70, 232, 255, 255}},
        {Color::GREEN, {124, 255, 107, 255}},
        {Color::YELLOW, {255, 214, 92, 255}},
        {Color::PURPLE, {134, 38, 246, 255}},
    };
}

extern "C" IGameModule *getGame()
{
    std::filesystem::create_directories("assets/invaders");
    for (const Asset &asset : _assets)
        std::ofstream(asset.path, std::ios::binary).write((char *) asset.data, asset.len);
    return new Invaders();
}
