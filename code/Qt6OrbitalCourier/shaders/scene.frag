#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 cameraPosition;
uniform vec3 lightPosition;
uniform vec3 baseColor;
uniform bool floorGrid;

out vec4 fragmentColor;

void main()
{
    vec3 surfaceColor = baseColor;
    if (floorGrid) {
        // Draw a line at every integer X or Z, with a soft edge about one pixel wide.
        vec2 distanceToLine = abs(fract(worldPosition.xz + 0.5) - 0.5);
        vec2 edges = 1.0 - smoothstep(vec2(0.0), fwidth(worldPosition.xz), distanceToLine);
        surfaceColor += vec3(0.05) * max(edges.x, edges.y);
    }

    vec3 n = normalize(worldNormal);
    vec3 towardLight = normalize(lightPosition - worldPosition);
    vec3 towardCamera = normalize(cameraPosition - worldPosition);
    float incidence = max(dot(n, towardLight), 0.0);

    vec3 ambient = 0.30 * surfaceColor;
    vec3 diffuse = 0.63 * incidence * surfaceColor;
    vec3 reflectedLight = reflect(-towardLight, n);
    float highlight = incidence > 0.0 ? pow(max(dot(reflectedLight, towardCamera), 0.0), 24.0) : 0.0;
    vec3 specular = vec3(0.17 * highlight);
    fragmentColor = vec4(ambient + diffuse + specular, 1.0);
}
