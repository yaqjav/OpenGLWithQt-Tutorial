#version 330 core

uniform vec3 squareColor;
out vec4 fragmentColor;

void main()
{
    fragmentColor = vec4(squareColor, 1.0);
}
