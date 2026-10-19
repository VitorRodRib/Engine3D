#pragma once

#include <memory>
#include <vector>
#include <cstddef>
#include "Object.hpp"

class Scene {
public:
    Scene() = default;

    Object& createObject(
        std::shared_ptr<Model3D> model,
        SDL_Color color
    );

    void addObject(std::unique_ptr<Object> object);
    bool removeObject(const Object* object);
    void clear();

    std::size_t getObjectCount() const;

    const std::vector<std::unique_ptr<Object>>& getObjects() const;

private:
    std::vector<std::unique_ptr<Object>> objects;
};