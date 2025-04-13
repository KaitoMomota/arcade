#ifndef IGAMEMODULE_HPP_
#define IGAMEMODULE_HPP_

#include "IModule.hpp"
#include "Inputs.hpp"
#include "Color.hpp"
#include <vector>
#include <map>

class IDisplayModule;
class Listener;

class IGameModule : public IModule {
public:
    IGameModule() = default;
    virtual ~IGameModule() = default;

    /**
     * @brief Start the game, or restart it from the beginning
     */
    virtual void init() = 0;

    /**
     * @brief The main update method
     * @note This method will update a single frame and call the
     * necessary functions/methods to draw on the display module.
     */
    virtual void run(IDisplayModule &dsp) = 0;
    /**
     * @brief Return the grid size
     * Will be used to display positions in a generic manner
     */
    virtual std::pair<std::size_t, std::size_t> getGridSize() = 0;

    /**
     * @brief Return the color palette
     * Will be used to display colors
     */
    virtual std::map<Color::ColorID, Color::color_t> getColorPalette() = 0;

    /**
     * @brief Return the list of listeners
     * Will be used to dispatch the events to those listeners.
     */
    virtual std::vector<Listener *> &getGameListeners() = 0;

    /**
     * @brief Get the score when changing game
     * Will be used to store the best score
     */
    virtual int getScore() const = 0;

    /**
     * @brief Sets the best score of this game
     * Will be used to allow the game to show the best score done
     */
    virtual void setBestScore(int score) = 0;
};

#endif /* !IGAMEMODULE_HPP_ */
