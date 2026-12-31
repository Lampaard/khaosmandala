#include "ElvenMode.h"
#include <cmath>
#include <random>

void ElvenMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(42);
    std::uniform_real_distribution<float> n(-1.f, 1.f);
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        float phase = static_cast<float>(i) * 0.03f + p.speed * 0.4f;
        part.pos.x += std::sin(phase + part.pos.y) * dt * 0.3f * p.intensity;
        part.pos.y += std::cos(phase * 0.7f) * dt * 0.25f;
        if (part.pos.y > 3.5f) part.pos.y = -3.0f;
        float glow = 0.6f + 0.4f * std::sin(phase * 2.0f + p.hue);
        part.color = glm::vec4(0.3f + glow * 0.4f, 0.7f + glow * 0.2f, 0.4f + (1.0f - p.hue) * 0.4f, 0.45f + p.intensity * 0.4f);
        part.size = 2.0f + glow * 2.5f;
    }
}
