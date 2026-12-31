#include "HarmonyMode.h"
#include <cmath>

void HarmonyMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        float a = static_cast<float>(i) * 0.015f + p.speed * 0.3f;
        float r = 1.2f + std::sin(a * 3.0f) * 0.4f * (1.0f - p.chaos);
        part.pos.x = std::cos(a) * r;
        part.pos.y = std::sin(a * 1.5f) * r * 0.8f;
        part.pos.z = std::cos(a * 2.0f) * 0.3f;
        part.color = glm::vec4(0.9f, 0.85f + p.hue * 0.1f, 0.7f + (1.0f - p.hue) * 0.2f, 0.5f + p.intensity * 0.3f);
        part.size = 2.2f + std::sin(a) * 1.0f;
    }
}
