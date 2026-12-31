#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>
#include "Engine.h"
#include "MidiInput.h"

static Engine* gEngine = nullptr;
static bool gFullscreen = false;

void keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (action != GLFW_PRESS) return;
    if (key == GLFW_KEY_ESCAPE || key == GLFW_KEY_Q) glfwSetWindowShouldClose(window, true);
    if (key == GLFW_KEY_F) {
        gFullscreen = !gFullscreen;
        GLFWmonitor* mon = gFullscreen ? glfwGetPrimaryMonitor() : nullptr;
        const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
        if (gFullscreen)
            glfwSetWindowMonitor(window, mon, 0, 0, mode->width, mode->height, mode->refreshRate);
        else
            glfwSetWindowMonitor(window, nullptr, 100, 100, 1280, 720, 0);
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

    Engine engine;
    gEngine = &engine;
    if (!engine.init()) {
        std::cerr << "Engine init failed\n";
        return 1;
    }

    MidiInput midi;
    midi.setCallback([&](const MidiEvent& e) { engine.onMidi(e); });
    if (!midi.open()) {
        std::cout << "Running without MIDI (no ports or open failed)\n";
    }

    auto last = std::chrono::high_resolution_clock::now();
    std::cout << "KhaosMandala running. Keys: 1-0 modes, C chaos, S/L preset, F fullscreen, Q quit\n";

    while (!glfwWindowShouldClose(window)) {
        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;
        dt = std::min(dt, 0.05f);

        float frameMs = dt * 1000.0f;
        engine.adaptParticles(frameMs);
        engine.update(dt);
        engine.render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
