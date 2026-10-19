#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "Model3D.hpp"
#include "Transform.hpp"
#include <memory>
#include <SDL2/SDL.h>

class Object {
public:
    Object(std::shared_ptr<Model3D> model, const SDL_Color& color = {79, 140, 255, 255});

    Transform& getTransform();
    const Transform& getTransform() const;

    const Model3D& getModel() const;
    SDL_Color getColor() const;
    void setColor(const SDL_Color& color);

private:
    std::shared_ptr<Model3D> model;
    Transform transform;
    SDL_Color color;
};

#endif