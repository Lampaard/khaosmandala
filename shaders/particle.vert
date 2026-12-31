#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in float aSize;

uniform mat4 uViewProj;
uniform float uTime;
uniform float uIntensity;

out vec4 vColor;
out float vSize;

void main() {
    vec3 pos = aPos;
    // Subtle breathing
    pos.z += sin(uTime * 0.7 + aPos.x * 0.1) * 0.05 * uIntensity;
    gl_Position = uViewProj * vec4(pos, 1.0);
    gl_PointSize = clamp(aSize * (0.8 + uIntensity * 0.3), 1.5, 8.0); // cap size for fill rate
    vColor = aColor;
    vSize = aSize;
}
