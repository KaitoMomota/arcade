# Add a game

1. Copy `games/template` to `games/square`, the name of the folder is the name of your game.
2. In `games/square/Makefile`, put `arcade_square.so` in `NAME` and your `.cpp` files in `LOCAL_SRC` (they go in `games/square/src`).
3. Add `square` to `GAME_LIST` in the Makefile at the root.

Then make a class that inherits from `IGameModule`. Here is a small game where we move a square with the arrows, in `games/square/src/Square.cpp`:

```cpp
#include "IDisplayModule.hpp"
#include "IGameModule.hpp"

class Square : public IGameModule {
public:
    Square() {
        events.on<KeyPressedEvent>([this](const KeyPressedEvent &event) {
            if (event.getKey() == ArcadeKey::LEFT && x > 0)
                x--;
            if (event.getKey() == ArcadeKey::RIGHT && x < 19)
                x++;
        });
    }

    void init() { x = 0; }

    void run(IDisplayModule &dsp) {
        Rectangle square;

        square.setColor(Color::GREEN);
        square.getTransform().getPosition().setPosition(x, 5);
        square.getTransform().getSize().setPosition(1, 1);
        dsp.draw(square);
    }

    std::pair<std::size_t, std::size_t> getGridSize() { return {20, 10}; }

    std::map<Color::ColorID, Color::color_t> getColorPalette() {
        return {
            {Color::BACKGROUND, {0, 0, 0, 255}},
            {Color::GREEN, {124, 255, 107, 255}},
        };
    }

    int getScore() const { return x; }
    const Plugin &getPlugin() const { return plugin; }
private:
    Plugin plugin = Plugin("Square", "1.0", "Your name", "");
    int x = 0;
};

extern "C" IGameModule *getGame()
{
    return new Square();
}
```

The core looks for the function `getGame` in the `.so`, without it the game is not loaded.

- Positions and sizes are in cells of the grid, not in pixels.
- `init` is called at the start and each time the player restarts, so reset everything there.
- `run` is called at each frame.
- The other events are in `shared/src/event/Events.hpp` (key released, mouse...).
- For a `Sprite`, give the path without the extension. SDL2 and Allegro load the `.png`, ncurses loads the `.txt`, so you need both.

Run `make` and your game is in the menu.

# Add a graphics library

It is the same thing in the `graphics` folder:

1. Copy `graphics/template` to `graphics/mylib`.
2. In its Makefile, put `arcade_mylib.so` in `NAME`, your files in `LOCAL_SRC` and the flags of the library in `LDFLAGS` (`-lSDL2` for example).
3. Add `mylib` to `DISPLAY_LIST` in the Makefile at the root.

Your class inherits from `ADisplayModule`, and the function to export is `getGraphics`:

```cpp
extern "C" IDisplayModule *getGraphics()
{
    return new MyLib();
}
```

- `_gridSize` and `_colorPaletteMap` are given by the game, use them to convert the cells to your window.
- `pollEvents` returns the events since the last frame. Create them with `new`, the core deletes them.

The SDL2 one in `graphics/sdl2` is a good example to start from.
