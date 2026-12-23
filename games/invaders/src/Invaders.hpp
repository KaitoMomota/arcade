#ifndef INVADERS_HPP_
#define INVADERS_HPP_

#include <chrono>
#include <random>
#include <string>
#include <vector>
#include "IDisplayModule.hpp"
#include "IGameModule.hpp"

struct Point {
    double x;
    double y;
};

struct Alien {
    Point pos;
    bool squid;
};

class Invaders : public IGameModule {
public:
    Invaders();

    void init();
    void run(IDisplayModule &dsp);
    std::pair<std::size_t, std::size_t> getGridSize();
    std::map<Color::ColorID, Color::color_t> getColorPalette();
    int getScore() const { return score; }
    void setBestScore(int) {}
    const Plugin &getPlugin() const { return pl; }
private:
    void onKey(ArcadeKey key, bool pressed);
    void releaseKeys();
    void startWave();
    void update(double time);
    void moveShip(double time);
    void moveAliens(double time);
    void moveShots(double time);
    void moveBombs(double time);
    void loseLife();
    bool hitShelter(const Point &point);
    bool isOver() const { return lives == 0; }
    void draw(IDisplayModule &dsp) const;
    void drawSprite(IDisplayModule &dsp, const std::string &asset, const Point &pos,
        Color::ColorID color) const;
    void drawRectangle(IDisplayModule &dsp, const Point &pos, double width, double height,
        Color::ColorID color) const;
    void drawText(IDisplayModule &dsp, const std::string &str, double x, double y) const;

    Plugin pl = Plugin("Space Invaders", "1.0", "KaitoMomota", "");
    std::mt19937 random{std::random_device{}()};
    std::chrono::steady_clock::time_point lastFrame;

    std::vector<Alien> aliens;
    std::vector<Point> shelters;
    std::vector<Point> shots;
    std::vector<Point> bombs;
    double ship = 0;
    bool left = false;
    bool right = false;
    bool shooting = false;

    double direction = 1;
    double stepTimer = 0;
    double bombTimer = 0;
    bool frame = false;

    int score = 0;
    int lives = 0;
    int wave = 0;
};

#endif /* INVADERS_HPP_ */
