# Arcade

A small arcade platform in C++20. The core knows nothing about the games or the graphics libraries, it loads them at runtime from `lib/`. We can switch the graphics library in the middle of a game and keep playing the same game.

![Demo](doc/demo.gif)

The same game in a terminal with ncurses:

![Demo with ncurses](doc/demo_ncurses.gif)

The classes are documented here: [kaitomomota.github.io/arcade](https://kaitomomota.github.io/arcade/)

## Team

| | |
| --- | --- |
| Core, menu, SDL2, Allegro 5 | [KaitoMomota](https://github.com/KaitoMomota) |
| Minesweeper, ncurses | [ManiGillier](https://github.com/ManiGillier) |

The first version of the interfaces in `shared/` was designed with another team, so we could run their games on our core and they could run ours.

## Build

On Ubuntu:

```sh
sudo apt install g++ make libncurses-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev liballegro5-dev liballegro-image5-dev liballegro-ttf5-dev
make
./arcade lib/arcade_sdl2.so
```

The other libraries are `lib/arcade_allegro5.so` and `lib/arcade_ncurses.so`.

## Controls

| Key | |
| --- | --- |
| Arrows, `Enter` or mouse | choose a game and a library in the menu |
| Letters, `Backspace` | change the player name in the menu |
| `F1` | next graphics library |
| `F2` | next game |
| `R` | restart the game |
| `Escape` | back to the menu |
| `F12` | quit |

In the minesweeper, left click reveals a cell and right click puts a flag.

## How it works

Each library exports one C function, `getGraphics` or `getGame`. The core opens the file with `dlopen`, looks for these symbols and gets an `IDisplayModule` or an `IGameModule`.

Games draw sprites, texts and rectangles on a grid, never in pixels. Each graphics library converts the grid to its own window, that is why the same game works in a terminal. The menu is drawn the same way and fits in a 80x24 terminal.

Events go the other way: the library creates them and the core sends them to the game. A game registers a function for each type of event it needs:

```cpp
events.on<KeyPressedEvent>([this](const KeyPressedEvent &event) {
    if (event.getKey() == ArcadeKey::SPACE)
        this->jump();
});
```

To add your own game or library, read [ADD_CONTENT.md](doc/ADD_CONTENT.md).
