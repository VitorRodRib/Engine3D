#include "Model3D.hpp"

#include <stdexcept>
#include <utility>

Model3D::Model3D(std::shared_ptr<Mesh> mesh) {
    this->mesh = std::move(mesh);

    if(!this->mesh)
        throw std::invalid_argument("Model3D requires a valid mesh");
}

const Mesh& Model3D::getMesh() const {
    return *mesh;
}