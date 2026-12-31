#pragma once
#include "ParticleSystem.h"
#include <string>

struct ModeParams {
    float intensity = 0.6f;
    float chaos = 0.3f;
    float speed = 0.5f;
    float density = 0.7f;
    float hue = 0.6f;
};

class VisualMode {
public:
    virtual ~VisualMode() = default;
    virtual std::string name() const = 0;
    virtual void update(ParticleSystem& ps, float dt, const ModeParams& p) = 0;
    virtual void onChaosStrike(ModeParams& p) {}
};
