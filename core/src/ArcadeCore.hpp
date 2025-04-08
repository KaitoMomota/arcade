#ifndef ARCADECORE_HPP_
    #define ARCADECORE_HPP_

    #define LIBRARY_FOLDER "lib"

    #include "EventManager.hpp"
    #include "IDisplayModule.hpp"
    #include "IGameModule.hpp"
    #include "loader/ArcadeLoader.hpp"

    #define WINDOW_X 1400
    #define WINDOW_Y 600

class ArcadeCore {
    public:
        ArcadeLoader &getLoader() {
            return this->l;
        }

        void setGraphics(IDisplayModule *dsp) {
            this->resetGraphics();
            this->currentDisplay = dsp;
            dsp->init(WINDOW_X, WINDOW_Y);
        }

        void setGame(IGameModule *game) {
            this->resetGame();
            this->currentGame = game;
            eventManager.registerGameListeners(game);
            game->init();
        }

        void inject(IGameModule *g, IDisplayModule *d) {
            std::pair<int, int> gridSize;

            if (g && g != this->currentGame)
                this->setGame(g);
            if (d && d != this->currentDisplay)
                this->setGraphics(d);
            if (this->currentGame && this->currentDisplay) {
                gridSize = this->currentGame->getGridSize();
                this->currentDisplay->setColorPalette(this->currentGame->getColorPalette());
                this->currentDisplay->setGridSize(gridSize.first, gridSize.second);
            }
        }

        void resetGame() {
            if (this->currentGame) {
                for (Listener *l : this->currentGame->getGameListeners())
                    this->eventManager.unregisterListener(l);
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

        IGameModule *getGame() {
            return this->currentGame;
        }

        IDisplayModule *getDisplay() {
            return this->currentDisplay;
        }

        EventManager &getEventManager() {
            return this->eventManager;
        }

    private:
        EventManager eventManager;
        ArcadeLoader l;
        IGameModule *currentGame = nullptr;
        IDisplayModule *currentDisplay = nullptr;
};

#endif /* !ARCADECORE_HPP_ */
