# KhaosMandala — Native MIDI Music Visualizer

Lightweight native Ubuntu OpenGL 3.3 music visualizer optimized for lower-end laptops (including Intel HD Graphics 5400) and live MIDI performance (Akai MPK Mini / generic controllers).

Inspired by the spirit of [randomkaaos](https://github.com/Lampaard/randomkaaos).

## Features

- Adaptive particle systems (auto-scales toward 60 FPS on integrated graphics)
- 10 visual modes: Wormhole, Mandala/Chakra, Particle Chaos, Flames, Ice/Diamond, Dragon/Mythic, Sacred Geometry, Elven/Fantasy, Dark/Infernal, Harmony/Pure
- Real-time MIDI input (pads switch modes + emit energy streams, CCs control parameters, notes/CCs load presets)
- Chaos Strike randomization
- Simple preset save/load (`preset.txt`) + 8 built-in MIDI presets
- Quality presets + adaptive particle budget
- Fullscreen toggle
- Audio frequency visualization (bass / mids / highs affect particle size, color, and intensity)
  - Live system audio via PulseAudio monitor when `libpulse-dev` is installed at build time
  - Smooth simulated spectrum otherwise (visuals still react)

## Quick Start (Ubuntu)

### 1. Install dependencies

```bash
sudo apt update
sudo apt install -y build-essential cmake \
    libglfw3-dev libgl1-mesa-dev librtmidi-dev libglm-dev \
    pkg-config libpulse-dev
```

`libpulse-dev` is optional. Without it the visualizer still runs and uses a simulated spectrum.

### 2. Clone and build

```bash
git clone https://github.com/Lampaard/khaosmandala.git
cd khaosmandala
./build.sh
```

Or manually:

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### 3. Run

From the `build/` directory:

```bash
./khaosmandala
```

The binary looks for shaders in `../shaders/` (relative to the executable).

## MIDI Mapping (Akai MPK Mini / MPC Mini friendly)

| Control                  | MIDI              | Function                                      |
|--------------------------|-------------------|-----------------------------------------------|
| Pads 1–5 (notes 36–40)   | Note On           | Switch mode + emit energy burst from pad     |
| Pad 6 (note 41)          | Note On           | Chaos Strike + energy burst                   |
| Pads 7–8 (notes 42–43)   | Note On           | Extra energy bursts from those pad positions  |
| Knob 1–5 (CC 70–74)      | CC                | Intensity / Chaos / Speed / Density / Hue    |
| Keys (notes 48–72)       | Note On           | Intensity surge                               |
| Notes 60–67              | Note On           | Load built-in MIDI preset 0–7                 |
| CC 90–97                 | CC                | Load built-in MIDI preset 0–7 (alternative)   |

## Keyboard Shortcuts

- `1`–`9`, `0` : Switch modes (0 = 10th mode)
- `C`     : Chaos Strike
- `S`     : Save current preset to `preset.txt`
- `L`     : Load preset from `preset.txt`
- `F`     : Toggle fullscreen
- `Q` / `Esc` : Quit

## Performance Tips (Intel HD Graphics 5400)

- Optimized defaults: Medium ~8k particles, Low ~3.5k, High ~14k.
- Adaptive scaler targets ~20-22 ms/frame and shrinks aggressively above 24 ms.
- MSAA disabled, point sizes capped, cheaper particle shader.
- Prefer windowed 1280×720 or lower.

## License

MIT — see [LICENSE](LICENSE).
