#include "FlamesMode.h"
#include <cmath>
#include <random>

void FlamesMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(123);
    std::uniform_real_distribution<float> n(-1.f, 1.f);
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        part.vel.y += (0.8f + p.intensity) * dt;
        part.vel.x += n(rng) * p.chaos * 0.6f;
        part.vel *= 0.96f;
        part.pos += part.vel * dt * p.speed;
        if (part.pos.y > 4.0f) {
            part.pos = glm::vec3(n(rng) * 2.5f, -3.0f, n(rng) * 0.8f);
            part.vel = glm::vec3(0, 0.5f, 0);
        }
        float heat = std::clamp(part.pos.y * 0.3f + 0.5f, 0.0f, 1.0f);
        part.color = glm::vec4(1.0f, 0.3f + heat * 0.5f * p.intensity, 0.05f, 0.5f + heat * 0.5f);
        part.size = 4.0f + heat * 5.0f * p.intensity;
    }
}
