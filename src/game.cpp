#include "game.h"
#include "shader_util.h"
#include <iostream>

bool isDrawing = false;
glm::vec2 start;

Game::Game(int W_W, int W_H)
{
    WINDOW_H = W_H;
    WINDOW_W = W_W;
}

Game::~Game() {}

bool Game::init(const char *title)
{
    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

    window = SDL_CreateWindow(title, WINDOW_W, WINDOW_H, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!window)
    {
        return false;
    }

    context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);

    if (SDL_GL_SetSwapInterval(1) < 0)
    {
        std::cerr << "Warning: Unable to set VSync! " << SDL_GetError() << std::endl;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return false;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    renderer.Init(WINDOW_W, WINDOW_H);
    glEnable(GL_MULTISAMPLE);

    inputs.push_back(InputNode(100, 100));
    inputs.push_back(InputNode(200, 100));

    outputs.push_back(OutputNode(500, 500));
    activeWire = new Wire();
    isRunning = true;
    return true;
}

void Game::handleEvent()
{
    SDL_Event e;

    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
        {
            isRunning = false;
        }
        else if (e.type == SDL_EVENT_WINDOW_RESIZED)
        {
            int w = e.window.data1;
            int h = e.window.data2;

            renderer.ResizeViewport(w, h);
        }
        else if (e.type == SDL_EVENT_MOUSE_WHEEL)
        {
            float mx, my;
            SDL_GetMouseState(&mx, &my);

            if (e.wheel.y > 0)
                renderer.SetZoomAtMouse(renderer.zoom * 1.1f, (float)mx, (float)my);
            else if (e.wheel.y < 0)
                renderer.SetZoomAtMouse(renderer.zoom / 1.1f, (float)mx, (float)my);
        }
        else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            float mx = e.button.x;
            float my = e.button.y;

            float mx_world = renderer.cameraOffset.x + mx / renderer.zoom;
            float my_world = renderer.cameraOffset.y + my / renderer.zoom;

            bool clickedPort = false;

            if (e.button.button == SDL_BUTTON_MIDDLE)
            {
                renderer.isPanning = true;
                renderer.lastMousePos = glm::vec2(e.button.x, e.button.y);
            }

            else if (e.button.button == SDL_BUTTON_LEFT)
            {
                for (auto &inp : inputs)
                {
                    if (inp.isHovered(mx_world, my_world))
                    {
                        inp.Toggle();
                        break;
                    }
                    if (inp.startWire(mx_world, my_world))
                    {
                        clickedPort = true;
                        if (!isDrawing)
                        {
                            std::cout << "Wiring start" << std::endl;
                            activeWire = new Wire();
                            activeWire->startPort = &inp.outputPort;
                            isDrawing = true;
                        }
                        if (isDrawing)
                        {
                            std::cout << "Already drawing" << std::endl;
                        }
                    }
                }

                // for output
                for (auto &outs : outputs)
                {

                    if (outs.startWire(mx_world, my_world))
                    {
                        clickedPort = true;
                        if (isDrawing)
                        {
                            std::cout << "Wiring end" << std::endl;
                            activeWire->endPort = &outs.outputPort;
                            wires.push_back(activeWire);
                            activeWire = nullptr;
                            isDrawing = false;
                        }
                        if (!isDrawing)
                        {
                            std::cout << "not drawing rn" << std::endl;
                        }
                    }
                }

                if (!clickedPort && isDrawing)
                {
                    activeWire->points.push_back(glm::vec2(mx_world, my_world));
                    std::cout << "Added joint: (" << mx_world << ", " << my_world << ")\n";
                }
            }
            else if (e.button.button == SDL_BUTTON_RIGHT && isDrawing)
            {
                std::cout << "Wire cancelled" << std::endl;
                delete activeWire;
                activeWire = nullptr;
                isDrawing = false;
            }
        }
        else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP)
        {
            if (e.button.button == SDL_BUTTON_MIDDLE)
            {
                renderer.isPanning = false;
            }
        }
        else if (e.type == SDL_EVENT_MOUSE_MOTION)
        {
            if (renderer.isPanning)
            {
                glm::vec2 mousePos(e.motion.x, e.motion.y);
                glm::vec2 delta = (renderer.lastMousePos - mousePos) / renderer.zoom;

                renderer.cameraOffset += delta;
                renderer.lastMousePos = mousePos;

                renderer.UpdateProjection();
            }
        }
    }
}

void Game::update()
{
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    float mx_world = renderer.cameraOffset.x + mouseX / renderer.zoom;
    float my_world = renderer.cameraOffset.y + mouseY / renderer.zoom;

    for (auto &inp : inputs)
    {
        inp.isHovered(mx_world, my_world);
        inp.startWire(mx_world, my_world);
    }

    for (auto &outs : outputs)
    {
        outs.isHovered(mx_world, my_world);
        outs.startWire(mx_world, my_world);
    }
}

void Game::render()
{
    float mx;
    float my;
    SDL_GetMouseState(&mx, &my);
    float mx_world = renderer.cameraOffset.x + mx / renderer.zoom;
    float my_world = renderer.cameraOffset.y + my / renderer.zoom;
    glClearColor(0.259f, 0.259f, 0.271f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    if (isDrawing)
    {
        glm::vec2 mousePos = glm::vec2(
            renderer.cameraOffset.x + mx / renderer.zoom,
            renderer.cameraOffset.y + my / renderer.zoom);

        glm::vec2 prev = activeWire->startPort->position;

        for (auto &p : activeWire->points)
        {
            renderer.DrawLine(prev.x, prev.y, p.x, p.y, 4, glm::vec4(1, 1, 1, 1));
            prev = p;
        }

        renderer.DrawLine(prev.x, prev.y, mousePos.x, mousePos.y, 4, glm::vec4(1, 1, 1, 1));
    }
    for (auto &wire : wires)
    {
        wire->Draw(renderer);
    }
    for (auto &inp : inputs)
    {
        inp.Draw(renderer);
    }
    for (auto &out : outputs)
    {
        out.Draw(renderer);
    }

    SDL_GL_SwapWindow(window);
}
