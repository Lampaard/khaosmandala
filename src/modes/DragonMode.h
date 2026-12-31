#pragma once
#include "VisualMode.h"

class DragonMode : public VisualMode {
public:
    std::string name() const override { return "Dragon / Mythic"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
