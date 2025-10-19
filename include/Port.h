#pragma once
#include "Render2D.h"
#include <glm/glm.hpp>

enum PortType
{
    INPUT,
    OUTPUT
};

class Port
{
public:
    Port(glm::vec2 position);

    PortType type;
    glm::vec2 position;
    float size = 10.0f;
    bool isHovering;
    

    void Draw(Render2D & renderer, glm::vec2 position);
    bool HandleHover(float mouseX, float mouseY);
};