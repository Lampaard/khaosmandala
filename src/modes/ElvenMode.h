#pragma once
#include "VisualMode.h"

class ElvenMode : public VisualMode {
public:
    std::string name() const override { return "Elven / Fantasy"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
