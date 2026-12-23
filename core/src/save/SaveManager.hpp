#ifndef SAVEMANAGER_HPP_
    #define SAVEMANAGER_HPP_

    #include "IGameModule.hpp"
    #include <string>
    #include <vector>

    #define SAVE_FOLDER "saves/"
    #define COULD_NOT_CREATE_SAVE_DIRECTORY "Could not create save folder," \
        "saves will be disabled."
    #define MAGIC_NUMBER 0x69727
    #define PLAYER_NAME_LENGTH 8

    typedef struct save_s {
        int magicNumber;
        int score;
        char playerName[PLAYER_NAME_LENGTH + 1];
    } save_t;

class SaveManager {
    public:
        SaveManager() = default;
        void loadSaves();
        void saveGame(const IGameModule *game, const std::string &username);
        const save_t *getSave(const std::string &gameName) const;
    private:
        void loadSave(const std::string &path);
        bool shouldSave(const IGameModule *game) const;
        std::map<std::string, struct save_s> saves;
};

#endif /* !SAVEMANAGER_HPP_ */
