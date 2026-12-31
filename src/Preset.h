#pragma once
#include "VisualMode.h"
#include <string>
#include <vector>

struct Preset {
    int mode = 0;
    ModeParams params;
    std::string name = "default";
};

bool savePreset(const std::string& path, const Preset& p);
bool loadPreset(const std::string& path, Preset& p);
std::vector<Preset> getBuiltinMidiPresets();
