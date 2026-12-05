#ifndef SDL2APP_HPP
#define SDL2APP_HPP

#include <SDL2/SDL.h>

class SDL2App {
public:
    SDL2App();
    virtual ~SDL2App();

    bool init(const char *title, int width, int height);
    void run();

    SDL_Renderer* getRenderer() const;
    SDL_Window* getWindow() const;
    bool isRunning() const;

protected:
    virtual void update();
    virtual void render();
    virtual void handleEvents();

    void stop();

private:
    void shutdown();

    SDL_Window *window;
    SDL_Renderer *renderer;
    bool running;
};

#endif