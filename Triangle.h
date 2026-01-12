#pragma once
#include "Mesh.h"
#include "Entity.h"

class Triangle : public Entity {
private:
    Mesh* mesh;

public:
    Triangle() {
        std::vector<Vertex> vertices = {
            
            // Przód
            {{ 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f, 1.0f}, { 0.0f,  0.5f,  0.8f}},
            {{-1.0f, -1.0f,  1.0f}, {0.0f, 0.0f, 1.0f}, { 0.0f,  0.5f,  0.8f}},
            {{ 1.0f, -1.0f,  1.0f}, {0.0f, 0.0f, 1.0f}, { 0.0f,  0.5f,  0.8f}},
            // Prawa œciana
            {{ 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f, 0.0f}, { 0.8f,  0.5f, -0.4f}},
            {{ 1.0f, -1.0f,  1.0f}, {0.0f, 1.0f, 0.0f}, { 0.8f,  0.5f, -0.4f}},
            {{ 0.0f, -1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, { 0.8f,  0.5f, -0.4f}},
            // Lewa œciana
            {{ 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f, 0.0f}, {-0.8f,  0.5f, -0.4f}},
            {{ 0.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 0.0f}, {-0.8f,  0.5f, -0.4f}},
            {{-1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 0.0f}, {-0.8f,  0.5f, -0.4f}},
            // Podstawa
            {{-1.0f, -1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}, { 0.0f, -1.0f,  0.0f}},
            {{ 0.0f, -1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, { 0.0f, -1.0f,  0.0f}},
            {{ 1.0f, -1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}, { 0.0f, -1.0f,  0.0f}}
        };

        std::vector<unsigned int> indices = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
        mesh = new Mesh(vertices, indices);
    }
    ~Triangle() { delete mesh; }

    void draw(Shader& shader) override {
        shader.setMat4("model", getModelMatrix());
        mesh->draw(GL_TRIANGLES);
    }
};