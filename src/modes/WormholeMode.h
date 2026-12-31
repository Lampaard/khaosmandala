#pragma once
#include "VisualMode.h"

class WormholeMode : public VisualMode {
public:
    std::string name() const override { return "Wormhole"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
