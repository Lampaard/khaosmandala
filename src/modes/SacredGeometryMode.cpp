#include "SacredGeometryMode.h"
#include <cmath>

void SacredGeometryMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    const float golden = 1.6180339887f;
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        int layer = i % 6;
        float angle = (static_cast<float>(i) / parts.size()) * 6.28318f * (layer + 1) + p.speed * 0.6f;
        float radius = 0.4f + layer * 0.55f * golden * 0.3f;
        part.pos.x = std::cos(angle) * radius;
        part.pos.y = std::sin(angle) * radius;
        part.pos.z = std::cos(angle * 2.0f) * 0.25f * p.chaos;
        float purity = 0.7f + 0.3f * std::sin(angle + p.hue * 4.0f);
        part.color = glm::vec4(0.85f * purity, 0.75f * purity, 0.4f + 0.5f * (1.0f - p.hue), 0.6f + p.intensity * 0.3f);
        part.size = 2.8f + layer * 0.35f;
    }
}
