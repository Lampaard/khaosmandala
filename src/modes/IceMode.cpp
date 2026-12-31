#include "IceMode.h"
#include <cmath>
#include <random>

void IceMode::update(ParticleSystem& ps, float dt, const ModeParams& p) {
    auto& parts = ps.particles();
    static std::mt19937 rng(7);
    std::uniform_real_distribution<float> n(-1.f, 1.f);
    for (size_t i = 0; i < parts.size(); ++i) {
        auto& part = parts[i];
        part.vel.y -= 0.3f * dt * p.speed;
        part.pos += part.vel * dt;
        if (part.pos.y < -4.0f) {
            part.pos = glm::vec3(n(rng) * 3.5f, 3.5f, n(rng) * 1.5f);
            part.vel = glm::vec3(0, -0.2f, 0);
        }
        float sparkle = std::sin(i * 0.7f + p.hue * 6.0f) * 0.5f + 0.5f;
        part.color = glm::vec4(0.7f + sparkle * 0.3f, 0.85f + p.intensity * 0.1f, 1.0f, 0.55f + sparkle * 0.4f);
        part.size = 2.0f + sparkle * 3.5f;
    }
}
