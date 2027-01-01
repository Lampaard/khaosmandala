#include "Engine.h"
#include "Preset.h"
#include "modes/WormholeMode.h"
#include "modes/MandalaMode.h"
#include "modes/ChaosMode.h"
#include "modes/FlamesMode.h"
#include "modes/IceMode.h"
#include "modes/DragonMode.h"
#include "modes/SacredGeometryMode.h"
#include "modes/ElvenMode.h"
#include "modes/DarkMode.h"
#include "modes/HarmonyMode.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <random>
#include <algorithm>

Engine::Engine() : particles_(12000) {}

Engine::~Engine() {
    if (bgVbo_) glDeleteBuffers(1, &bgVbo_);
    if (bgVao_) glDeleteVertexArrays(1, &bgVao_);
}

bool Engine::init() {
    const char* vertCandidates[] = {"../shaders/particle.vert", "shaders/particle.vert", "../../shaders/particle.vert"};
    const char* fragCandidates[] = {"../shaders/particle.frag", "shaders/particle.frag", "../../shaders/particle.frag"};
    bool loaded = false;
    for (int i = 0; i < 3 && !loaded; ++i)
        loaded = particleShader_.load(vertCandidates[i], fragCandidates[i]);
    if (!loaded) {
        std::cerr << "Particle shader failed\n";
        return false;
    }
    bgShader_.load("../shaders/quad.vert", "../shaders/background.frag");
    modes_.push_back(std::make_unique<WormholeMode>());
    modes_.push_back(std::make_unique<MandalaMode>());
    modes_.push_back(std::make_unique<ChaosMode>());
    modes_.push_back(std::make_unique<FlamesMode>());
    modes_.push_back(std::make_unique<IceMode>());
    modes_.push_back(std::make_unique<DragonMode>());
    modes_.push_back(std::make_unique<SacredGeometryMode>());
    modes_.push_back(std::make_unique<ElvenMode>());
    modes_.push_back(std::make_unique<DarkMode>());
    modes_.push_back(std::make_unique<HarmonyMode>());
    setupBackground();
    applyQuality();
    for (int i = 0; i < 8; ++i) {
        float x = ((i % 4) - 1.5f) * 0.7f;
        float y = (i < 4 ? -2.8f : -3.4f);
        padWorldPos_[i] = glm::vec3(x, y, 0.0f);
    }
    updateProjection();
    audio_.init();
    std::cout << (audio_.isLive() ? "Audio: live PulseAudio\n" : "Audio: simulated spectrum (install libpulse-dev + rebuild for live)\n");
    return true;
}

void Engine::setupBackground() {
    float quad[] = {-1,-1,0,0, 1,-1,1,0, -1,1,0,1, 1,1,1,1};
    glGenVertexArrays(1, &bgVao_);
    glGenBuffers(1, &bgVbo_);
    glBindVertexArray(bgVao_);
    glBindBuffer(GL_ARRAY_BUFFER, bgVbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2*sizeof(float)));
}

void Engine::applyQuality() {
    size_t count = 8000;
    if (quality_ == Quality::Low) count = 3500;
    else if (quality_ == Quality::High) count = 14000;
    particles_.resize(count);
}

void Engine::setQuality(Quality q) { quality_ = q; applyQuality(); }

void Engine::setAspect(float aspect) {
    aspect_ = aspect;
    updateProjection();
}

void Engine::updateProjection() {
    viewProj_ = glm::perspective(glm::radians(60.0f), aspect_, 0.1f, 100.0f) *
                glm::lookAt(glm::vec3(0, 0, 6), glm::vec3(0), glm::vec3(0, 1, 0));
}

void Engine::toggleAudioMix() {
    audioMix_ = (audioMix_ > 0.5f) ? 0.15f : 0.75f;
    std::cout << "Audio mix: " << audioMix_ << "\n";
}

