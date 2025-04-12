#ifndef ARCADECORE_HPP_
    #define ARCADECORE_HPP_

    #define LIBRARY_FOLDER "lib"

    // Errors
    #define NO_ARGS "Need to specify the graphical library to start the arcade" \
        " core with. ./arcade <library_path>"
    #define TOO_MUCH_ARGS "You specified too much arguments, you only need to" \
        " specify the graphical library you want to run with." \
        " ./arcade <library_path>"
    #define BAD_LAUNCH_TIME_GRAPHICAL_LIBRARY "Specified graphical library" \
        " to start the arcade core with was erroneous, aborting.."
    #define COULD_NOT_LOAD_MINIMUM "Loader could not load the required " \
        " minimum libraries to start, needed one game library and one " \
        " display library. Aborting.."
    #define LAUNCH_TIME_GRAPHICAL_LIBRARY_IS_GAME "Specified graphical " \
        " to start the arcade core with was a game module, specify a " \
        " graphical module, aborting.."
    #define FOUND_LAUNCH_TIME_LIBRARY "Found specified launch library"

    #include "EventManager.hpp"
    #include "IDisplayModule.hpp"
    #include "IGameModule.hpp"
    #include "loader/ArcadeLoader.hpp"
    #include "gui/ArcadeMainGUI.hpp"
    #include "save/SaveManager.hpp"

    #define WINDOW_X 1600
    #define WINDOW_Y 900

// x and y are number of grid cell (gridSize)
inline std::size_t getOptimalGridMultiplier(const std::size_t x, const std::size_t y)
{
  std::size_t max_x = WINDOW_X / x;
  std::size_t max_y = WINDOW_Y / y;

  return std::min(max_x, max_y);
}

class ArcadeCore {
    public:
        ArcadeLoader &getLoader() {
            return this->l;
        }

        ~ArcadeCore() {
            delete this->mainGui;
        }

        void setGraphics(IDisplayModule *dsp) {
            this->resetGraphics();
            this->currentDisplay = dsp;
            dsp->init(WINDOW_X, WINDOW_Y);
        }

        void setGame(IGameModule *game) {
            GUI *gui = dynamic_cast<GUI *>(game);

            this->resetGame();
            this->currentGame = game;
            if (gui)
                eventManager.registerGuiListeners(gui);
            else
                eventManager.registerGameListeners(game);
            game->init();
        }

        void inject(IGameModule *g, IDisplayModule *d) {
            if (g && g != this->currentGame)
                this->setGame(g);
            if (d && d != this->currentDisplay)
                this->setGraphics(d);
            this->updateDisplay();
        }

        void updateDisplay() {
            std::pair<std::size_t, std::size_t> gridSize;
            std::size_t mul = 0;

            if (mainGui->isVisible() && this->currentDisplay) {
                gridSize = this->mainGui->getGridSize();
                mul = getOptimalGridMultiplier(gridSize.first, gridSize.second);
                this->currentDisplay->setColorPalette(this->mainGui->
                                                      getColorPalette());
                this->currentDisplay->setGridSize(gridSize.first, gridSize.second);
                this->currentDisplay->setWindowSize(gridSize.first * mul, gridSize.second * mul);
                return;
            }
            if (this->currentGame && this->currentDisplay) {
                gridSize = this->currentGame->getGridSize();
                mul = getOptimalGridMultiplier(gridSize.first, gridSize.second);
                this->currentDisplay->setColorPalette(this->currentGame->
                                                      getColorPalette());
                this->currentDisplay->setGridSize(gridSize.first, gridSize.second);
                this->currentDisplay->setWindowSize(gridSize.first * mul, gridSize.second * mul);
            }
        }

        void saveGame() {
            GUI *gui = nullptr;

            if (this->currentGame) {
                gui = dynamic_cast<GUI *>(this->currentGame);
                if (gui)
                    return;
                this->saveManager.saveGame(this->currentGame, this->username);
            }
        }

        void loadSaves() {
            this->saveManager.loadSaves();
        }

        void resetGame() {
            GUI *gui = nullptr;

            if (this->currentGame) {
                gui = dynamic_cast<GUI *>(gui);
                if (gui)
                    this->eventManager.unregisterGuiListeners(gui);
                else
                    this->eventManager.unregisterGameListeners(this->currentGame);
                this->saveGame();
            }
            this->currentGame = nullptr;
        }

        void resetGraphics() {
            if (this->currentDisplay)
                this->currentDisplay->destroy();
            this->currentDisplay = nullptr;
        }

        bool canPlay() const {
            return this->currentGame && this->currentDisplay;
        }

        void setUsername(std::string username) {
            this->username = username;
        }

        std::string getUsername() {
            return this->username;
        }

        IGameModule *getGame() {
            return this->currentGame;
        }

        IDisplayModule *getDisplay() {
            return this->currentDisplay;
        }

        EventManager &getEventManager() {
            return this->eventManager;
        }

        ArcadeMainGUI *getMainGUI() {
            return this->mainGui;
        }

    private:
        std::string username = "";
        ArcadeMainGUI *mainGui = new ArcadeMainGUI(this);
        EventManager eventManager;
        ArcadeLoader l;
        SaveManager saveManager;
        IGameModule *currentGame = nullptr;
        IDisplayModule *currentDisplay = nullptr;
};

#endif /* !ARCADECORE_HPP_ */
