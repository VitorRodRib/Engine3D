#include "SDL2App.hpp"

SDL2App::SDL2App() {
    window = nullptr;
    renderer = nullptr;
    running = false;
}

SDL2App::~SDL2App() {
    shutdown();
}

bool SDL2App::init(const char *title, int width, int height) {
    if(SDL_Init(SDL_INIT_VIDEO) != 0)
        return false;

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN
    );

    if(!window) {
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, 0);

    if(!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    running = true;
    return true;
}

void SDL2App::run() {
    while(running) {
        handleEvents();
        update();
        render();
    }
}

SDL_Renderer* SDL2App::getRenderer() const {
    return renderer;
}

SDL_Window* SDL2App::getWindow() const {
    return window;
}

bool SDL2App::isRunning() const {
    return running;
}

void SDL2App::stop() {
    running = false;
}

void SDL2App::handleEvents() {
    SDL_Event event;

    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_QUIT)
            running = false;
    }
}

void SDL2App::update() {
    // App update
}

void SDL2App::render() {
    SDL_SetRenderDrawColor(renderer, 153, 111, 205, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

void SDL2App::shutdown() {
    if(renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if(window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}