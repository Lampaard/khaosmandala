#pragma once
#include "VisualMode.h"

class MandalaMode : public VisualMode {
public:
    std::string name() const override { return "Mandala / Chakra"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
