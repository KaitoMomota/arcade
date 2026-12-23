#include "SDLLibrary.hpp"
#include <SDL2/SDL_image.h>

SDLLibrary::SDLLibrary()
{
    return;
}

void SDLLibrary::init(int x, int y)
{
    SDL_Init(SDL_INIT_EVENTS);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();
    this->dsp = SDL_CreateWindow("SDL2",  SDL_WINDOWPOS_CENTERED,  SDL_WINDOWPOS_CENTERED, x, y, SDL_WINDOW_RESIZABLE);
    this->renderer = SDL_CreateRenderer(this->dsp, -1, SDL_RENDERER_ACCELERATED);
    this->width = x;
    this->height = y;
    this->resized = false;
    SDL_RenderSetLogicalSize(this->renderer, x, y);
}

void SDLLibrary::setWindowSize(int x, int y)
{
    if (this->width == x && this->height == y)
        return;
    if (!this->resized) {
        SDL_SetWindowSize(this->dsp, x, y);
        SDL_SetWindowPosition(this->dsp, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
    SDL_RenderSetLogicalSize(this->renderer, x, y);
    this->width = x;
    this->height = y;
}

void SDLLibrary::clear()
{
    Color::color_t &m = this->_colorPaletteMap[Color::BACKGROUND];

    SDL_SetRenderDrawColor(this->renderer, m.r, m.g, m.b, 255);
    SDL_RenderClear(this->renderer); 
}

void SDLLibrary::draw(const Sprite &sprite)
{
    SDL_Texture *txt = this->cache.cacheSprite(sprite, this->renderer);
    const Position &p = sprite.getTransform().getPosition();
    const Size &s = sprite.getTransform().getSize();
    int width = 0;
    int height = 0;
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;
    SDL_Rect dstrect;

    width = this->width * s.getX() / this->_gridSize.first;
    height = this->height * s.getY() / this->_gridSize.second;
    dstrect = (SDL_Rect) {
        .x = (int) xPosition, .y = (int) yPosition, .w = (int) width,
        .h = (int) height, 
    };
    SDL_RenderCopy(this->renderer, txt, NULL, &dstrect);
}

void SDLLibrary::draw(const Text &text)
{
    Text x = text;
    int textWidth = 0;
    int textHeight = 0;
    x.getTransform().getSize().setY(x.getTransform().getSize().getY() * this->height / this->_gridSize.second);
    TTF_Font *f = this->cache.cacheFont(x, renderer);
    Color::color_t &m = this->_colorPaletteMap[text.getColor()];
    SDL_Color textColor = {m.r, m.g, m.b, m.a};
    const Position &p = text.getTransform().getPosition();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;
    SDL_Surface *textSurface = f ? TTF_RenderText_Solid(f, text.getText().c_str(), textColor) : nullptr;
    SDL_Texture *textTexture = textSurface ? SDL_CreateTextureFromSurface(renderer, textSurface) : nullptr;
    SDL_Rect rect;

    SDL_FreeSurface(textSurface);
    if (!textSurface)
        return;
    SDL_QueryTexture(textTexture, NULL, NULL, &textWidth, &textHeight);
    rect = (SDL_Rect) {
        .x = (int) xPosition, .y = (int) yPosition, .w = (int) textWidth,
        .h = (int) textHeight, 
    };
    SDL_RenderCopy(renderer, textTexture, NULL, &rect);
    SDL_DestroyTexture(textTexture);
}

void SDLLibrary::draw(const Rectangle &rectangle)
{
    Color::color_t &m = this->_colorPaletteMap[rectangle.getColor()];
    const Position &p = rectangle.getTransform().getPosition();
    const Size &s = rectangle.getTransform().getSize();
    double xPosition = (p.getX() * this->width) / this->_gridSize.first;
    double yPosition = (p.getY() * this->height) / this->_gridSize.second;
    double width = (s.getX() * this->width) / this->_gridSize.first;
    double height = (s.getY() * this->height) / this->_gridSize.second;
    SDL_Rect rect = {.x = (int) xPosition, .y = (int) yPosition,
        .w = (int) width, .h = (int) height};
    SDL_SetRenderDrawColor(renderer, m.r, m.g, m.b, m.a);
    if (rectangle.isFilled())
        SDL_RenderFillRect(renderer, &rect);
    else
        this->drawOutline(rect);
}

void SDLLibrary::drawOutline(SDL_Rect rect)
{
    for (int i = 0; i < OUTLINE_WIDTH; i++) {
        SDL_RenderDrawRect(this->renderer, &rect);
        rect = {rect.x + 1, rect.y + 1, rect.w - 2, rect.h - 2};
    }
}

bool SDLLibrary::isInside(int x, int y) const
{
    return x >= 0 && y >= 0 && x < this->width && y < this->height;
}

void SDLLibrary::display()
{
    SDL_RenderPresent(this->renderer);
}

void SDLLibrary::destroy()
{
    this->cache.reset();
    if (this->renderer != nullptr) {
        SDL_DestroyRenderer(this->renderer);
        this->renderer = nullptr;
    }
    if (this->dsp != nullptr) {
        SDL_DestroyWindow(this->dsp);
        this->dsp = nullptr;
    }
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
}

std::queue<IEvent *> SDLLibrary::pollEvents()
{
    std::queue<IEvent *> toReturn;
    SDL_Event e;

    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_MOUSEBUTTONDOWN:
                if (!this->isInside(e.button.x, e.button.y))
                    break;
                toReturn.push(new MouseButtonPressedEvent(e.button.button == SDL_BUTTON_LEFT ?
                    ArcadeMouseButton::MOUSE1 : ArcadeMouseButton::MOUSE2,
                    (e.button.x * this->_gridSize.first) / this->width,
                    (e.button.y * this->_gridSize.second) / this->height));
                break;
            case SDL_MOUSEBUTTONUP:
                if (!this->isInside(e.button.x, e.button.y))
                    break;
                toReturn.push(new MouseButtonReleasedEvent(e.button.button == SDL_BUTTON_LEFT ?
                    ArcadeMouseButton::MOUSE1 : ArcadeMouseButton::MOUSE2,
                    (e.button.x * this->_gridSize.first) / this->width,
                    (e.button.y * this->_gridSize.second) / this->height));
                    break;
            case SDL_KEYUP:
                toReturn.push(new KeyReleasedEvent(this->getArcadeKeyByKeysym
                    (e.key.keysym)));
                break;
            case SDL_KEYDOWN:
                toReturn.push(new KeyPressedEvent(this->getArcadeKeyByKeysym
                    (e.key.keysym)));
                break;
            case SDL_MOUSEMOTION:
                if (!this->isInside(e.motion.x, e.motion.y))
                    break;
                toReturn.push(new MouseMoveEvent(Position(
                    (e.motion.x * this->_gridSize.first) / this->width,
                    (e.motion.y * this->_gridSize.second) / this->height)));
                break;
            case SDL_QUIT:
                toReturn.push(new WindowClosedEvent());
                break;
            case SDL_WINDOWEVENT:
                if (e.window.event != SDL_WINDOWEVENT_RESIZED)
                    break;
                this->resized = e.window.data1 != this->width || e.window.data2 != this->height;
                toReturn.push(new WindowResizeEvent(Size(e.window.data1, e.window.data2)));
                break;
        }
    }
    return toReturn;
}

ArcadeKey SDLLibrary::getArcadeKeyByKeysym(const SDL_Keysym &keysym)
{
    if (keysym.sym >= SDLK_a && keysym.sym <= SDLK_z)
        return static_cast<ArcadeKey>(ArcadeKey::A + keysym.sym - SDLK_a);
    return this->getArcadeKeyByKeyCode(keysym.scancode);
}

ArcadeKey SDLLibrary::getArcadeKeyByKeyCode(int keyCode)
{
    return this->keyMap.contains(keyCode) ? this->keyMap.at(keyCode) :
        ArcadeKey::UNKNOWN;
}

const Plugin &SDLLibrary::getPlugin() const
{
    return this->pl;
}

extern "C" IDisplayModule *getGraphics()
{
    return new SDLLibrary();
}
