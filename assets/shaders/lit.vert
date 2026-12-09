#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;
uniform vec3 uCurveOrigin;
uniform bool uCurvedHorizon;
uniform float uCurveStrength;

out vec3 vWorldPos;
out vec3 vNormal;

void main() {
    vec4 world = uModel * vec4(aPosition, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;

    if (uCurvedHorizon) {
        vec2 offset = world.xz - uCurveOrigin.xz;
        world.y -= dot(offset, offset) * uCurveStrength;
    }
    gl_Position = uProj * uView * world;
}
