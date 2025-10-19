#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 uProjection;
uniform vec4 uColor; // vec4 now includes alpha

out vec4 vColor;     // pass alpha to fragment shader

void main()
{
    vColor = uColor;
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
}
