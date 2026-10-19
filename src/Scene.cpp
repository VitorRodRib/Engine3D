#include "Scene.hpp"

#include <stdexcept>
#include <utility>

Object& Scene::createObject(
    std::shared_ptr<Model3D> model,
    SDL_Color color
) {
    auto object = std::make_unique<Object>(
        std::move(model),
        color
    );

    Object& reference = *object;

    objects.push_back(std::move(object));

    return reference;
}

void Scene::addObject(std::unique_ptr<Object> object) {
    if (!object) {
        throw std::invalid_argument(
            "Scene cannot add a null object"
        );
    }

    objects.push_back(std::move(object));
}

bool Scene::removeObject(const Object* object) {
    for (auto it = objects.begin(); it != objects.end(); ++it) {
        if (it->get() == object) {
            objects.erase(it);
            return true;
        }
    }

    return false;
}

void Scene::clear() {
    objects.clear();
}

std::size_t Scene::getObjectCount() const {
    return objects.size();
}

const std::vector<std::unique_ptr<Object>>& Scene::getObjects() const {
    return objects;
}