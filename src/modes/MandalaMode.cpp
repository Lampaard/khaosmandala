#include "MandalaMode.h"
#include <cmath>
#include <array>
#include <glm/gtc/type_ptr.hpp>

static const glm::vec3 CHAKRA_COLORS[7] = {
    {0.94f, 0.27f, 0.27f},
    {0.98f, 0.45f, 0.09f},
    {0.98f, 0.80f, 0.08f},
    {0.06f, 0.73f, 0.51f},
    {0.23f, 0.51f, 0.96f},
    {0.55f, 0.36f, 0.96f},
    {0.66f, 0.33f, 0.97f}
};

void MandalaMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    const int rings = 7;
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        int ring = i % rings;
        float angle = (static_cast<float>(i) / parts.size()) * 6.28318f * (3.0f + ring) + p.speed * dt * 0.8f;
        float radius = 0.6f + ring * 0.45f + std::sin(p.chaos * 4.0f + i * 0.01f) * 0.1f;
        part.pos.x = std::cos(angle) * radius;
        part.pos.y = std::sin(angle) * radius;
        part.pos.z = std::sin(angle * 2.0f + p.intensity) * 0.3f;
        glm::vec3 col = CHAKRA_COLORS[ring];
        col = glm::mix(col, glm::vec3(p.hue, 0.5f, 1.0f - p.hue), 0.15f);
        part.color = glm::vec4(col, 0.75f + p.intensity * 0.2f);
        part.size = 3.5f + ring * 0.4f;
    }
}
