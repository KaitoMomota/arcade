#ifndef IGAMEMODULE_HPP_
#define IGAMEMODULE_HPP_

#include "IModule.hpp"
#include "Inputs.hpp"
#include <vector>

class IDisplayModule;
class Listener;

class IGameModule : public IModule {
public:
    IGameModule() = default;
    virtual ~IGameModule() = default;

    /**
     * @brief The main update method
     * @note This method will update a single frame and call the
     * necessary functions/methods to draw on the display module.
     */
    virtual void run(IDisplayModule &dsp) = 0;
    /**
     * @brief The method that stops the game
     * @important plz explain why it is not the destructor
     */
    virtual void stop(IDisplayModule &dsp) = 0;

    /**
     * @brief Return the list of listeners
     * Will be used to dispatch the events to those listeners.
     */
    virtual std::vector<Listener *> &getGameListeners() = 0;
};

#endif /* !IGAMEMODULE_HPP_ */
