#include "InputNode.h"

InputNode::InputNode(float x, float y, bool state) : outputPort(position)
{
    this->position.x = x;
    this->position.y = y;
    this->state = state;

    outputPort.type = OUTPUT;
    outputPort.size = radius;
}

void InputNode::Draw(Render2D &renderer)
{
    glm::vec4 color = state ? glm::vec4(1.0f, 0.0f, 0.0f, 1.0f) : glm::vec4(1.0f, 0.0f, 0.0f, 0.3f);

    renderer.DrawLine(position.x, position.y, position.x + 2 * radius, position.y, 3, glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
    renderer.DrawCircle(position.x, position.y, radius + 3, glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), 32);
    renderer.DrawCircle(position.x, position.y, radius, color, 32);

    glm::vec2 portPos(position.x + 2 * radius, position.y);
    outputPort.position = portPos;
    outputPort.Draw(renderer, portPos);

    if (isHovering)
    {
        renderer.DrawRect(position.x - 2 * radius, (position.y - 2 * radius) + radius / 2, 6 * radius, 3 * radius, glm::vec4(1.0f, 1.0f, 1.0f, 0.3f));
    }
}

bool InputNode::isHovered(float mouseX, float mouseY)
{
    float dist = glm::distance(position, glm::vec2(mouseX, mouseY));

    if (mouseX >= position.x - 2 * radius && mouseX <= (position.x - 2 * radius) + 4 * radius && mouseY >= (position.y - 2 * radius) + radius / 2 && mouseY <= ((position.y - 2 * radius) + radius / 2) + 3 * radius)
    {
        isHovering = true;
    }
    else
        isHovering = false;
    return dist <= radius;
}

void InputNode::Toggle()
{
    state = !state;
}

bool InputNode::startWire(float mousex, float mousey)
{
    return outputPort.HandleHover(mousex, mousey);
}
