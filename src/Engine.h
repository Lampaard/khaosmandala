#pragma once
#include "ParticleSystem.h"
#include "VisualMode.h"
#include "MidiInput.h"
#include "Shader.h"
#include "AudioAnalyzer.h"
#include <memory>
#include <vector>
#include <array>
#include <string>
#include <glm/glm.hpp>

enum class Quality { Low, Medium, High };

class Engine {
public:
    Engine();
    ~Engine();
    bool init();
    void update(float dt);
    void render();
    void onMidi(const MidiEvent& e);
    void chaosStrike();
    void setMode(int idx);
    void setQuality(Quality q);
    void toggleFullscreen(GLFWwindow* win);
    ModeParams& params() { return params_; }
    int currentMode() const { return modeIdx_; }
    void adaptParticles(float frameTimeMs);
    void saveCurrentPreset(const std::string& path = "preset.txt");
    void loadPresetFrom(const std::string& path = "preset.txt");
private:
    ParticleSystem particles_;
    std::vector<std::unique_ptr<VisualMode>> modes_;
    int modeIdx_ = 0;
    ModeParams params_;
    Quality quality_ = Quality::Medium;
    Shader particleShader_;
    Shader bgShader_;
    GLuint bgVao_ = 0, bgVbo_ = 0;
    float time_ = 0.0f;
    glm::mat4 viewProj_;
    std::array<float, 8> padGlow_{};
    std::array<glm::vec3, 8> padWorldPos_;
    AudioAnalyzer audio_;
    float audioMix_ = 0.45f;
    int lastNote_ = -1;
    int lastCC_ = -1;
    float lastCCVal_ = 0;
    void setupBackground();
    void applyQuality();
    void updatePads(float dt);
    void renderOverlay();
    void emitFromPad(int pad, float strength);
};
