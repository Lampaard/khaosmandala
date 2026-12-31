#pragma once
#include "VisualMode.h"

class HarmonyMode : public VisualMode {
public:
    std::string name() const override { return "Harmony / Pure"; }
    void update(ParticleSystem& ps, float dt, const ModeParams& p) override;
};
