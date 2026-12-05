#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "SDL2App.hpp"
#include "Camera.hpp"
#include "Scene.hpp"
#include "Renderer3D.hpp"

class Engine : public SDL2App {
public:
    Engine();
    ~Engine() override = default;

    bool init(const char* title, int width, int height);

    Scene& getScene();
    const Scene& getScene() const;

    Camera& getCamera();
    const Camera& getCamera() const;

protected:
    void update() override;
    void handleEvents() override;
    void render() override;

    Camera camera;
    Scene scene;
    std::unique_ptr<Renderer3D> renderer3D;
};


#endif