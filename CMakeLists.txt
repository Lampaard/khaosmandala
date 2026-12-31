cmake_minimum_required(VERSION 3.16)
project(KhaosMandala LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies (Ubuntu: sudo apt install libglfw3-dev libgl1-mesa-dev librtmidi-dev libglm-dev)
find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

# RtMidi
find_package(RtMidi QUIET)
if(NOT RtMidi_FOUND)
    find_library(RTMIDI_LIB rtmidi)
    if(RTMIDI_LIB)
        add_library(RtMidi::rtmidi UNKNOWN IMPORTED)
        set_target_properties(RtMidi::rtmidi PROPERTIES IMPORTED_LOCATION ${RTMIDI_LIB})
    else()
        message(FATAL_ERROR "RtMidi not found. Install librtmidi-dev")
    endif()
endif()

# Optional PulseAudio for live frequency visualization
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(PULSE libpulse-simple)
endif()
if(PULSE_FOUND)
    add_definitions(-DHAVE_PULSE)
    include_directories(${PULSE_INCLUDE_DIRS})
    message(STATUS "PulseAudio found — live audio visualization enabled")
else()
    message(STATUS "PulseAudio not found — using simulated spectrum (install libpulse-dev for live)")
endif()

add_executable(khaosmandala
    src/main.cpp
    src/Shader.cpp
    src/MidiInput.cpp
    src/ParticleSystem.cpp
    src/Engine.cpp
    src/Preset.cpp
    src/AudioAnalyzer.cpp
    src/modes/WormholeMode.cpp
    src/modes/MandalaMode.cpp
    src/modes/ChaosMode.cpp
    src/modes/FlamesMode.cpp
    src/modes/IceMode.cpp
    src/modes/DragonMode.cpp
    src/modes/SacredGeometryMode.cpp
    src/modes/ElvenMode.cpp
    src/modes/DarkMode.cpp
    src/modes/HarmonyMode.cpp
)

target_include_directories(khaosmandala PRIVATE src)
target_link_libraries(khaosmandala
    glfw
    OpenGL::GL
    glm::glm
    RtMidi::rtmidi
)
if(PULSE_FOUND)
    target_link_libraries(khaosmandala ${PULSE_LIBRARIES})
endif()

if(NOT TARGET RtMidi::rtmidi)
    target_link_libraries(khaosmandala rtmidi)
endif()

target_compile_options(khaosmandala PRIVATE -Wall -Wextra -O3)
