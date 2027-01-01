#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>
#include <algorithm>
#include "Engine.h"
#include "MidiInput.h"

static Engine* gEngine = nullptr;
static MidiInput* gMidi = nullptr;
static bool gFullscreen = false;
static int gMidiPort = 0;

void keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (action != GLFW_PRESS) return;
    if (key == GLFW_KEY_ESCAPE || key == GLFW_KEY_Q) glfwSetWindowShouldClose(window, true);
    if (key == GLFW_KEY_F) {
        gFullscreen = !gFullscreen;
        GLFWmonitor* mon = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = glfwGetVideoMode(mon);
        if (gFullscreen) {
            glfwSetWindowMonitor(window, mon, 0, 0, mode->width, mode->height, mode->refreshRate);
        } else {
            glfwSetWindowMonitor(window, nullptr, 100, 100, 1280, 720, 0);
        }
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
    }
    if (key == GLFW_KEY_M && gMidi) {
        auto ports = gMidi->listPorts();
        if (!ports.empty()) {
            gMidiPort = (gMidiPort + 1) % static_cast<int>(ports.size());
            gMidi->open(gMidiPort);
            std::cout << "MIDI port: " << ports[gMidiPort] << "\n";
        } else {
            std::cout << "No MIDI ports\n";
        }
    }
    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_0 && gEngine) {
        int idx = (key == GLFW_KEY_0) ? 9 : key - GLFW_KEY_1;
        if (idx < 10) gEngine->setMode(idx);
    }
    if (key == GLFW_KEY_C && gEngine) gEngine->chaosStrike();
    if (key == GLFW_KEY_S && gEngine) gEngine->saveCurrentPreset();
    if (key == GLFW_KEY_L && gEngine) gEngine->loadPresetFrom();
}

int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 0);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "KhaosMandala", nullptr, nullptr);
    if (!window) {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetKeyCallback(window, keyCallback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW init failed\n";
        return 1;
    }

    Engine engine;
    gEngine = &engine;
    if (!engine.init()) {
        std::cerr << "Engine init failed\n";
        return 1;
    }

    MidiInput midi;
    gMidi = &midi;
    midi.setCallback([&](const MidiEvent& e) { engine.onMidi(e); });
    auto ports = midi.listPorts();
    std::cout << "MIDI ports:\n";
    for (size_t i = 0; i < ports.size(); ++i)
        std::cout << "  [" << i << "] " << ports[i] << "\n";
    if (!midi.open(0)) {
        std::cout << "No MIDI connected (press M to retry/cycle)\n";
    }

    auto last = std::chrono::high_resolution_clock::now();
    std::cout << "Keys: 1-0 modes, C chaos, F fullscreen, M cycle MIDI, Q quit\n";

    while (!glfwWindowShouldClose(window)) {
        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;
        dt = std::min(dt, 0.05f);

        engine.update(dt);
        engine.render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
