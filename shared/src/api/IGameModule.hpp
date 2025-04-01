#ifndef IGAMEMODULE_HPP_
#define IGAMEMODULE_HPP_

#include "IDisplayModule.hpp"
#include "IModule.hpp"
#include "Inputs.hpp"
#include <vector>

class Listener;

class IGameModule : public IModule {
public:
    IGameModule() = default;
    virtual ~IGameModule() = default;
    /**
     * @brief Change or set the display in runtime
     * @param dsp (@ref IDisplayModule &)
     * -- The displaymodule to set it to  
     * @note It should really change nothing for the game itself
     * It will just change the variable inside the \ref `AGameModule`
     */
    virtual void setDisplay(IDisplayModule &dsp) = 0;
    /**
     * @brief The main update method
     * @note This method will update a single frame and call the
     * necessary functions/methods to draw on the display module.  
     * The core *should* after call @ref IDisplayModule::display
     * @warning Beware that the display *must* be set before calling
     * this method.
     */
    virtual void run() = 0;
    /**
     * @brief The method that stops the game
     * @important plz explain why it is not the destructor
     */
    virtual void stop() = 0;

    /**
     * @brief Return the list of listeners
     * Will be used to dispatch the events to those listeners.
     */
    virtual std::vector<Listener *> &getGameListeners() = 0;
};

#endif /* !IGAMEMODULE_HPP_ */