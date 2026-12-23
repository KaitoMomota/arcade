# Arcade

We made this arcade in C++ to play the same games with different graphics libraries: SDL2, Allegro 5 and even ncurses in the terminal. We can change the library in the middle of a game with `F1` and the game continues.

![Demo](doc/demo.gif)

With ncurses:

![Demo with ncurses](doc/demo_ncurses.gif)

There are two games for now, Space Invaders and a minesweeper. The games and the graphics libraries are all `.so` files loaded from the `lib` folder, so to add a new one we don't touch the core. If you want to make yours, read [ADD_CONTENT.md](doc/ADD_CONTENT.md). The doc of the classes is [here](https://kaitomomota.github.io/arcade/).

## Team

- [KaitoMomota](https://github.com/KaitoMomota): core, menu, SDL2, Allegro 5, Space Invaders
- [ManiGillier](https://github.com/ManiGillier): minesweeper, ncurses

We made the first interfaces with another team, to be able to run their games on our arcade and ours on theirs.

## Build

On Ubuntu 24.04 or newer (it needs g++ 13):

```sh
sudo apt install g++ make libncurses-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev liballegro5-dev liballegro-image5-dev liballegro-ttf5-dev
make
./arcade
```

It starts with SDL2. To start with another library, give its path: `./arcade lib/arcade_ncurses.so`.

## Controls

| Key | |
| --- | --- |
| `F1` | next library |
| `F2` | next game |
| `R` | restart |
| `Escape` | menu |
| `F12` | quit |

In the menu, use the arrows and `Enter`, or the mouse. You can type your name for the scores.

Space Invaders: left and right to move, `Space` to shoot.

Minesweeper: left click to open a cell, right click to put a flag.
