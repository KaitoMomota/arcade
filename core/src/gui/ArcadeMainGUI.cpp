#include <cmath>
#include <fstream>
#include <iostream>
#include "ArcadeCore.hpp"
#include "gui/ArcadeMainGUI.hpp"
#include "logger/Logger.hpp"
#include "gui/Theme.hpp"

#define MARGIN 2
#define HEADER_Y 0.5
#define USERNAME_X 6.2
#define START_Y 19
#define FOOTER_Y 20.8
#define ARROW_X 19.25
#define ARROW_Y 11

ArcadeMainGUI::ArcadeMainGUI(ArcadeCore *core)
    : core(core), games("GAMES", Position(MARGIN, 9.1), Theme::PINK, Aliens::CRAB),
    graphicals("GRAPHICS", Position(21, 9.1), Theme::CYAN, Aliens::SQUID)
{
    this->events.on<KeyPressedEvent>([this](const KeyPressedEvent &event) {
        this->onKeyPressed(event.getKey());
    });
    this->events.on<MouseButtonPressedEvent>([this](const MouseButtonPressedEvent &event) {
        this->onClick(event.getPosition());
    });
    this->events.on<WindowClosedEvent>([this](const WindowClosedEvent &) {
        this->destroy();
    });
}

#include "gui/GuiAssets.hpp"

static void initAsset(const Asset &asset)
{
    std::filesystem::create_directories(asset.path.parent_path());
    std::ofstream _stream(asset.path, std::ios::binary);

    if (!_stream.is_open())
        return;
    _stream.write((char *) asset.data, asset.len);
}

static void initAssets(void)
{
    for (std::size_t i = 0; i < _assetCount; i++)
        initAsset(_assets[i]);
}

void ArcadeMainGUI::init()
{
    initAssets();
    this->graphicals.setModules(this->core->getLoader().getGraphics());
    this->graphicals.select(this->core->getDisplay());
    this->games.setModules(this->core->getLoader().getGames());
    this->open();
}

void ArcadeMainGUI::open()
{
    this->openedAt = std::chrono::steady_clock::now();
    this->setVisible(true);
}

void ArcadeMainGUI::run(IDisplayModule &dsp)
{
    double time = std::chrono::duration<double>(std::chrono::steady_clock::now() - this->openedAt).count();

    this->drawBackground(dsp);
    this->stars.draw(dsp, time);
    this->logo.draw(dsp, time);
    this->drawHeader(dsp, time);
    this->aliens.draw(dsp, time);
    this->games.draw(dsp, this->direction == CursorDirection::LEFT, time);
    this->graphicals.draw(dsp, this->direction == CursorDirection::RIGHT, time);
    this->drawArrow(dsp, time);
    this->drawFooter(dsp, time);
}

std::pair<std::size_t, std::size_t> ArcadeMainGUI::getGridSize()
{
    return std::pair<std::size_t, std::size_t>(MENU_WIDTH, MENU_HEIGHT);
}

std::map<Color::ColorID, Color::color_t> ArcadeMainGUI::getColorPalette()
{
    return Theme::PALETTE;
}

const Plugin &ArcadeMainGUI::getPlugin() const
{
    return pl;
}

void ArcadeMainGUI::update() const
{
    this->core->updateDisplay();
}

int ArcadeMainGUI::getScore() const
{
    return 0;
}

void ArcadeMainGUI::onKeyPressed(ArcadeKey key)
{
    if (key == QUIT_KEY)
        this->destroy();
    else if (this->isVisible())
        this->onMenuKey(key);
    else if (key == GUI_MENU_KEY) {
        this->core->saveGame();
        this->open();
        this->update();
    } else
        this->onGameKey(key);
}

void ArcadeMainGUI::onMenuKey(ArcadeKey key)
{
    switch (key) {
        case ArcadeKey::UP:
            this->getActiveList().moveCursor(-1);
            break;
        case ArcadeKey::DOWN:
            this->getActiveList().moveCursor(1);
            break;
        case ArcadeKey::LEFT:
            this->direction = CursorDirection::LEFT;
            break;
        case ArcadeKey::RIGHT:
            this->direction = CursorDirection::RIGHT;
            break;
        case INJECT_KEY:
            this->inject();
            break;
        case ArcadeKey::BACKSPACE:
            this->username.removeCharacter();
            break;
        default:
            this->username.addCharacter(key);
    }
}

