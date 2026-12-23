#include <algorithm>
#include <fstream>
#include <iostream>
#include "ArcadeCore.hpp"
#include "gui/ArcadeMainGUI.hpp"
#include "logger/Logger.hpp"
#include "gui/components/ModuleSelectionButton.hpp"

ArcadeMainGUI::ArcadeMainGUI(ArcadeCore *core)
{
    this->core = core;
    this->events.on<KeyPressedEvent>([this](const KeyPressedEvent &event) {
        this->onKeyPressed(event.getKey());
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
    std::vector<IModule *> displays = this->core->getLoader().getGraphics();
    auto current = std::find(displays.begin(), displays.end(), this->core->getDisplay());

    initAssets();
    if (current != displays.end())
        this->graphicalCursor = current - displays.begin();
    this->createButtons();
    this->createInputTextBoxes();
    this->setVisible(true);
    if (!this->graphicals.empty())
        graphicals[graphicalCursor].setColor(Color::RED);
    if (!this->games.empty())
        games[0].setColor(Color::RED);
}

void ArcadeMainGUI::run(IDisplayModule &dsp)
{
    this->drawBackground(dsp);
    for (ModuleSelectionButton &btn : this->graphicals)
        btn.draw(dsp);
    for (ModuleSelectionButton &btn : this->games)
        btn.draw(dsp);
    for (UsernameInput &input : this->inputs)
        input.draw(dsp);
}

std::pair<std::size_t, std::size_t> ArcadeMainGUI::getGridSize()
{
    return std::pair<std::size_t, std::size_t>(70, 30);
}

std::map<Color::ColorID, Color::color_t> ArcadeMainGUI::getColorPalette()
{
    return this->colorPalette;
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
    else if (key == GUI_MENU_KEY) {
        this->setVisible(true);
        this->update();
    } else if (this->isVisible())
        this->onMenuKey(key);
    else
        this->onGameKey(key);
}

void ArcadeMainGUI::onMenuKey(ArcadeKey key)
{
    switch (key) {
        case ArcadeKey::UP:
            this->moveCursor(-1);
            break;
        case ArcadeKey::DOWN:
            this->moveCursor(1);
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
        default:
            this->onInputKey(key);
    }
}

void ArcadeMainGUI::onInputKey(ArcadeKey key)
{
    for (UsernameInput &input : this->inputs) {
        if (key == ArcadeKey::COMMA)
            input.toggleCaps();
        else if (key == ArcadeKey::BACKSPACE)
            input.removeCharacter();
        else
            input.addCharacter(key);
    }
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

void ArcadeMainGUI::moveCursor(int offset)
{
    bool isLeft = this->direction == CursorDirection::LEFT;
    std::vector<ModuleSelectionButton> &btns = isLeft ? this->graphicals : this->games;
    std::size_t &cursor = isLeft ? this->graphicalCursor : this->gameCursor;

    if (cursor + offset >= btns.size())
        return;
    btns[cursor].setColor(Color::ColorID::PURPLE);
    cursor += offset;
    btns[cursor].setColor(Color::ColorID::RED);
}

void ArcadeMainGUI::drawBackground(IDisplayModule &dsp)
{
    Rectangle r;
    std::pair<std::size_t, std::size_t> _gridSize = this->getGridSize();

    r.setColor(Color::ColorID::WHITE);
    r.getTransform().getSize().setPosition(_gridSize.first, _gridSize.second);
    dsp.draw(r);
}

void ArcadeMainGUI::inject()
{
    std::vector<IModule *> games = core->getLoader().getGames();
    std::vector<IModule *> graphics = core->getLoader().getGraphics();

    this->setVisible(false);
    if (!this->inputs.empty()) {
        this->core->setUsername(inputs[0].getUsername());
        LOG << "Welcome, user " << inputs[0].getUsername() << "!" << std::endl;
        this->inputs.clear();
    }
    core->inject((IGameModule *) games[gameCursor], (IDisplayModule *) graphics[graphicalCursor]);
    LOG << "Switching to (Game: " << games[gameCursor]->getPlugin().getName() << ", Graphics: " <<
        graphics[graphicalCursor]->getPlugin().getName() << ")." << std::endl;
}

void ArcadeMainGUI::destroy()
{
    core->saveGame();
    core->stop();
}

void ArcadeMainGUI::restartGame()
{
    if (core->getGame())
        core->getGame()->init();
}

void ArcadeMainGUI::jumpNextGraphicalModule()
{
    std::vector<ModuleSelectionButton> &btns = this->graphicals;
    if (btns.size() < 1)
        return;
    this->graphicalCursor = graphicalCursor + 1 >= btns.size() ? 0 : graphicalCursor + 1;
    this->inject();
}

void ArcadeMainGUI::jumpNextGameModule()
{
    std::vector<ModuleSelectionButton> &btns = this->games;
    if (btns.size() < 1)
        return;
    this->gameCursor = gameCursor + 1 >= btns.size() ? 0 : gameCursor + 1;
    this->inject();
}

void ArcadeMainGUI::createButtons()
{
    Position p(10, 5);
    Size s(20, 3);
    int graphicalCount = 0;
    int gameCount = 0;

    this->graphicals.clear();
    this->games.clear();
    for (IModule *m : this->core->getLoader().getGraphics()) {
        this->graphicals.push_back(ModuleSelectionButton(m, p, s,
            Color::ColorID::PURPLE, graphicalCount));
        p += Position(0, 5);
        graphicalCount++;
    }
    p = Position(40, 5);
    for (IModule *m : this->core->getLoader().getGames()) {
        this->games.push_back(ModuleSelectionButton(m, p, s,
            Color::ColorID::PURPLE, gameCount));
        p += Position(0, 5);
        gameCount++;
    }
}

void ArcadeMainGUI::createInputTextBoxes()
{
    Position p(30, 0);
    Size s(10, 3);

    this->inputs.push_back(UsernameInput(p, s, Color::ColorID::BLACK));
}
