#ifndef ARCADECORE_HPP_
    #define ARCADECORE_HPP_

    #define LIBRARY_FOLDER "lib"

    #include "EventManager.hpp"
    #include "IDisplayModule.hpp"
    #include "IGameModule.hpp"
    #include "loader/ArcadeLoader.hpp"

class ArcadeCore {
    public:
        ArcadeLoader &getLoader() {
            return this->l;
        }

        void setGraphics(IDisplayModule *dsp) {
            this->resetGraphics();
            this->currentDisplay = dsp;
        }

        void setGame(IGameModule *game) {
            this->resetGame();
            this->currentGame = game;
            eventManager.registerGameListeners(game);
        }

        void injectModule(IModule *m) {
            IDisplayModule *dsp = dynamic_cast<IDisplayModule *>(m);
            IGameModule *game = dynamic_cast<IGameModule *>(m);

            if(dsp)
                this->setGraphics(dsp);
            if (game)
                this->setGame(game);
        }

        void resetGame() {
            if (this->currentGame) {
                for (Listener *l : this->currentGame->getGameListeners())
                    this->eventManager.unregisterListener(l);
                if (this->currentDisplay)
                    this->currentGame->stop(*this->currentDisplay);
            }
            this->currentGame = nullptr;
        }

        void resetGraphics() {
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