void Engine::setMode(int idx) {
    if (idx >= 0 && idx < static_cast<int>(modes_.size())) {
        modeIdx_ = idx;
        std::cout << "Mode: " << modes_[modeIdx_]->name() << "\n";
    }
}

void Engine::chaosStrike() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> u(0.25f, 0.9f);
    params_.intensity = u(rng);
    params_.chaos = u(rng);
    params_.speed = u(rng);
    params_.hue = u(rng);
    std::cout << "Chaos Strike!\n";
}

void Engine::onMidi(const MidiEvent& e) {
    if (e.type == MidiEvent::NoteOn) {
        lastNote_ = e.note;
        if (e.note >= 36 && e.note <= 43) {
            int pad = e.note - 36;
            padGlow_[pad] = 1.0f;
            emitFromPad(pad, e.velocity / 127.0f);
            if (pad < static_cast<int>(modes_.size())) setMode(pad);
            if (pad == 5) chaosStrike();
        } else if (e.note >= 60 && e.note <= 67) {
            auto presets = getBuiltinMidiPresets();
            int idx = e.note - 60;
            if (idx < static_cast<int>(presets.size())) {
                setMode(presets[idx].mode);
                params_ = presets[idx].params;
                std::cout << "Preset: " << presets[idx].name << "\n";
            }
        }
    } else if (e.type == MidiEvent::CC) {
        float v = e.velocity / 127.0f;
        switch (e.note) {
            case 70: params_.intensity = v; break;
            case 71: params_.chaos = v; break;
            case 72: params_.speed = v; break;
            case 73: params_.density = v; break;
            case 74: params_.hue = v; break;
        }
    }
}

void Engine::emitFromPad(int pad, float strength) {
    if (pad < 0 || pad >= 8) return;
    auto& parts = particles_.particles();
    size_t start = (pad * parts.size()) / 8;
    size_t count = std::min(size_t(30), parts.size() / 16);
    for (size_t i = 0; i < count && start + i < parts.size(); ++i) {
        auto& p = parts[start + i];
        p.pos = padWorldPos_[pad];
        p.vel = glm::vec3(0, 1.0f + strength, 0.15f);
        p.life = 1.0f;
        p.color = glm::vec4(0.9f, 0.5f + strength * 0.4f, 1.0f, 0.85f);
        p.size = 3.5f + strength * 4.0f;
    }
}

void Engine::updatePads(float dt) {
    for (auto& g : padGlow_) g = std::max(0.0f, g - dt * 2.2f);
}

void Engine::adaptParticles(float) {}

void Engine::update(float dt) {
    time_ += dt;
    updatePads(dt);
    audio_.update();
    float energy = audio_.energy();
    float bass = audio_.bass();
    params_.intensity = glm::clamp(params_.intensity * (1.0f - audioMix_ * 0.4f) + energy * audioMix_ * 0.6f, 0.0f, 1.0f);
    params_.chaos = glm::clamp(params_.chaos * 0.9f + bass * 0.1f * audioMix_, 0.0f, 1.0f);
    if (!modes_.empty())
        modes_[modeIdx_]->update(particles_, dt, params_);
}

void Engine::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glEnable(GL_PROGRAM_POINT_SIZE);
    if (bgShader_.id()) {
        bgShader_.use();
        bgShader_.setFloat("uTime", time_);
        bgShader_.setFloat("uIntensity", params_.intensity);
        glBindVertexArray(bgVao_);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
    particles_.render(particleShader_, viewProj_, time_, params_.intensity);
    glDisable(GL_BLEND);
}

void Engine::saveCurrentPreset(const std::string& path) {
    Preset p; p.mode = modeIdx_; p.params = params_;
    if (savePreset(path, p)) std::cout << "Saved\n";
}

void Engine::loadPresetFrom(const std::string& path) {
    Preset p;
    if (loadPreset(path, p)) {
        setMode(p.mode);
        params_ = p.params;
        std::cout << "Loaded\n";
    }
}

void Engine::toggleFullscreen(GLFWwindow*) {}
