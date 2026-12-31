#include "WormholeMode.h"
#include <glm/gtc/constants.hpp>
#include <cmath>

void WormholeMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        float angle = std::atan2(part.pos.y, part.pos.x);
        float radius = std::sqrt(part.pos.x * part.pos.x + part.pos.y * part.pos.y);
        float swirl = p.speed * 1.5f + p.chaos * 0.8f;
        angle += swirl * dt * 2.0f;
        radius = std::max(0.05f, radius - p.speed * dt * 1.2f);
        part.pos.x = std::cos(angle) * radius;
        part.pos.y = std::sin(angle) * radius;
        part.pos.z += (p.intensity - 0.5f) * dt * 0.4f;
        float hueShift = p.hue + radius * 0.1f;
        part.color = glm::vec4(
            0.25f + 0.5f * std::sin(hueShift),
            0.15f + 0.6f * p.intensity,
            0.75f + 0.25f * std::cos(hueShift * 1.4f),
            0.65f + p.intensity * 0.35f
        );
        part.size = 3.0f + (1.0f - radius) * 4.0f * p.intensity;
        if (radius < 0.1f) {
            float a = static_cast<float>(i) / parts.size() * 6.28f;
            part.pos = glm::vec3(std::cos(a) * 4.0f, std::sin(a) * 4.0f, (static_cast<float>(i % 20) - 10.0f) * 0.2f);
        }
    }
}
