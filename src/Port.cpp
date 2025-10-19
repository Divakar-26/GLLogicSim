#include "Port.h"

Port::Port(glm::vec2 positionm) {
    this->position = position;
}

void Port::Draw(Render2D & renderer, glm::vec2 position){
    if(isHovering){
        renderer.DrawRect(position.x - size / 2, position.y - size / 2, size, size, glm::vec4(0.5f, 0.5f, 0.5f,1.0f));
    }
    else renderer.DrawRect(position.x - size / 2, position.y - size / 2, size, size, glm::vec4(0.0f, 0.0f, 0.0f,1.0f));

}

bool Port::HandleHover(float mousex, float mousey){
    if(mousex >= position.x - size / 2 && mousex <= position.x + size / 2 && mousey >= position.y - size / 2 && mousey <= position.y + size/2){
        isHovering = true;
    }
    else isHovering = false;

    return isHovering;
}   