#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include "IGameModule.hpp"
#include "IModule.hpp"
#include "MinesweeperGame.hpp"

class Minesweeper : IGameModule {
public:
    void run(IDisplayModule &dsp);
    void stop(IDisplayModule &dsp) { (void) dsp; }
    std::vector<Listener *> &getGameListeners() { return _listeners; }
    const Plugin &getPlugin() const { return pl; }
private:
    Plugin pl = Plugin("Minesweeper", "0.0.1", "Mani Gillier", "");
    std::vector<Listener *> _listeners = {};

    MinesweeperGame game = {};
};

#endif /* MINESWEEPER_HPP_ */
