#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "SDL2App.hpp"
#include "Model3D.hpp"

class Engine : public SDL2App {
public:
    Engine();
    ~Engine() override = default;

protected:
    void update() override;
    void render() override;
};


#endif