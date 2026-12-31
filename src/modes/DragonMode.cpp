#include "DragonMode.h"
#include <cmath>
#include <random>

void DragonMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(99);
    std::uniform_real_distribution<float> n(-1.f, 1.f);
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        float phase = static_cast<float>(i) / parts.size() * 12.0f + p.speed * 1.5f;
        float bodyX = std::sin(phase * 0.7f) * 2.2f;
        float bodyY = std::cos(phase * 0.45f) * 1.4f;
        float wing = (i % 3 == 0) ? std::sin(phase * 2.0f) * 1.1f * p.intensity : 0.0f;
        part.pos = glm::vec3(bodyX + wing * 0.6f, bodyY, n(rng) * p.chaos * 0.15f);
        float fire = p.hue;
        part.color = glm::vec4(0.9f * fire + 0.2f, 0.35f + (1.0f - fire) * 0.4f, 0.15f + (1.0f - fire) * 0.7f, 0.7f + p.intensity * 0.25f);
        part.size = 3.0f + std::abs(wing) * 2.5f;
    }
}
