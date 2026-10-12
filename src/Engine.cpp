#include "Engine.hpp"

Engine::Engine() = default;

void Engine::update() {
    // Update
}

void Engine::render() {
    SDL_Renderer *renderer = getRenderer();

    SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 140, 50, 255);

    // A orange triangle
    SDL_RenderDrawLine(renderer, 640, 200, 440, 520);
    SDL_RenderDrawLine(renderer, 440, 520, 840, 520);
    SDL_RenderDrawLine(renderer, 840, 520, 640, 200);

    SDL_RenderPresent(renderer);
}