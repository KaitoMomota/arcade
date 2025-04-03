#include <iostream>
#include "loader/ArcadeLoader.hpp"

int main(void)
{
    ArcadeLoader *l;

    l->loadLibrary("lib/arcade_minesweeper.so");
    std::cout << "Hello, Marvin!" << std::endl;
    return 1;
}
