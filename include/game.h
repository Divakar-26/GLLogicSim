#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Render2D.h"
#include "InputNode.h"
#include "OutputNode.h"
#include "Wire.h"
#include <vector>

class Game
{

public:
    Game(int W_W, int W_H);
    ~Game();

    bool init(const char *title);
    void handleEvent();
    void update();
    void render();
    bool running()
    {
        return isRunning;
    }

private:
    SDL_Window *window;
    SDL_GLContext context;
    int WINDOW_W, WINDOW_H;

    bool isRunning;
    Render2D renderer;

    std::vector<InputNode> inputs;
    std::vector<OutputNode> outputs;
    std::vector<Wire*> wires;
    Wire * activeWire = nullptr;
};

#endif