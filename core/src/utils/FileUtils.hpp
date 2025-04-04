#ifndef FILEUTILS_HPP_
    #define FILEUTILS_HPP_

    #include <filesystem>
    #include <fstream>
    #include <string>

class FileUtils {
    public:
        static bool doesFileExist(const std::string &path) {
            std::ifstream ifs(path);
            std::filesystem::path p(path);

            return ifs && ifs.is_open() && std::filesystem::exists(p) && std::filesystem::is_regular_file(p);
        }

        static bool doesFolderExist(const std::string &path) {
            return std::filesystem::exists(path) && std::filesystem::is_directory(path);
        }
};

#endif /* !FILEUTILS_HPP_ */
