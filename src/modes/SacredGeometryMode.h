#pragma once
#include "VisualMode.h"

class SacredGeometryMode : public VisualMode {
public:
    std::string name() const override { return "Sacred Geometry"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
