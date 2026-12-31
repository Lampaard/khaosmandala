#include "AudioAnalyzer.h"
#include <cmath>
#include <iostream>
#include <algorithm>

#ifdef HAVE_PULSE
#include <pulse/simple.h>
#include <pulse/error.h>
#endif

AudioAnalyzer::AudioAnalyzer() {
    sampleBuf_.resize(1024);
}

AudioAnalyzer::~AudioAnalyzer() {
#ifdef HAVE_PULSE
    if (pa_) {
        pa_simple_free(static_cast<pa_simple*>(pa_));
        pa_ = nullptr;
    }
#endif
}

bool AudioAnalyzer::init() {
#ifdef HAVE_PULSE
    if (initPulse()) {
        live_ = true;
        std::cout << "AudioAnalyzer: live PulseAudio capture\n";
        return true;
    }
#endif
    live_ = false;
    std::cout << "AudioAnalyzer: simulated spectrum (install libpulse-dev and rebuild for live audio)\n";
    return true;
}

bool AudioAnalyzer::initPulse() {
#ifdef HAVE_PULSE
    pa_sample_spec ss;
    ss.format = PA_SAMPLE_FLOAT32LE;
    ss.rate = 44100;
    ss.channels = 1;
    int error = 0;
    pa_ = pa_simple_new(nullptr, "KhaosMandala", PA_STREAM_RECORD, nullptr, "monitor", &ss, nullptr, nullptr, &error);
    if (!pa_) {
        std::cerr << "PulseAudio open failed: " << pa_strerror(error) << "\n";
        return false;
    }
    return true;
#else
    return false;
#endif
}

void AudioAnalyzer::update() {
    if (live_) updatePulse();
    else updateSimulated();
}

void AudioAnalyzer::updatePulse() {
#ifdef HAVE_PULSE
    if (!pa_) return;
    int error = 0;
    if (pa_simple_read(static_cast<pa_simple*>(pa_), sampleBuf_.data(), sampleBuf_.size() * sizeof(float), &error) < 0) return;
    float sumSq = 0, low = 0, mid = 0, high = 0;
    const size_t n = sampleBuf_.size();
    for (size_t i = 0; i < n; ++i) {
        float s = sampleBuf_[i];
        sumSq += s * s;
        if (i < n / 5) low += std::abs(s);
        else if (i < n * 3 / 5) mid += std::abs(s);
        else high += std::abs(s);
    }
    energy_ = std::min(1.0f, std::sqrt(sumSq / n) * 4.0f);
    bands_[0] = std::min(1.0f, (low / (n / 5)) * 6.0f);
    bands_[1] = std::min(1.0f, (low * 0.6f + mid * 0.4f) / n * 8.0f);
    bands_[2] = std::min(1.0f, (mid / (n * 2 / 5)) * 7.0f);
    bands_[3] = std::min(1.0f, (mid * 0.4f + high * 0.6f) / n * 8.0f);
    bands_[4] = std::min(1.0f, (high / (n * 2 / 5)) * 9.0f);
#else
    updateSimulated();
#endif
}

void AudioAnalyzer::updateSimulated() {
    phase_ += 0.016f;
    bands_[0] = 0.3f + 0.4f * std::sin(phase_ * 0.7f);
    bands_[1] = 0.25f + 0.35f * std::sin(phase_ * 1.1f + 1.0f);
    bands_[2] = 0.4f + 0.3f * std::sin(phase_ * 1.6f + 2.0f);
    bands_[3] = 0.2f + 0.4f * std::sin(phase_ * 2.2f + 0.5f);
    bands_[4] = 0.15f + 0.35f * std::sin(phase_ * 3.0f);
    energy_ = (bands_[0] * 0.5f + bands_[2] * 0.3f + bands_[4] * 0.2f);
}
