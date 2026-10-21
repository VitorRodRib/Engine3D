#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <SDL2/SDL.h>
#include "Matrix4x4.hpp"
#include "Camera.hpp"
#include "Scene.hpp"

class Renderer3D {
public:
    explicit Renderer3D(SDL_Renderer* renderer);

    void clear(const SDL_Color& color);
    void renderScene(const Scene& scene, const Camera& camera);
    void present();

    int getWidth() const;
    int getHeight() const;

private:
    SDL_Renderer* renderer;
    
    int width;
    int height;

    bool projectVertex(
        const Vector4D& vertex, 
        const Matrix4x4& modelViewProjection,
        SDL_Point& screenPoint
    ) const;
    
    void drawMesh(
        const Mesh& mesh,
        const Matrix4x4& modelViewProjection,
        const SDL_Color& color
    );

    void drawLine(
        const SDL_Point& a,
        const SDL_Point& b,
        const SDL_Color& color
    );

    void drawTriangle(
        const SDL_Point& a,
        const SDL_Point& b,
        const SDL_Point& c,
        const SDL_Color& color
    );
};

#endif