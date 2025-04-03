#ifndef LOGGER_HPP_
    #define LOGGER_HPP_

    #include <chrono>
    #include <iostream>
    #include <format>

    #define LOG std::cout << "[Arcade Core] [" << std::format("{:%d/%m/%Y %H:%M:%S}", floor<std::chrono::seconds>(std::chrono::system_clock::now())) << "] [*] "
    #define LOG_ERR std::cerr << "[Arcade Core] [" << std::format("{:%d/%m/%Y %H:%M:%S}", floor<std::chrono::seconds>(std::chrono::system_clock::now())) << "] [!] "

#endif /* !LOGGER_HPP_ */
