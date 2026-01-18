#pragma once
#include "Mesh.h"
#include "Entity.h"

class Triangle : public Entity {
private:
    Mesh* mesh;

public:
    Triangle() {
        // Pozycja XYZ, Kolor RGB, Normalna XYZ, TexCoord UV
        std::vector<Vertex> vertices = {
            // -- ŒCIANY BOCZNE --
            // Przód
            {{ 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f,  1.0f}, {0.5f, 1.0f}}, // Szczyt
            {{-1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}}, // Lewy dó³
            {{ 1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}}, // Prawy dó³

            // Prawa
            {{ 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f, 1.0f}, { 1.0f,  0.0f,  0.0f}, {0.5f, 1.0f}},
            {{ 1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
            {{ 1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},

            // Ty³
            {{ 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f, -1.0f}, {0.5f, 1.0f}},
            {{ 1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
            {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}},

            // Lewa
            {{ 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f, 1.0f}, {-1.0f,  0.0f,  0.0f}, {0.5f, 1.0f}},
            {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
            {{-1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},

            // -- PODSTAWA (2 trójk¹ty) --
            {{-1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
            {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}},
            {{ 1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},

            {{-1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
            {{ 1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
            {{ 1.0f, -1.0f,  1.0f}, {1.0f, 1.0f, 1.0f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}}
        };

        std::vector<unsigned int> indices;
        for (int i = 0; i < vertices.size(); i++) indices.push_back(i);

        mesh = new Mesh(vertices, indices);
    }
    ~Triangle() { delete mesh; }

    void draw(Shader& shader) override {
        shader.setMat4("model", getModelMatrix());
        mesh->draw(GL_TRIANGLES);
    }
};