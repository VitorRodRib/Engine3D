#include "Engine.hpp"

int main() {
    Engine engine;

    if(!engine.init("Engine3D", 1280, 720))
        return 1;

    engine.run();

    return 0;
}