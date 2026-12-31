#include "MidiInput.h"
#include <iostream>

MidiInput::MidiInput() {
    try {
        midiin_ = new RtMidiIn();
    } catch (RtMidiError& e) {
        std::cerr << "RtMidi error: " << e.getMessage() << "\n";
    }
}

MidiInput::~MidiInput() {
    if (midiin_) {
        midiin_->closePort();
        delete midiin_;
    }
}

bool MidiInput::open(int port) {
    if (!midiin_) return false;
    unsigned int nPorts = midiin_->getPortCount();
    if (nPorts == 0) {
        std::cerr << "No MIDI ports available\n";
        return false;
    }
    int chosen = port;
    for (unsigned int i = 0; i < nPorts; ++i) {
        std::string name = midiin_->getPortName(i);
        if (name.find("MPK") != std::string::npos || name.find("Akai") != std::string::npos) {
            chosen = i;
            break;
        }
    }
    try {
        midiin_->openPort(chosen);
        midiin_->ignoreTypes(false, false, false);
        midiin_->setCallback(&MidiInput::midiCallback, this);
        std::cout << "Opened MIDI port: " << midiin_->getPortName(chosen) << "\n";
        return true;
    } catch (...) {
        return false;
    }
}

void MidiInput::setCallback(Callback cb) { cb_ = std::move(cb); }

void MidiInput::poll() {}

std::vector<std::string> MidiInput::listPorts() const {
    std::vector<std::string> ports;
    if (!midiin_) return ports;
    for (unsigned int i = 0; i < midiin_->getPortCount(); ++i)
        ports.push_back(midiin_->getPortName(i));
    return ports;
}

void MidiInput::midiCallback(double, std::vector<unsigned char>* message, void* userData) {
    if (!message || message->size() < 2) return;
    auto* self = static_cast<MidiInput*>(userData);
    if (!self->cb_) return;
    unsigned char status = message->at(0);
    int channel = (status & 0x0F) + 1;
    int cmd = status & 0xF0;
    MidiEvent ev;
    ev.channel = channel;
    if (cmd == 0x90 && message->size() >= 3 && message->at(2) > 0) {
        ev.type = MidiEvent::NoteOn;
        ev.note = message->at(1);
        ev.velocity = message->at(2);
    } else if (cmd == 0x80 || (cmd == 0x90 && message->at(2) == 0)) {
        ev.type = MidiEvent::NoteOff;
        ev.note = message->at(1);
        ev.velocity = 0;
    } else if (cmd == 0xB0 && message->size() >= 3) {
        ev.type = MidiEvent::CC;
        ev.note = message->at(1);
        ev.velocity = message->at(2);
    } else return;
    self->cb_(ev);
}
