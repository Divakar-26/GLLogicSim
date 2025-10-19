#pragma once
#include <glad/glad.h>
#include "Render2D.h"
#include "Port.h"

class InputNode
{
public:

    Port outputPort;
    InputNode(float x, float y, bool state = false);

    virtual void Draw(Render2D &renderer);
    virtual bool isHovered(float mouseX, float mouseY);
    virtual void Toggle();
    virtual bool startWire(float mousex, float mousey);


    glm::vec2 position;
    float radius = 20.0f;
    bool state;
    bool isHovering;
};