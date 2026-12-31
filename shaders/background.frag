#version 330 core
in vec2 vUV;
out vec4 FragColor;
uniform float uTime;
uniform float uIntensity;
uniform float uHue;
uniform int uMode; // 0=wormhole bg, etc.

void main() {
    vec2 uv = vUV * 2.0 - 1.0;
    float r = length(uv);
    vec3 col = vec3(0.02, 0.01, 0.04);
    // Simple radial vignette + subtle energy
    col += vec3(0.05, 0.02, 0.1) * (1.0 - r) * uIntensity;
    FragColor = vec4(col, 1.0);
}
