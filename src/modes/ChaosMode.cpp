#include "ChaosMode.h"
#include <random>
#include <cmath>

void ChaosMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> noise(-1.0f, 1.0f);
    for (auto& part : parts) {
        glm::vec3 force(noise(rng) * p.chaos * 2.0f, noise(rng) * p.chaos * 2.0f, noise(rng) * p.chaos * 1.5f);
        part.vel += force * dt * (0.5f + p.intensity);
        part.vel *= 0.98f;
        part.pos += part.vel * dt * p.speed * 1.5f;
        if (glm::length(part.pos) > 5.0f) part.pos *= 0.85f;
        float energy = glm::length(part.vel);
        part.color = glm::vec4(0.4f + energy * 0.4f, 0.2f + p.hue * 0.5f, 0.8f - energy * 0.3f, 0.6f + p.intensity * 0.4f);
        part.size = 2.5f + energy * 3.0f;
    }
}
