#pragma once
#include <vector>
#include <array>
#include <cstdint>

class AudioAnalyzer {
public:
    AudioAnalyzer();
    ~AudioAnalyzer();
    bool init();
    void update();
    bool isLive() const { return live_; }
    float bass() const { return bands_[0]; }
    float lowMid() const { return bands_[1]; }
    float mid() const { return bands_[2]; }
    float highMid() const { return bands_[3]; }
    float high() const { return bands_[4]; }
    float energy() const { return energy_; }
    const std::array<float, 5>& bands() const { return bands_; }
private:
    bool live_ = false;
    float energy_ = 0.0f;
    std::array<float, 5> bands_{};
    float phase_ = 0.0f;
    void* pa_ = nullptr;
    std::vector<float> sampleBuf_;
    bool initPulse();
    void updatePulse();
    void updateSimulated();
};
