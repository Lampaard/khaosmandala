#pragma once
#include "VisualMode.h"

class IceMode : public VisualMode {
public:
    std::string name() const override { return "Ice / Diamond"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
