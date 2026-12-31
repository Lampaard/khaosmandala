#version 330 core
in vec4 vColor;
in float vSize;
out vec4 FragColor;

void main() {
    // Cheaper circular point for low fill-rate iGPUs (Intel HD 5400)
    vec2 uv = gl_PointCoord - vec2(0.5);
    float dist2 = dot(uv, uv);
    if (dist2 > 0.25) discard;
    float alpha = (1.0 - dist2 * 4.0) * vColor.a; // linear falloff, fewer ops
    FragColor = vec4(vColor.rgb, alpha);
}
