#pragma once

#include "shader_util.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Render2D
{

public:
    unsigned int shader;
    glm::mat4 projection;

    void Init(int screenW, int screenH);
    void DrawRect(float x, float y, float w, float h, glm::vec4 color);
    void DrawLine(float x1, float y1, float x2, float y2, float thickness, glm::vec4 color);
    void DrawCircle(float cx, float cy, float radius, glm::vec4 color, int segments = 32);

    void ResizeViewport(int w, int h);
    void SetZoom(float z);
    void SetZoomAtMouse(float newZoom, float mouseX, float mouseY);
    void UpdateProjection();

    bool isPanning = false;
    glm::vec2 lastMousePos = {0.0f, 0.0f};
    glm::vec2 cameraOffset = {0.0f, 0.0f};
    float zoom = 1.0f;

private:
    int screenW, screenH;

    unsigned int quadVAO = 0, quadVBO = 0, quadEBO = 0;
    unsigned int lineVAO = 0, lineVBO = 0, lineEBO = 0;
};