#define SDL_MAIN_HANDLED
// TO JEST KONIECZNE DLA STB_IMAGE (TYLKO RAZ W PROJEKCIE):
#define STB_IMAGE_IMPLEMENTATION

#include "Engine.h"
#include "Cube.h"
#include "Triangle.h"
#include "Shader.h"
#include "Camera.h"
#include "Texture.h" 
#include <glm/gtc/matrix_transform.hpp>

// --- SHADERY ---
const char* vertexSrc = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec3 vertexColor;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    vertexColor = aColor;
    TexCoord = aTexCoord; 
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* fragmentSrc = R"(
#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform sampler2D texture1; // Skrzynia
uniform sampler2D texture2; // Ściana/Kamień

// Suwak (wartość od 0.0 do 1.0)
uniform float mixValue; 

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform bool useLighting;

void main() {
    vec4 col1 = texture(texture1, TexCoord);
    vec4 col2 = texture(texture2, TexCoord);

    vec4 texColor = mix(col1, col2, mixValue);

    if(!useLighting) {
        FragColor = texColor; 
        return;
    }

    // Phong Shading
    vec3 ambient = 0.2 * lightColor;
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = 0.5 * spec * lightColor;

    vec3 result = (ambient + diffuse + specular) * vec3(texColor);
    FragColor = vec4(result, 1.0);
}
)";
int main(int argc, char* argv[]) {
    Engine& engine = Engine::getInstance();
    if (!engine.init(800, 600, "Silnik 3D - Final", false)) return -1;

    Shader shader(vertexSrc, fragmentSrc);
   
    Camera camera(glm::vec3(0.0f, 0.0f, 6.0f));

    // --- ŁADOWANIE TEKSTUR ---
    Texture textureBox("container.jpg");
    Texture textureWall("wall.jpg");
    Texture textureSun("sun.jpg");

    Cube cube;
    Triangle pyramid;
    pyramid.setPosition(glm::vec3(3.0f, 0.0f, 0.0f));

    Cube lightCube;
    lightCube.setScale(glm::vec3(0.2f));

    bool running = true;
    bool useLighting = true;
    SDL_Event event;

    // Pozycja startowa światła
    const glm::vec3 startLightPos(0.0f, 0.0f, 0.0f);
    glm::vec3 lightPos = startLightPos;

    // Zmienne do DeltaTime
    Uint32 lastTime = SDL_GetTicks();
    float deltaTime = 0.0f;

    // Mixowanie tekstur
    float mixValue = 0.0f; // 0.0 = Skrzynia, 1.0 = Ściana

    SDL_SetRelativeMouseMode(SDL_TRUE);

    while (running) {
        // Obliczanie DeltaTime
        Uint32 currentTime = SDL_GetTicks();
        deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        // Prędkość kamery zależna od czasu
        float cameraSpeed = 5.0f * deltaTime;

        while (SDL_PollEvent(&event)) {
            // Wyjście
            if (event.type == SDL_QUIT) running = false;

            // Obsługa myszy (rozglądanie)
            if (event.type == SDL_MOUSEMOTION) {
                camera.ProcessMouseMovement((float)event.motion.xrel, (float)event.motion.yrel);
            }

            if (event.type == SDL_MOUSEWHEEL) {
                if (event.wheel.y > 0) { // Scroll w górę
                    mixValue += 0.1f;
                }
                if (event.wheel.y < 0) { // Scroll w dół
                    mixValue -= 0.1f;
                }

                // Zabezpieczenie (Clamping), żeby nie wyjść poza zakres 0.0 - 1.0
                if (mixValue > 1.0f) mixValue = 1.0f;
                if (mixValue < 0.0f) mixValue = 0.0f;
            }

            // Obsługa wciśnięcia klawisza
            if (event.type == SDL_KEYDOWN) {

                // Wyjście ESC
                if (event.key.keysym.sym == SDLK_ESCAPE) running = false;

                // Światło L
                if (event.key.keysym.sym == SDLK_l) useLighting = !useLighting;

                // FULLSCREEN F
                if (event.key.keysym.sym == SDLK_f) {
                    if (event.key.repeat == 0) {
                        engine.toggleFullscreen();
                    }
                }
                // PRZYWRACANIE SWIATLA BACKSPACE
                if (event.key.keysym.sym == SDLK_BACKSPACE) {
                    lightPos = startLightPos; 
                }
            }
        }
        // --- KONIEC PĘTLI ZDARZEŃ ---

        // Ruch kamery (WASD + Spacja/Ctrl)
        const Uint8* state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W]) camera.position += cameraSpeed * camera.front;
        if (state[SDL_SCANCODE_S]) camera.position -= cameraSpeed * camera.front;
        if (state[SDL_SCANCODE_A]) camera.position -= glm::normalize(glm::cross(camera.front, camera.up)) * cameraSpeed;
        if (state[SDL_SCANCODE_D]) camera.position += glm::normalize(glm::cross(camera.front, camera.up)) * cameraSpeed;
        if (state[SDL_SCANCODE_SPACE]) camera.position.y += cameraSpeed;
        if (state[SDL_SCANCODE_LCTRL]) camera.position.y -= cameraSpeed;

        float lightSpeed = 5.0f * deltaTime;
        if (state[SDL_SCANCODE_UP])    lightPos.z -= lightSpeed; // Światło w tył
        if (state[SDL_SCANCODE_DOWN])  lightPos.z += lightSpeed; // Światło w przód
        if (state[SDL_SCANCODE_LEFT])  lightPos.x -= lightSpeed; // Światło w lewo
        if (state[SDL_SCANCODE_RIGHT]) lightPos.x += lightSpeed; // Światło w prawo

        // Światło góra/dół
        if (state[SDL_SCANCODE_U]) lightPos.y += lightSpeed;
        if (state[SDL_SCANCODE_J]) lightPos.y -= lightSpeed;


        // Rysowanie
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setVec3("lightPos", lightPos);
        //shader.setVec3("lightPos", glm::vec3(2.0f, 4.0f, 5.0f));
        shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        shader.setVec3("viewPos", camera.position);
        shader.setInt("useLighting", useLighting);

        
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)engine.getWidth() / (float)engine.getHeight(), 0.1f, 100.0f);
        shader.setMat4("projection", projection);
        shader.setMat4("view", camera.getViewMatrix());

        
        shader.setInt("texture1", 0);

        // --- RYSOWANIE SZEŚCIANU ---
        textureBox.use(); // Aktywujemy teksturę skrzyni
        cube.setRotation(glm::vec3(SDL_GetTicks() * 0.05f, SDL_GetTicks() * 0.05f, 0.0f));
        cube.draw(shader);

        // USTAWIENIE MULTITEKSTUROWANIA DLA DUŻEGO 
        textureBox.use(0);  // Slot 0
        textureWall.use(1); // Slot 1

        shader.setInt("texture1", 0);
        shader.setInt("texture2", 1);

        shader.setFloat("mixValue", mixValue);

        cube.setRotation(glm::vec3(SDL_GetTicks() * 0.05f, SDL_GetTicks() * 0.05f, 0.0f));
        cube.draw(shader);

        // --- RYSOWANIE PIRAMIDY ---
        textureWall.use();
        //pyramid.setRotation(glm::vec3(0.0f, SDL_GetTicks() * 0.1f, 0.0f));
        pyramid.draw(shader);

        // --- RYSOWANIE "ŻARÓWKI" ---
        lightCube.setPosition(lightPos);
      
        // Rentgen do żarówki
//        glDisable(GL_DEPTH_TEST);

        shader.setInt("useLighting", 0);
        textureSun.use();
        lightCube.draw(shader);

        // Rentgen
//        glEnable(GL_DEPTH_TEST);
        shader.setInt("useLighting", 1); // Włączamy światło z powrotem dla innych obiektów w nowej klatce
        engine.swapBuffers();
    }
    engine.cleanup();
    return 0;
}