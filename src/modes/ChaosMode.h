#pragma once
#include "VisualMode.h"

class ChaosMode : public VisualMode {
public:
    std::string name() const override { return "Particle Chaos"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
