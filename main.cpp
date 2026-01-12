#define SDL_MAIN_HANDLED
#include "Engine.h"
#include "Cube.h"
#include "Triangle.h"
#include "Shader.h"
#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>

// SHADERY: Implementacja modelu Phonga oraz cieniowania Gourauda/Phonga
const char* vertexSrc = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;

out vec3 FragPos;
out vec3 Normal;
out vec3 vertexColor;
out vec3 GouraudColor; 

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform bool useGouraud;

void main() {
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    vertexColor = aColor;

    if(useGouraud) {
        // Cieniowanie Gourauda (obliczenia na wierzchołek)
        vec3 ambient = 0.2 * lightColor;
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;
        vec3 viewDir = normalize(viewPos - FragPos);
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
        vec3 specular = 0.5 * spec * lightColor;
        GouraudColor = (ambient + diffuse + specular) * aColor;
    }
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* fragmentSrc = R"(
#version 330 core
out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;
in vec3 vertexColor;
in vec3 GouraudColor;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform float shininess;
uniform bool useGouraud;

void main() {
    if(useGouraud) {
        FragColor = vec4(GouraudColor, 1.0);
    } else {
        // Cieniowanie Phonga (obliczenia na piksel)
        vec3 ambient = 0.2 * lightColor;
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;
        vec3 viewDir = normalize(viewPos - FragPos);
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
        vec3 specular = 0.5 * spec * lightColor;
        FragColor = vec4((ambient + diffuse + specular) * vertexColor, 1.0);
    }
}
)";

int main(int argc, char* argv[]) {
    Engine& engine = Engine::getInstance();
    if (!engine.init(800, 600, "OpenGL Shading Lab", false)) return -1;

    Shader shader(vertexSrc, fragmentSrc);
    Camera camera(glm::vec3(0.0f, 0.0f, 10.0f));
    Cube cube;
    cube.setPosition(glm::vec3(-2.0f, 0.0f, 0.0f));
    Triangle pyramid;
    pyramid.setPosition(glm::vec3(2.0f, 0.0f, 0.0f));

    bool running = true, useGouraud = false;
    SDL_Event event;
    float rotationSpeed = 2.0f;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                float cSpd = 0.5f;
                switch (event.key.keysym.sym) {
                case SDLK_ESCAPE: running = false; break;
                case SDLK_g: useGouraud = !useGouraud; break;
                case SDLK_w: camera.position += cSpd * camera.front; break;
                case SDLK_s: camera.position -= cSpd * camera.front; break;
                case SDLK_a: camera.position -= glm::normalize(glm::cross(camera.front, camera.up)) * cSpd; break;
                case SDLK_d: camera.position += glm::normalize(glm::cross(camera.front, camera.up)) * cSpd; break;
                case SDLK_SPACE: camera.position.y += cSpd; break;
                case SDLK_LCTRL: camera.position.y -= cSpd; break;
                case SDLK_LEFT:  camera.yaw -= rotationSpeed; break;
                case SDLK_RIGHT: camera.yaw += rotationSpeed; break;
                case SDLK_UP:    camera.pitch += rotationSpeed; break;
                case SDLK_DOWN:  camera.pitch -= rotationSpeed; break;
                }
                camera.updateCameraVectors();
            }
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setVec3("lightPos", glm::vec3(2.0f, 4.0f, 5.0f));
        shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        shader.setVec3("viewPos", camera.position);
        shader.setFloat("shininess", 64.0f);
        shader.setInt("useGouraud", useGouraud);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        shader.setMat4("projection", projection);
        shader.setMat4("view", camera.getViewMatrix());

        float time = SDL_GetTicks() * 0.001f;
        cube.setRotation(glm::vec3(time * 30.0f, time * 50.0f, 0.0f));
        pyramid.setRotation(glm::vec3(0.0f, time * 40.0f, 0.0f));
        pyramid.setPosition(glm::vec3(2.0f, sin(time * 2.0f) * 0.5f, 0.0f));

        cube.draw(shader);
        pyramid.draw(shader);
        engine.swapBuffers();
    }
    engine.cleanup();
    return 0;
}