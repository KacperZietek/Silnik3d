#pragma once
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <string>
#include <iostream>

class Engine {
private:
   
    Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    SDL_Window* window = nullptr;
    SDL_GLContext glContext = nullptr;
    int screenWidth = 800;
    int screenHeight = 600;
    bool isFullscreen = false;

public:
    
    static Engine& getInstance() {
        static Engine instance;
        return instance;
    }

  
    bool init(int width, int height, const std::string& title, bool fullscreen);
    void cleanup();
    void swapBuffers();

    int getWidth() const { return screenWidth; }
    int getHeight() const { return screenHeight; }

    void toggleFullscreen();
};