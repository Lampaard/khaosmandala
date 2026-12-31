#pragma once
#include "VisualMode.h"

class FlamesMode : public VisualMode {
public:
    std::string name() const override { return "Electronic Flames"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
