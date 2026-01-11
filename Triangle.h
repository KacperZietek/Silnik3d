#pragma once
#include "Mesh.h"
#include "Entity.h"

class Triangle : public Entity {
private:
    Mesh* mesh;

public:
    Triangle() {
        std::vector<Vertex> vertices = {
            {{-1.0f, -1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
            {{ 1.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
            {{ 0.0f,  1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}
        };
        std::vector<unsigned int> indices = { 0, 1, 2 };
        mesh = new Mesh(vertices, indices);
    }
    ~Triangle() { delete mesh; }

    void draw(Shader& shader) override {
        shader.setMat4("model", getModelMatrix()); 
        mesh->draw(GL_TRIANGLES);
    }
};