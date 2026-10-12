#ifndef MODEL3D_HPP
#define MODEL3D_HPP

#include "Mesh.hpp"
#include <memory>

class Model3D {
public:
    explicit Model3D(std::shared_ptr<Mesh> mesh);

    const Mesh& getMesh() const;
private:
    std::shared_ptr<Mesh> mesh;
};

#endif