# faust_min

A high-fidelity physical modeling music synthesis plugin and sequencing engine for Flutter, powered by **Faust**.

`faust_min` is a full-fledged, real-time computational acoustics engine based on Faust. Instead of relying on static, multi-gigabyte sample libraries, `faust_min` mathematically simulates the physical properties of instruments (string tension, resonance, air pressure, tube length) to generate expressive, realistic audio directly on-device with minimal CPU and memory overhead.

> **Listen to Live Samples:** Hear Indian Classical, Western Classical, Chinese Classical, and Jazz excerpts synthesized directly by `faust_min` from tiny plain-text UML scores at [moonypanda.com/opensource.html#samples](https://moonypanda.com/opensource.html#samples).

## 🌟 Key Features

### 🎸 60+ Physically Modeled Instruments
The engine ships with an extensive, highly optimized library of over 60 real-time physical models, covering a vast array of global instruments:
*   **Western:** Electric/Acoustic Guitars, Pianos, Violins, Cellos, Saxophones, Bass, Flutes, Drum Kits.
*   **Indian Classical & Folk:** Sitar, Sarod, Harmonium, Santoor, Bansuri, Tanpura, Tumbi, Tabla, Mridangam, Ghatam, Dhol, Dholak.
*   **Chinese Classical & Nature:** Guzheng, Erhu, Dizi, Dagu, Wind, Thunder, Chougong.
*   **Electronic & Ambient:** Tibetan Singing Bowls, Rainmakers, Synths, Vocal Formant Synthesizers.

### 🎹 Advanced Polyphony & Multithreading
*   **Dynamic Voice Allocation:** Built-in polyphonic support allows multiple notes to ring out simultaneously without cutting each other off. Available for Piano, Guitars, Harmonium, Tanpura, and expanding across additional instruments.
*   **Persistent Thread Pool:** Driven by a highly performant `FaustMixer` thread pool that renders heavy DSP algorithms concurrently across multiple CPU cores, avoiding UI thread blocks completely.
*   **Sample-Accurate Timing:** Perfect for high-density, multi-instrument sequencing.

### 🎼 The Universal Music Language (UML) Sequencer
`faust_min` includes a deeply integrated, zero-latency **Sequence Orchestrator** capable of parsing plain-text `.usq` and `.trk` files into multi-track musical arrangements. The sequencer natively adapts to multiple musical notations:
*   **Western Notation:** Standard `C4`, `D#5`, `Eb` formatting.
*   **Indian Solfège (Sargam):** Fully parses `Sa`, `Re`, `Ga`, `Ma`, `Pa`, `Dha`, `Ni` using 22-Shruti frequency ratios.
*   **Percussion Bols/Strokes:** Unpitched parsing of specific strokes like `Dha`, `Ge`, `Dhin` for Tabla, Konnakol for Mridangam, or `Kik`, `Snr`, `Hat` for drum kits.

## 🚀 Getting Started

### Installation
Add `faust_min` to your `pubspec.yaml`:
```yaml
dependencies:
  faust_min: ^0.8.2
```

### Initialization
Before creating instruments or sequences, initialize the engine and the audio mixer:

```dart
import 'package:faust_min/faust_min.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();

  // Extract the bundled DSP assets to app storage and configure the
  // native C++ engines. Unchanged files are skipped on subsequent launches.
  await FaustEngine.init();

  // Configure the mixer with a sample rate (48 kHz) and start the audio device.
  FaustMixer.instance.init(48000);
  FaustMixer.instance.start();

  // ... create instruments / sequences below
}
```

All instruments and sequences must be created with the same sample rate as the mixer (48 kHz).

### Basic Instrument Usage
Generate high-fidelity audio on the fly:
```dart
import 'package:faust_min/faust_min.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await FaustEngine.init();
  FaustMixer.instance.init(48000);

  // Create a Flute instance (Instrument ID 10; defaults to StaticCompiled at the mixer's sample rate)
  final flute = FaustInstrument.create(10);

  // Play a note (Frequency, Velocity)
  flute.noteOn(freq: 440.0, velocity: 0.8);

  // Apply real-time physical parameter modulations
  flute.setParameter("breath_pressure", 0.9);
  flute.setParameter("vibrato_depth", 0.05);

  // Let it ring, then release
  flute.noteOff();
}
```

### Mixer Controls (Tracks, Mute/Unmute & FX)
Every registered instrument lives on a mixer track you can mute, unmute, automate and shape with per-track FX — all without touching the audio thread:

```dart
import 'package:faust_min/faust_min.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await FaustEngine.init();
  final mixer = FaustMixer.instance;
  mixer.init(48000);

  // --- Set up the mix in STATIC weight mode ---
  // STATIC fixes each track to the exact weight you give it here,
  // so registration order can't rebalance your mix underneath you.
  mixer.setWeightMode(0);

  // Register instruments — each returns a mixer track ID
  // (sampleRate is optional and defaults to the mixer's rate).
  final flute = FaustInstrument.create(10);
  final sitar = FaustInstrument.create(9);
  final tFlute = mixer.registerInstrument(flute, 1.0);
  final tSitar = mixer.registerInstrument(sitar, 0.8);

  // Start the audio device, then switch to DYNAMIC mode so weights
  // can be adjusted in real time (auto-normalised to keep sum = 1.0).
  mixer.start();
  mixer.setWeightMode(1);

  // Mute / unmute tracks. Muted tracks skip DSP rendering entirely.
  mixer.muteTrack(tFlute);
  print(mixer.getTrackMute(tFlute)); // true

  // Atomically un-gate multiple tracks for sample-tight sync.
  mixer.unmuteTracks([tFlute, tSitar]);

  // Real-time level automation (DYNAMIC mode).
  mixer.setTrackWeight(tFlute, 0.5);
  mixer.setTrackWeight(tSitar, 0.7);

  // Per-track envelopes (times in seconds, linear/exponential/S-curve).
  mixer.setTrackEnvelope(tFlute,
      [0.0, 0.05, 1.0],   // times
      [0.0, 1.0, 1.0],    // values
      [2]);               // interp: 0=linear, 1=exponential, 2=S-curve

  // Per-track FX chain.
  mixer.setTrackEQ(tFlute, 2.0, 1.5);
  mixer.setTrackReverbSend(tFlute, 0.25);
  mixer.setTrackEcho(tSitar, 0.3, feedback: 0.35, delaySec: 0.22);

  // Global output level.
  mixer.masterGain = 0.9;
}
```

### Track weight modes (STATIC vs DYNAMIC)
The mixer's weight system has two modes, switched with `setWeightMode(int)`:

* **STATIC (0)** — the default during setup. Each track keeps the exact weight
  you pass to `registerInstrument()` / `addTrack()`. `setTrackWeight()` has no
  effect here.
* **DYNAMIC (1)** — for live control. `setTrackWeight()` applies changes in
  real time, and the mixer **auto-normalises** all active track weights so
  their sum stays at `1.0`. This prevents master-bus clipping and keeps the
  level stable when tracks are added or removed mid-performance.

The recommended pattern is to configure the initial mix in STATIC mode, start
the device, then flip to DYNAMIC for real-time level automation.

### Advanced Multi-Instrument Sequencing
Orchestrate a massive arrangement using the UML Sequencer:

```dart
import 'package:faust_min/faust_min.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await FaustEngine.init();
  FaustMixer.instance.init(48000);
  FaustMixer.instance.start();

  final orchestrator = SequenceOrchestrator();

  // Define a Tumbi sequence using Indian notation and parameter overrides
  String tumbiUML = '''
  grid: 4
  bpm: 120
  instrument: tumbi
  notation: Indian
  basefreq: 659.25
  vibrato_depth: 0.08
  vibrato_rate: 7.0

  5Sa . . 5Re . 5Ga . . 5Re . . 5Sa . . . 
  ''';

  // Define a Dhol sequence using Percussion strokes
  String dholUML = '''
  grid: 4
  bpm: 120
  instrument: dhol

  Dha . . Na Na . . Tin Na . . Dha Dha . . Na
  ''';

  // Load and play flawlessly synchronized
  orchestrator.addSequence("Tumbi", tumbiUML);
  orchestrator.addSequence("Dhol", dholUML);

  orchestrator.play();
}
```

## 🔨 Build Process (Native Engine)

The native engine must be built with **CMake** — there is no other supported build path.

### Prerequisites
*   CMake 3.10+
*   A C++17 compiler (GCC/Clang)
*   Faust compiler (`faust`) on `PATH` — the build auto-compiles every `assets/dsp/*.dsp` file into a generated `Faust<Name>DSP.hpp` header whenever the DSP changes
*   FFTW3 (`libfftw3`) — required only by `test_instruments`

### Configure
Run CMake from the `linux/` directory (the CMake root that includes `src/`), into a build directory:

```bash
cmake -S linux -B build-release -DCMAKE_BUILD_TYPE=Release
```

### Build — always in one shot
Whenever the `faust_min` core is modified (any `.dsp`, any `src/*.cpp`/`*.hpp`, or any `assets/dsp/*.csv`), **all artifacts must be built together in a single invocation** — never build only one artifact:

```bash
cmake --build build-release -j$(nproc)
# or equivalently
make -C build-release -j$(nproc)
```

This is mandatory because every test binary (`test_sequence`, `test_mixer`, `test_instruments`) links against the `faust_min` shared library, and `faust_min` post-build syncs all DSP CSV lookup tables. Building one test in isolation leaves the others linked against a stale core — the whole set (engine + all test binaries) must be rebuilt together so they stay in lockstep. CMake tracks the generated DSP headers automatically, so this is safe and incremental.

### Artifacts
*   `build-release/shared/libfaust_min.so` — the engine (bundled by the Flutter Linux plugin).
*   `build-release/shared/test_instruments`, `test_mixer`, `test_sequence` — test binaries (also reachable via `build-release/`).
*   DSP calibration CSVs are auto-synced to both `assets/dsp/` and `build-release/assets/dsp/` on every build.

### Running tests
Test binaries resolve `libfaust_min.so` via the build dir, so run them from the repo root with `LD_LIBRARY_PATH` set:

```bash
LD_LIBRARY_PATH=build-release/shared ./build-release/test_instruments <id> f=220 v=0.8 s=0 --render
```

## 🏗 Architecture & Stability

Legacy C++ audio libraries often suffer from thread-safety issues, `SIGSEGV` crashes, and timing drift when used in a modern, multithreaded environment like Flutter's Dart Isolates. 

`faust_min` solves this. The underlying DSP code is generated by **Faust (Functional Audio Stream)**, which outputs completely stateless, re-entrant, memory-safe C++ arrays that are fully decoupled from the UI. This ensures **industrial-grade stability** and zero latency for professional audio applications.

## 🚀 Roadmap
- **Enhanced Playing Techniques:** Support for enhanced playing techniques for all instruments.
- **Enhanced Mixer:** Support for chaining (parallel/serial) various DSP elements like echo, bandpass, etc.
- **More wrappers:** Currently only Dart but in future Java, and Python too.    

## 📄 License
This project is licensed under the **MIT License**.
