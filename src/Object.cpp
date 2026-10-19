#include "Object.hpp"

#include <stdexcept>
#include <utility>

Object::Object(std::shared_ptr<Model3D> model, const SDL_Color& color) {
    if (!model)
        throw std::invalid_argument("Object requires a valid model.");

    this->model = std::move(model);
    this->color = color;
}

Transform& Object::getTransform() {
    return transform;
}

const Transform& Object::getTransform() const {
    return transform;
}

const Model3D& Object::getModel() const {
    return *model;
}

SDL_Color Object::getColor() const {
    return color;
}

void Object::setColor(const SDL_Color& color) {
    this->color = color;
}