void ArcadeMainGUI::onClick(const Position &position)
{
    if (!this->isVisible())
        return;
    if (this->games.click(position))
        this->direction = CursorDirection::LEFT;
    else if (this->graphicals.click(position))
        this->direction = CursorDirection::RIGHT;
    else if (position.getY() == START_Y)
        this->inject();
}

void ArcadeMainGUI::onGameKey(ArcadeKey key)
{
    if (key == ArcadeKey::R)
        this->restartGame();
    if (key == ArcadeKey::F1)
        this->jumpNextGraphicalModule();
    if (key == ArcadeKey::F2)
        this->jumpNextGameModule();
}

ModuleList &ArcadeMainGUI::getActiveList()
{
    return this->direction == CursorDirection::LEFT ? this->games : this->graphicals;
}

void ArcadeMainGUI::drawBackground(IDisplayModule &dsp)
{
    Rectangle r;
    std::pair<std::size_t, std::size_t> _gridSize = this->getGridSize();

    r.setColor(Color::ColorID::BACKGROUND);
    r.getTransform().getSize().setPosition(_gridSize.first, _gridSize.second);
    dsp.draw(r);
}

void ArcadeMainGUI::drawHeader(IDisplayModule &dsp, double time)
{
    const save_t *save = this->core->getSave(this->games.getSelected()->getPlugin().getName());
    std::string score = save ? Theme::toUpper(save->playerName) + " " + std::to_string(save->score) : "0";

    double scoreX = MENU_WIDTH - MARGIN - score.size() * CHARACTER_WIDTH;

    Theme::drawText(dsp, "PLAYER", MARGIN, HEADER_Y, Theme::NEON);
    this->username.draw(dsp, USERNAME_X, HEADER_Y, time);
    Theme::drawTextRight(dsp, "HI-SCORE", scoreX - 0.6, HEADER_Y, Theme::NEON);
    Theme::drawText(dsp, score, scoreX, HEADER_Y, Theme::TEXT);
}

void ArcadeMainGUI::drawArrow(IDisplayModule &dsp, double time)
{
    bool toRight = this->direction == CursorDirection::LEFT;
    double shift = std::fmod(time, 0.9) < 0.45 ? 0.0 : 0.2;

    Theme::drawSprite(dsp, toRight ? "assets/menu/arrow_right" : "assets/menu/arrow_left",
        ARROW_X + (toRight ? shift : -shift), ARROW_Y, toRight ? Theme::CYAN : Theme::PINK);
}

void ArcadeMainGUI::drawFooter(IDisplayModule &dsp, double time)
{
    if (std::fmod(time, 1.2) < 0.8)
        Theme::drawTextCentered(dsp, "PRESS ENTER TO PLAY", START_Y + 0.4, Theme::TEXT);
    Theme::drawTextCentered(dsp, "F12 QUIT", FOOTER_Y, Theme::MUTED);
}

void ArcadeMainGUI::inject()
{
    IModule *game = this->games.getSelected();
    IModule *graphical = this->graphicals.getSelected();

    this->setVisible(false);
    if (this->core->getUsername() != this->username.getUsername()) {
        this->core->setUsername(this->username.getUsername());
        LOG << "Welcome, user " << this->username.getUsername() << "!" << std::endl;
    }
    this->core->inject(dynamic_cast<IGameModule *>(game), dynamic_cast<IDisplayModule *>(graphical));
    LOG << "Switching to (Game: " << game->getPlugin().getName() << ", Graphics: " <<
        graphical->getPlugin().getName() << ")." << std::endl;
}

void ArcadeMainGUI::destroy()
{
    core->saveGame();
    core->stop();
}

void ArcadeMainGUI::restartGame()
{
    if (!core->getGame())
        return;
    core->saveGame();
    core->getGame()->init();
    this->update();
}

void ArcadeMainGUI::jumpNextGraphicalModule()
{
    this->graphicals.next();
    this->inject();
}

void ArcadeMainGUI::jumpNextGameModule()
{
    this->games.next();
    this->inject();
}
