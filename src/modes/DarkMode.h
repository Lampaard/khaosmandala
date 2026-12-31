#pragma once
#include "VisualMode.h"

class DarkMode : public VisualMode {
public:
    std::string name() const override { return "Dark / Infernal"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
