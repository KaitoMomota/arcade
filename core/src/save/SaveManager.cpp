#include <filesystem>
#include <cstring>
#include "utils/FileUtils.hpp"
#include "logger/Logger.hpp"
#include "IGameModule.hpp"
#include "save/SaveManager.hpp"

void SaveManager::loadSaves()
{
    std::filesystem::path p(SAVE_FOLDER);

    if (!FileUtils::doesFolderExist(p)) {
        try {
            std::filesystem::create_directories(p);
        } catch (const std::filesystem::filesystem_error& e) {
            LOG_ERR << COULD_NOT_CREATE_SAVE_DIRECTORY << std::endl;
            return;
        }
    }
    for (const auto &entry : std::filesystem::directory_iterator(p))
        this->loadSave(entry.path().string());
}

void SaveManager::saveGame(const IGameModule *game, const std::string &username)
{
    std::filesystem::path p(SAVE_FOLDER + game->getPlugin().getName() + ".data");
    std::ofstream ofs;
    int score = game->getScore();
    struct save_s save = {
        .magicNumber = MAGIC_NUMBER,
        .score = score,
        .playerName = 0
    };

    if (!this->shouldSave(game))
        return;
    std::memset(save.playerName, 0, sizeof(save.playerName));
    std::memcpy(save.playerName, username.c_str(), std::min(username.size(), (std::size_t)PLAYER_NAME_LENGTH));
    if (!FileUtils::doesFolderExist(SAVE_FOLDER)) {
        LOG_ERR << "Could not open save folder, score on " << game->getPlugin()
            .getName() << " will not be saved, sorry :/" << std::endl;
        return;
    }
    ofs = std::ofstream(p, std::ios::binary);
    if (!ofs || ofs.bad()) {
        LOG_ERR << "Could not create save file, score on " << game->getPlugin()
            .getName() << " will not be saved, sorry :/" << std::endl;
        return;
    }
    ofs.write(reinterpret_cast<const char*>(&save), sizeof(save));
    this->saves[game->getPlugin().getName()] = save;
    LOG << "Saved " << p.stem().string() << " with a best score of " << save.score << " by " << username << "! Congrats :D" << std::endl;
}

void SaveManager::loadSave(const std::string &path)
{
    std::filesystem::path p(path);
    std::ifstream ifs(path, std::ios::binary);
    struct save_s save = {};
    std::string playerName;

    if (!FileUtils::doesFileExist(p) || ifs.bad()) {
        LOG_ERR << "Could not open save file " << p << ", score will be discarded." << std::endl;
        return;
    }
    ifs.read(reinterpret_cast<char*>(&save), sizeof(save));
    if (save.magicNumber != MAGIC_NUMBER) {
        LOG_ERR << "Save " << p.filename() << " is not a valid save, score will be discarded." << std::endl;
        return;
    }
    playerName = std::string(save.playerName);
    LOG << "Loaded save " << p.stem().string() << " with a best score of " << save.score << " by " << playerName << std::endl;
    this->saves[p.stem().string()] = save;
}

bool SaveManager::shouldSave(const IGameModule *game) const
{
    const save_t *save = this->getSave(game->getPlugin().getName());

    return game->getScore() > (save ? save->score : 0);
}

const save_t *SaveManager::getSave(const std::string &gameName) const
{
    auto save = this->saves.find(gameName);

    return save == this->saves.end() ? nullptr : &save->second;
}
