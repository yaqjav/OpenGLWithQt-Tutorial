#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition;
uniform vec3 cameraPosition;
uniform vec3 baseColor;
uniform int mode;

out vec4 fragmentColor;

void main()
{
    const float shininess = 32.0;
    vec3 surfaceNormal = normalize(worldNormal);
    vec3 towardLight = normalize(lightPosition - worldPosition);
    vec3 towardCamera = normalize(cameraPosition - worldPosition);

    vec3 ambient = 0.12 * baseColor;
    float incidence = max(dot(surfaceNormal, towardLight), 0.0);
    vec3 diffuse = 0.70 * incidence * baseColor;

    vec3 reflectedLight = reflect(-towardLight, surfaceNormal);
    float highlight = 0.0;
    if (incidence > 0.0) {
        highlight = pow(max(dot(reflectedLight, towardCamera), 0.0), shininess);
    }
    vec3 specular = vec3(0.38 * highlight);

    vec3 color = ambient + diffuse + specular;
    if (mode == 1) {
        color = ambient;
    } else if (mode == 2) {
        color = diffuse;
    } else if (mode == 3) {
        color = specular;
    }
    fragmentColor = vec4(color, 1.0);
}
