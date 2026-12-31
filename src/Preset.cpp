#include "Preset.h"
#include <fstream>
#include <iostream>

bool savePreset(const std::string& path, const Preset& p) {
    std::ofstream f(path);
    if (!f) return false;
    f << "mode " << p.mode << "\n";
    f << "intensity " << p.params.intensity << "\n";
    f << "chaos " << p.params.chaos << "\n";
    f << "speed " << p.params.speed << "\n";
    f << "density " << p.params.density << "\n";
    f << "hue " << p.params.hue << "\n";
    f << "name " << p.name << "\n";
    return true;
}

bool loadPreset(const std::string& path, Preset& p) {
    std::ifstream f(path);
    if (!f) return false;
    std::string key;
    while (f >> key) {
        if (key == "mode") f >> p.mode;
        else if (key == "intensity") f >> p.params.intensity;
        else if (key == "chaos") f >> p.params.chaos;
        else if (key == "speed") f >> p.params.speed;
        else if (key == "density") f >> p.params.density;
        else if (key == "hue") f >> p.params.hue;
        else if (key == "name") std::getline(f, p.name);
    }
    return true;
}

std::vector<Preset> getBuiltinMidiPresets() {
    return {
        {1, {0.35f, 0.12f, 0.4f, 0.6f, 0.15f}, "Calm Mandala"},
        {2, {0.85f, 0.78f, 0.7f, 0.9f, 0.55f}, "High Chaos"},
        {4, {0.6f, 0.25f, 0.45f, 0.75f, 0.7f}, "Ice Storm"},
        {5, {0.75f, 0.5f, 0.65f, 0.8f, 0.2f}, "Dragon Fire"},
        {6, {0.4f, 0.08f, 0.35f, 0.55f, 0.85f}, "Sacred Pure"},
        {7, {0.45f, 0.18f, 0.3f, 0.65f, 0.4f}, "Elven Glow"},
        {8, {0.9f, 0.65f, 0.55f, 0.85f, 0.05f}, "Infernal"},
        {9, {0.3f, 0.05f, 0.25f, 0.5f, 0.6f}, "Harmony"}
    };
}
