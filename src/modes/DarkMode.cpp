#include "DarkMode.h"
#include <cmath>
#include <random>

void DarkMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(13);
    std::uniform_real_distribution<float> n(-1.f, 1.f);
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        float angle = static_cast<float>(i) / parts.size() * 6.28f + p.chaos * 2.0f;
        float spike = (i % 5 == 0) ? 1.8f + p.intensity : 0.6f;
        part.pos.x = std::cos(angle) * spike;
        part.pos.y = std::sin(angle * 1.3f) * spike * 0.7f;
        float heat = 0.4f + 0.6f * std::abs(std::sin(angle + p.speed));
        part.color = glm::vec4(0.7f * heat + 0.2f, 0.05f + heat * 0.15f, 0.05f, 0.55f + p.intensity * 0.35f);
        part.size = 2.5f + spike * 1.5f;
    }
}
