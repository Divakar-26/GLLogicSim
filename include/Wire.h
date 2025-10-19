#pragma once
#include "Render2D.h"
#include <vector>

class Wire
{

public:
    glm::vec2 startPos;
    glm::vec2 endPos;

    std::vector<glm::vec2> points;

    void Draw(Render2D & renderer){
        renderer.DrawLine(startPos.x ,startPos.y, endPos.x, endPos.y, 6, glm::vec4(1.0, 1.0f, 1.0f,1.0f));
    }
};