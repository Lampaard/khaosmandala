#pragma once
#include <RtMidi.h>
#include <functional>
#include <vector>
#include <cstdint>

struct MidiEvent {
    enum Type { NoteOn, NoteOff, CC } type;
    int channel = 0;
    int note = 0;
    int velocity = 0;
};

class MidiInput {
public:
    using Callback = std::function<void(const MidiEvent&)>;
    MidiInput();
    ~MidiInput();
    bool open(int port = 0);
    void setCallback(Callback cb);
    void poll();
    std::vector<std::string> listPorts() const;
private:
    RtMidiIn* midiin_ = nullptr;
    Callback cb_;
    static void midiCallback(double deltatime, std::vector<unsigned char>* message, void* userData);
};
