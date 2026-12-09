#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;

uniform vec3 uColor;
uniform vec3 uSunDir;
uniform vec3 uSkyColor;
uniform vec3 uCameraPos;

out vec4 fragColor;

void main() {
    vec3 n = normalize(vNormal);
    vec3 toSun = normalize(-uSunDir);
    vec3 toCamera = normalize(uCameraPos - vWorldPos);

    float ndl = max(dot(n, toSun), 0.0);
    float banded = smoothstep(0.0, 0.08, ndl) * 0.55 + ndl * 0.45;
    float rim = pow(1.0 - max(dot(n, toCamera), 0.0), 3.0);

    vec3 color = uColor * (0.35 * uSkyColor + 0.85 * banded) + rim * 0.3 * uSkyColor;
    fragColor = vec4(color, 1.0);
}
