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

struct GLFWwindow;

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
    void setAspect(float aspect);
    void toggleAudioMix();
    void toggleFullscreen(GLFWwindow* win);
    ModeParams& params() { return params_; }
    int currentMode() const { return modeIdx_; }
    void saveCurrentPreset(const std::string& path = "preset.txt");
    void loadPresetFrom(const std::string& path = "preset.txt");
private:
    ParticleSystem particles_;
    std::vector<std::unique_ptr<VisualMode>> modes_;
    int modeIdx_ = 0;
    ModeParams params_;
    Quality quality_ = Quality::Medium;
    float time_ = 0.0f;
    float aspect_ = 16.0f / 9.0f;
    Shader particleShader_;
    Shader bgShader_;
    GLuint bgVao_ = 0, bgVbo_ = 0;
    glm::mat4 viewProj_;
    AudioAnalyzer audio_;
    float audioMix_ = 0.6f;
    int lastNote_ = -1;
    int lastCC_ = -1;
    float lastCCVal_ = 0.0f;
    std::array<glm::vec3, 8> padWorldPos_;
    std::array<float, 8> padGlow_{};
    void setupBackground();
    void applyQuality();
    void emitFromPad(int pad, float strength);
    void updatePads(float dt);
    void adaptParticles(float frameTimeMs);
    void updateProjection();
};
