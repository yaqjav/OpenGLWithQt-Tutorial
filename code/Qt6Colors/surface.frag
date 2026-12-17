#version 330 core
uniform vec3 objectColor;
uniform vec3 lightColor;
out vec4 fragmentColor;
void main() {
    fragmentColor = vec4(objectColor * lightColor, 1.0);
}
