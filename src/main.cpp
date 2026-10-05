#include "SDL2App.hpp"

int main() {
    SDL2App *app = new SDL2App();
    app->init("Teste", 1200, 600);
    app->run();
}