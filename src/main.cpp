#include "Engine.hpp"
#include <iostream>
#include <memory> // std::make_shared

int main(int argc, char* argv[]) {
    // Verifica se o caminho do arquivo OBJ foi informado
    if(argc < 2) {
        std::cerr << "Uso: Engine3D <arquivo.OBJ>\n";
        return 1;
    }

    const std::string objPath = argv[1];

    Engine engine; 
    engine.getCamera().setCameraSpeed(0.1f);

    auto mesh = std::make_shared<Mesh>();

    if (!mesh->loadFromOBJ(objPath)) {
        SDL_Log("Erro ao carregar o arquivo OBJ!");
    }

    auto model = std::make_shared<Model3D>(mesh);
    float scale = mesh->getNormalizationFactor();

    // adiciona o objeto a cena
    Object& object = engine.getScene().createObject(
        model,
        SDL_Color{75, 117, 255, 255}
    );

    object.getTransform().setPosition(
        Vector4D(0.0f, 0.0f, -10.0f, 1)
    );

    object.getTransform().setScale(
        Vector4D(scale, scale, scale, 0)
    );

    // posiciona a camera
    engine.getCamera().setPosition(
        Vector4D(0.0f, 0.0f, 0.0f, 1)
    );

    if(!engine.init("Engine3D", 1280, 720))
        return 1;

    engine.run();

    return 0;
}