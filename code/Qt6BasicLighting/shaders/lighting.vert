#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 mvp;

out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    // The model matrix is the identity, so local and world coordinates coincide.
    worldPosition = position;
    worldNormal = normal;
    gl_Position = mvp * vec4(position, 1.0);
}
