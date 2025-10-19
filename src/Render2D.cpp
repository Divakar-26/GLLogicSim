#include "Render2D.h"
#include <glm/gtx/rotate_vector.hpp>
#include <cmath>
#include <vector>

void Render2D::Init(int screenW, int screenH)
{
    shader = LoadShader("shaders/2d_vertex.glsl", "shaders/2d_frag.glsl");
    projection = glm::ortho(0.0f, (float)screenW, (float)screenH, 0.0f);

    glUseProgram(shader);
    glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));

    this->screenH = screenH;
    this->screenW = screenW;

    float quadVertices[8]; 
    unsigned int quadIndices[] = {0, 1, 2, 2, 3, 0};

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glGenBuffers(1, &quadEBO);

    glBindVertexArray(quadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    float lineVertices[8]; 
    unsigned int lineIndices[] = {0, 1, 2, 2, 3, 0};

    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);
    glGenBuffers(1, &lineEBO);

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lineEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(lineIndices), lineIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
}

void Render2D::ResizeViewport(int w, int h)
{
    screenW = w;
    screenH = h;
    glViewport(0, 0, w, h);
    UpdateProjection();
}

void Render2D::SetZoom(float z)
{
    zoom = glm::clamp(z, 0.1f, 10.0f);
    projection = glm::ortho(0.0f, (float)screenW / zoom, (float)screenH / zoom, 0.0f);
    glUseProgram(shader);
    glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void Render2D::SetZoomAtMouse(float newZoom, float mouseX, float mouseY)
{
    glm::vec2 mouseWorld = cameraOffset + glm::vec2(mouseX, mouseY) / zoom;

    float oldZoom = zoom;
    zoom = glm::clamp(newZoom, 0.1f, 10.0f);

    cameraOffset = mouseWorld - glm::vec2(mouseX, mouseY) / zoom;

    UpdateProjection();
}

void Render2D::UpdateProjection()
{
    projection = glm::ortho(
        cameraOffset.x,
        cameraOffset.x + (float)screenW / zoom,
        cameraOffset.y + (float)screenH / zoom,
        cameraOffset.y);

    glUseProgram(shader);
    glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void Render2D::DrawRect(float x, float y, float w, float h, glm::vec4 color)
{
    float vertices[] = {
        x, y,
        x + w, y,
        x + w, y + h,
        x, y + h};

    glUseProgram(shader);
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(color));

    glBindVertexArray(quadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Render2D::DrawLine(float x1, float y1, float x2, float y2, float thickness, glm::vec4 color)
{
    // Direction & perpendicular for thickness
    glm::vec2 dir = glm::normalize(glm::vec2(x2 - x1, y2 - y1));
    glm::vec2 perp = glm::vec2(-dir.y, dir.x) * (thickness * 0.5f);

    float vertices[] = {
        x1 + perp.x, y1 + perp.y,
        x2 + perp.x, y2 + perp.y,
        x2 - perp.x, y2 - perp.y,
        x1 - perp.x, y1 - perp.y};

    unsigned int indices[] = {0, 1, 2, 2, 3, 0};

    glUseProgram(shader);
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(color));

    glBindVertexArray(lineVAO);

    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lineEBO);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(indices), indices);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    float radius = thickness / 2.0f;
    DrawCircle(x1, y1, radius, color);
    DrawCircle(x2, y2, radius, color);
}

void Render2D::DrawCircle(float cx, float cy, float radius, glm::vec4 color, int segments)
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(cx);
    vertices.push_back(cy);

    for (int i = 0; i <= segments; ++i)
    {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = cx + radius * cosf(theta);
        float y = cy + radius * sinf(theta);
        vertices.push_back(x);
        vertices.push_back(y);
    }

    for (int i = 1; i <= segments; ++i)
    {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    unsigned int vao, vbo, ebo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glUseProgram(shader);
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(color));

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteVertexArrays(1, &vao);
}
