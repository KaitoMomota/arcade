#ifndef GUI_HPP_
    #define GUI_HPP_

    #include "IGameModule.hpp"

class GUI : public IGameModule {
public:
    /**
     * @brief Set the visibility of the GUI menu
     * TRUE : Set the GUI to visible (should display the GUI)
     * FALSE : Set the GUI to invisible (should display the selected GAME)
     * @note Will modify the event managing and which game (GUI included)
     * is rendered.
     */
    void setVisible(bool visible);
    /**
     * @brief returns the visibility state
     */
    bool isVisible() const;
private:
    bool _visible = false;
};

#endif /* !GUI_HPP_ */
