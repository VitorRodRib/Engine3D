#include "Renderer3D.hpp"
#include <cmath>
#include <stdexcept>

Renderer3D::Renderer3D(SDL_Renderer* renderer) {
    if(!renderer)
        throw std::invalid_argument(
            "Renderer requires a valid SDL_Renderer."
        );

    this->renderer = renderer;
    width = 0;
    height = 0;

    if(SDL_GetRendererOutputSize(this->renderer, &width, &height) != 0)
        throw std::runtime_error(SDL_GetError());

    if(width <= 0 || height <= 0)
        throw std::runtime_error(
            "Renderer output dimensions must be greater than 0."
        );
}

void Renderer3D::clear(const SDL_Color& color) {
    SDL_SetRenderDrawColor(
        renderer,
        color.r,
        color.g,
        color.b,
        color.a
    );

    SDL_RenderClear(renderer);
}

void Renderer3D::renderScene(const Scene& scene, const Camera& camera) {
    const Matrix4x4 viewMatrix = camera.getViewMatrix();
    const Matrix4x4 projectionmatrix = camera.getProjectionMatrix();

    for(const auto& objectPtr : scene.getObjects()) {
        if(!objectPtr)
            continue;
        
        const Object& object = *objectPtr;
        const Mesh& mesh = object.getModel().getMesh();
        const Matrix4x4 modelMatrix = object.getTransform().getModelMatrix();

        const Matrix4x4 modelViewProjectionMatrix = projectionmatrix * viewMatrix * modelMatrix;

        drawMesh(
            mesh,
            modelViewProjectionMatrix,
            object.getColor()
        );
    }
}

void Renderer3D::present() {
    SDL_RenderPresent(renderer);
}

int Renderer3D::getWidth() const {
    return width;
}

int Renderer3D::getHeight() const {
    return height;
}

bool Renderer3D::projectVertex(
    const Vector4D& vertex, 
    const Matrix4x4& modelViewProjectionMatrix,
    SDL_Point& screenPoint
) const {
    // coordenadas de clip
    Vector4D clip = modelViewProjectionMatrix * vertex;

    // evita divisão por zero e vértices atrás da câmera
    if(clip.w <= 0.0001f)
        return false;

    // clip scace -> NDC
    const float ndcX = clip.x / clip.w;
    const float ndcY = clip.y / clip.w;
    const float ndcZ = clip.z / clip.w;

    // ignora vértices fora do volume de visão
    if(
        ndcX <= -1.0f || ndcX >= 1.0f ||
        ndcY <= -1.0f || ndcY >= 1.0f ||
        ndcZ <= -1.0f || ndcZ >= 1.0f) {
        return false;
    }

    // NDC -> coordenadas de tela
    screenPoint.x = static_cast<int>(
        (ndcX + 1.0f) * 0.5f * width
    );

    screenPoint.y = static_cast<int>(
        (1.0f - ndcY) * 0.5f * height // o eixo y cresce de cima pra baixo
    );

    return true;
}

void Renderer3D::drawLine(
    const SDL_Point& a,
    const SDL_Point& b,
    const SDL_Color& color
) {
    SDL_SetRenderDrawColor(
        renderer,
        color.r,
        color.g,
        color.b,
        color.a
    );

    SDL_RenderDrawLine(
        renderer,
        a.x,
        a.y,
        b.x,
        b.y
    );
}

void Renderer3D::drawTriangle(
    const SDL_Point& a,
    const SDL_Point& b,
    const SDL_Point& c,
    const SDL_Color& color
) {
    drawLine(a, b, color);
    drawLine(b, c, color);
    drawLine(c, a, color);
}

void Renderer3D::drawMesh(
    const Mesh& mesh,
    const Matrix4x4& modelViewProjectionMatrix,
    const SDL_Color& color
)
{
    for(const Triangle& triangle : mesh.getTriangles()) {
        const uint32_t i0 = triangle.indices[0];
        const uint32_t i1 = triangle.indices[1];
        const uint32_t i2 = triangle.indices[2];

        // checando índices inválidos
        if (i0 >= mesh.getVertexCount() ||
            i1 >= mesh.getVertexCount() ||
            i2 >= mesh.getVertexCount()) {
            continue;
        }

        SDL_Point p0;
        SDL_Point p1;
        SDL_Point p2;

        const bool visible0 = projectVertex(
            mesh.getVertex(i0), modelViewProjectionMatrix, p0
        );

        const bool visible1 = projectVertex(
            mesh.getVertex(i1), modelViewProjectionMatrix, p1
        );

        const bool visible2 = projectVertex(
            mesh.getVertex(i2), modelViewProjectionMatrix, p2
        );

        // sem cortes de triângulos parciais, por enquanto
        if (!visible0 || !visible1 || !visible2) {
            continue;
        }

        drawTriangle(p0, p1, p2, color);
    }
}