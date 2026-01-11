#define SDL_MAIN_HANDLED
#include "Engine.h"
#include "Cube.h"
#include "Triangle.h"
#include "Shader.h"
#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>


const char* vertexSrc = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 ourColor;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    ourColor = aColor;
}
)";

const char* fragmentSrc = R"(
#version 330 core
out vec4 FragColor;
in vec3 ourColor;
void main() {
    FragColor = vec4(ourColor, 1.0);
}
)";

int main(int argc, char* argv[]) {
    Engine& engine = Engine::getInstance();
    if (!engine.init(800, 600, "Silnik 3D", false)) return -1;

    Shader shader(vertexSrc, fragmentSrc);
    Camera camera(glm::vec3(0.0f, 0.0f, 10.0f));

    Cube cube;
    cube.setPosition(glm::vec3(-2.0f, 0.0f, 0.0f));

    Triangle triangle;
    triangle.setPosition(glm::vec3(2.0f, 0.0f, 0.0f));

    bool running = true;
    SDL_Event event;
    float rotationSpeed = 2.0f;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                case SDLK_ESCAPE: running = false; break;
                case SDLK_LEFT:  camera.yaw -= rotationSpeed; break;
                case SDLK_RIGHT: camera.yaw += rotationSpeed; break;
                case SDLK_UP:    camera.pitch += rotationSpeed; break;
                case SDLK_DOWN:  camera.pitch -= rotationSpeed; break;
                case SDLK_w: camera.position += 0.2f * camera.front; break;
                case SDLK_s: camera.position -= 0.2f * camera.front; break;
                }
                camera.updateCameraVectors();
            }
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        // Macierze widoku i projekcji
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        shader.setMat4("projection", projection);
        shader.setMat4("view", camera.getViewMatrix());

        //ANIMACJA
        float time = SDL_GetTicks() * 0.001f;
        cube.setRotation(glm::vec3(time * 30.0f, time * 50.0f, time * 20.0f));
        float yPos = sin(time * 2.0f) * 0.5f; 
        triangle.setPosition(glm::vec3(2.0f, yPos, 0.0f));

        // Rysowanie
        cube.draw(shader);
        triangle.draw(shader);

        engine.swapBuffers();
    }

    engine.cleanup();
    return 0;
}