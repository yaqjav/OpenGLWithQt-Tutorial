#version 330 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texCoord;

uniform int flipU;
out vec2 uv;

void main()
{
    gl_Position = vec4(position, 0.0, 1.0);
    float u = flipU != 0 ? 1.0 - texCoord.x : texCoord.x;
    // QImage puts the top row first, while our quad assigns V=0 to its bottom.
    uv = vec2(u, 1.0 - texCoord.y);
}
