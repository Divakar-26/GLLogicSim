#pragma once
#include "Render2D.h"
#include <vector>

class Wire {
public:
    Port* startPort = nullptr;
    Port* endPort = nullptr;

    std::vector<glm::vec2> points; // optional joints

    void Draw(Render2D &renderer) {
        if (!startPort) return;

        glm::vec2 last = startPort->position;
        for (auto& p : points) {
            renderer.DrawLine(last.x, last.y, p.x, p.y, 3, glm::vec4(1,1,0,1));
            last = p;
        }
        if (endPort) {
            renderer.DrawLine(last.x, last.y, endPort->position.x, endPort->position.y, 3, glm::vec4(1,1,0,1));
        }
    }
};
