#include "Engine.hpp"
#include "Matrix4x4.hpp"

Engine::Engine() {
    renderer3D = nullptr;
}

bool Engine::init(const char* title, int width, int height) {
    if(!SDL2App::init(title, width, height))
        return false;

    renderer3D = std::make_unique<Renderer3D>(getRenderer());

    return true;
}

Scene& Engine::getScene() {
    return scene;
}

const Scene& Engine::getScene() const {
    return scene;
}

Camera& Engine::getCamera() {
    return camera;
}

const Camera& Engine::getCamera() const {
    return camera;
}

void Engine::update() {
    static Uint64 lastCounter = SDL_GetPerformanceCounter();

    Uint64 currentCounter = SDL_GetPerformanceCounter();

    float deltaTime = static_cast<float>(
        static_cast<double>(currentCounter - lastCounter) /
        SDL_GetPerformanceFrequency()
    );

    lastCounter = currentCounter;

    for(auto& objectPtr : scene.getObjects()) {
        if(!objectPtr)
            continue;

        Object& object = *objectPtr;
        const Vector4D& objectRotation = object.getTransform().getRotation();

        object.getTransform().setRotation(
            Vector4D(
                0.0f,
                objectRotation.y + 0.15f * deltaTime,
                0.0f,
                0.0f
            )
        );
    }
}

void Engine::handleEvents() {
    SDL_Event event;

    float cameraSpeed = camera.getCameraSpeed();
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                stop();
                break;

            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    stop();
                }
                break;
        }
    }

    const Uint8* keyboardState = SDL_GetKeyboardState(nullptr);

    Vector4D position = camera.getPosition();

    // Movimentação no eixo X
    if (keyboardState[SDL_SCANCODE_A])
        position.x -= cameraSpeed;

    if (keyboardState[SDL_SCANCODE_D])
        position.x += cameraSpeed;

    // Movimentação no eixo Z
    if (keyboardState[SDL_SCANCODE_W])
        position.z -= cameraSpeed;

    if (keyboardState[SDL_SCANCODE_S])
        position.z += cameraSpeed;

    // Movimentação no eixo Y
    if (keyboardState[SDL_SCANCODE_SPACE])
        position.y += cameraSpeed;

    if (keyboardState[SDL_SCANCODE_LCTRL])
        position.y -= cameraSpeed;

    camera.setPosition(position);
}

void Engine::render() {
    renderer3D->clear(SDL_Color{20, 20, 30, 255});

    renderer3D->renderScene(scene, camera);

    renderer3D->present();
}