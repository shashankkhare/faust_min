## 0.8.4

* **12 New Physically Modeled Instruments (IDs `56–67`)**:
  * **Indian Folk & Classical Percussion**: `dholak_bayan` (56), `dholak_dayan` (57), `ghungroo` (58), `clap` (61 — Peltola 2007 2-pole palm resonator + Repp 1987 2.5 kHz notch + hall echo), `manjira` (66 — open/closed bronze hand cymbals), and `kartal` (67 — hardwood clapper + brass jingle zills).
  * **Plucked Strings**: `benjo` (59 — Indian bulbul tarang with melodic/jhala courses), `mandolin` (63 — paired double-course archtop with `strike 0–3` pick/chop/tremolo/dolce & `detune` 0–10 cents), and `ektara` (65 — Baul single-string gourd lute with `strike 0–3` drone/bamboo squeeze/muted/bounce).
  * **Sustained Wind & Bowed Strings**: `whistle` (60 — Helmholtz lip-cavity whistle), `shehnai` (62 — conical quadruple-reed with `strike 0–3` legato/tongued/overblown/soft), and `sarangi` (64 — Helmholtz slip-stick bowed gut string, carved wood + goatskin body modes, and 4-string `1×/1.5×/2×/3×` sympathetic *taraf* halo).
* **Full Gain & Pitch Calibration**:
  * Added calibrated `.csv` gain LUTs for all 12 new instruments and chromatic `*_calibration.csv` pitch-correction tables for `shehnai`, `mandolin`, `sarangi`, and `ektara`.
  * Registered `whistle` (60), `shehnai` (62), and `sarangi` (64) in `InstrumentMapper::isLegato`.

## 0.8.3

* **Bayan Physical Model (`bayan.dsp`)**:
  * Switched exciter to a `dagu`-style clean impulse (`gate : ba.impulsify * velocity`) blended with soft low-passed palm noise for taut skin definition without hollow cardboard puff.
  * Switched `wgA`/`wgB` delay lines from `de.fdelay` to cubic Lagrange interpolation (`de.fdelay3`) for smoother pitch sweeps during the decay tail.
  * Added post-`tanh` `fi.lowpass(2, 950.0)` filter to remove harsh saturation crackle while preserving warmth.
  * Balanced `syahi_waveguide` (`* 0.25`), `myResonator` input (`0.01`), and `bowl_resonance` air-cavity cushion (`Q = 1.4`, mix `0.35`).
  * Improved *meend* response (`meend_inc_freq` default `3.5`, `en.ar(0.045, 0.45, gate)`, velocity floor `0.55 + 0.45 * velocity`, `maidan_damping` `0.45`).
* **Dayan Physical Model (`dayan.dsp`)**:
  * Fixed `dynamicDrive` `ba.selectn` arity from `4` to `5` (`strike = 4` / `Na` now gets its own `1.5` drive slot instead of clamping to `Tin`).
* **Santoor Physical Model (`santoor.dsp`)**:
  * Added `sympathetic` control slider (`0.0–2.0`, default `1.0`, smoothed) to scale sympathetic string halo per sequence, and updated `santoor.csv` calibration.
* **Tanpura Physical Model (`tanpura.dsp`)**:
  * Reduced output gain by 15% (`204.39098` → `173.73233`) for better ensemble balance.

## 0.8.2

* **Voice-Level Parallelism in `FaustMixer`**:
  * Distributed active voices of polyphonic instruments (Guzheng, Piano, Guitars, Harmonium, Santoor, Tanpura, Bass) individually across the persistent worker thread pool (`beginParallelVoiceBlock`, `renderSingleVoiceParallel`, `endParallelVoiceBlock`), eliminating single-core bottlenecks with zero extra RAM and bit-exact AGC output (~1.9× faster polyphonic ensemble rendering).
* **iOS & macOS C++17 Build Fix**:
  * Set `CLANG_CXX_LANGUAGE_STANDARD = c++17` (`-std=c++17`) in `ios/faust_min.podspec` and `macos/faust_min.podspec`, and replaced `std::clamp` in `FaustInstrument.cpp` for full Xcode C++ compatibility.

## 0.8.1

* **Harmonium Physical Model (`harmonium.dsp`)**:
  * Reduced pre-`tanh` reed overdrive (`1.1 + pres * 1.4`) to prevent clipping at higher velocities, tamed low-mid `135 Hz` / `340 Hz` wooden box hum resonances, added a `160 Hz` 2nd-order sub-hum high-pass filter, and added `fi.dcblocker` + soft headroom ceiling.
* **API Documentation & Package Cleanup**:
  * Moved internal FFI bindings (`faust_min_bindings_generated.dart`) and internal helper modules into `lib/src/` so `pub.dev` exposes a single clean `faust_min` public library.
  * Added `dartdoc_options.yaml` topic categories (*Core Engine*, *Mixer & FX*, *UML Sequencing*, *Low-Level FFI*), library-level Dartdoc, and full `///` documentation for `UMLRawNote` and FFI opaque types (0 `dart doc` warnings).
  * Updated `README.md` with 60+ instruments overview and live synthesized audio samples link (`https://moonypanda.com/opensource.html#samples`).

## 0.8.0

* **Sequence-Owned PCM Cache, `.trk` Routing & Song Orchestration**:
  * Added sequence-owned stereo PCM pre-render cache (`setPreRenderMode`), `addSequenceToTrack` / `removeSequenceFromTrack`, and pull-driven `MemoryTrack` playback with `SYNC`/`ASYNC` modes and configurable latency profiles.
  * Added multi-block `.usq` song loading (`loadSequence`, `loadSequenceString`, `loadSong`, `unloadSong`, `playSong`, `stopSong`, `setSongLooping`, `pollFinished`) and `.trk` per-track EQ/reverb/echo configuration (`loadTrack`, `loadTrackString`).
* **UML Parser — Polyphonic `_` Stop-All-Voices & Percussion Octave Scaling**:
  * Standalone `_` rest-stop tokens (`_`, `_.`, `_..`) and attached `_` note suffixes now emit full all-voice `NoteOff` (`frequency = -1.0`) for polyphonic chords/instruments as well as monophonic instruments.
  * Added universal `*N` / `/N` octave scaling for percussion tokens and automatic percussion pitch rescaling on `setBaseFrequency`.
* **Physical Model Fixes & Gain LUT Calibrations**:
  * **Electric Guitar (ID 22)**: Replaced fixed-loss `pm.elecGuitar` model with a constant-`T60` steel-string waveguide (`82–1047 Hz`), counter-based pick excitation, `gate`-linked `35 ms` finger damping on `noteOff`, magnetic pickup spatial comb filter (`pluckPosition = 0.78`), warm asymmetric tube stage + `12"` cabinet, and 72-point gain LUT.
  * **Conga (ID 26)**: Expanded Tumba–Quinto fundamental range (`80–300 Hz`), dynamic membrane lowpass, `ma.tanh` output limiter, and 48-point gain LUT.
  * **Kick (ID 15) & Cowbell (ID 19)**: Placed `ma.tanh` soft-clipping at the final output stage (`P < 1.0`), expanded kick range (`40–130 Hz`), and calibrated 42-point kick gain LUT.
  * **Ensemble Calibrations**: Added/updated gain LUTs and output headroom for `mridangam`, `sax`, `trumpet`, `sarod`, `sitar`, `violin`, and `dizi`.
* **Mobile & Real-Time Audio Engine**:
  * Added Android ADPF (`APerformanceHintManager`) real-time thread hints, silent-voice/FX/reverb gating, 40 ms Android AAudio period stability fix, duplicate `mMasterGain` removal, and iOS `faust_min_get_device_sample_rate()` native query.

## 0.7.2

* **Chinese Ensemble Physical Models & Calibrations**:
  * **Guzheng (ID 39)**: Tuned 4-strike plucked articulation engine with quadratic touch response, nonlinear tanh soft-saturation to eliminate square-wave clipping, and pitch stability.
  * **Erhu (ID 40)**: Tuned bowed physical string model with python-skin membrane resonances (950 Hz, 1550 Hz, 2800 Hz) and body acoustics with robust fundamental projection across D4-D6.
  * **Dizi (ID 53)**: Re-architected transverse bamboo flute waveguide onto the calibrated `fm.lib` core for exact acoustic period tracking, preserving the authentic Dimo reed tissue membrane buzzing model and resonator.
  * **Chou Gong (ID 35) & Dagu (ID 43)**: Integrated traditional pitch-glide Chinese opera gong and grand ceremonial drum.
  * **Sequence Orchestrator & Multi-Style Validation**: Added Traditional Chinese Ensemble (*High Mountain & Flowing Water* / 高山流水) preset test suite (Selection 14 in `test_sequence`).

## 0.7.1

* **Flute low-register crack fixed (3rd-mode lock eliminated)**: The flute's two-tap waveguide with a cubic saturator had loop gain > 1 on the 3rd bore mode, so notes in the low register latched onto it instead of the fundamental (2.4-2.9x pitch jumps with a weak 3rd harmonic - the audible "crack"). The shared `fm.lib` model was reworked: single feedback tap, bounded `ma.tanh` valve, a `mode_cutoff` lowpass that tracks the *calibrated* frequency so mode selectivity is frequency-invariant, and a softer `jet_k` valve knee. Verified across 147 notes at 5-cent spacing from 147-220 Hz: **0 mode locks**.
* **Bansuri deduplicated onto the shared model**: `bansuri.dsp` no longer carries its own copy of the waveguide; it imports `fm.lib` and calls the same `fluteModel`, retaining its own embouchure split, turbulence injector, external air path, and wall-loss character. The fix therefore applies to both wooden flute instruments, and sitar/sarod/tanpura still compile against the same library.
* **Full-range pitch calibration re-solved**: The `calibration` parameter is now a genuine pitch trim solved by closed-loop measurement against the real engine (secant + bounded scan + densification to 25-cent spacing). Flute: 181 rows, 177 within 25 cents. Bansuri: 133 rows, **all 133 within 25 cents**. The `cal -> pitch` slope is ~1.0 at low frequency and 1.4-2.0 near 1.4 kHz, so a fixed-point solver oscillates - that is why the values were measured, not derived.
* **Flute & bansuri gain re-calibrated**: The new waveguide is 6-17x quieter than the model the previous gains were solved against, so all gain values and both DSP multipliers were stale. Re-ran the `fixgain.md` procedure at target 0.5. Flute energy spread across the range tightened from 2.9x to **1.18x**, bansuri to **1.22x**; no clipping (max peak 0.57/0.71). Pitch calibration re-verified afterwards and is unaffected, as `calibration` is gain-independent.
* **Flute low-range coverage extended to 146.83 Hz**: The LUT and calibration grid now reach a full octave below the previous 164.81 Hz floor.
* **Velocity response linearised**: `sqrt(E)/v` is now constant (0.66-0.76) across the full velocity range for the flute, instead of a 24x level cliff between v=0.8 and v=1.0.
* **Flute triggers are now deterministic**: the flute (instrument ID 10) always re-articulates the gate, even when played legato. Previously, leftover bore state made identical repeated triggers randomly either lock the fundamental or burst into overtones. Note this means the flute no longer produces a true legato (seamless) repeat - each note gets a fresh attack, which is also how a real flute behaves.
* **Known limitation**: flute 1458.8 Hz and 1480.0 Hz have no calibration value that brings them in tune (best ~+29 cents). At ~1.45 kHz the bore delay is only ~14 samples, so the loop's mode structure is compressed there. Everything below ~1400 Hz is unaffected.

## 0.7.0

* **Mixer weight mode API**: New `setWeightMode()` exposes the mixer's dual-mode weight system. Start in STATIC mode to set initial track weights at registration time, then switch to DYNAMIC mode for real-time weight updates (e.g., live mixing, automation). DYNAMIC mode auto-normalises track weights so their sum stays at 1.0, preventing clipping when tracks are added or removed on the fly.
* **Mixer FaustMixer API docs overhaul**: Complete rewrite of all `FaustMixer` Dart-side documentation — class-level overview, per-method descriptions with parameter ranges, return values, and cross-references to related APIs. Fixed copy-paste error on `getTrackMute` (was documented as mute, not query). Also documented `InstrumentMapper`, `FaustInstrument`, `FaustEngine`, and `SequenceOrchestrator`.
* **Level-monitoring callback**: New ergonomic `FaustMixer.onWaveform` setter receives per-block RMS/peak of the final mix (auto-manages the native callable). The low-level `registerWaveformCallback` is deprecated.
* **FaustMixer weight mode C++ fix**: `setWeightMode()` now properly guards against race conditions with a mutex lock, and `setTrackWeight()` applies the correct per-track weight when DYNAMIC mode is active.
* **normalise_gains.py refactor**: Generalised from single-file Bansuri script to a reusable function that accepts any CSV path.

## 0.6.0

* **FaustMixer track controls**: The mixer core was rebuilt around a data-oriented `MixerTrack` class, exposing full per-track control from Dart — `muteTrack()` / `unmuteTrack()` / batch `unmuteTracks(List<int>)` (atomic, sub-millisecond multi-track sync) and `getTrackMute()` state query. Muted tracks skip DSP rendering entirely (0% CPU while silenced).
* **Per-track FX**: Each mixer track carries its own Faust FX chain — reverb sends (`setTrackReverbSend`), echo (`setTrackEcho`), and 3-band EQ (`setTrackEQ` / `setTrackMid`) with per-effect bypass switches (`setTrackBypassEQ`, `setTrackBypassEcho`). Tracks created before `init()` get their FX armed automatically on start.
* **Per-track envelopes & AGC**: Time-stamped envelope automation (`setTrackEnvelope`) with linear, exponential, and S-curve interpolation, plus automatic gain control (AGC) per track for consistent levels.
* **New track types**: `InstrumentTrack` (Faust DSP instruments via the worker pool), `FileTrack` (WAV streaming through a lock-free SPSC ring buffer), and `MemoryTrack` (zero-I/O in-memory PCM playback).
* **Thread-safety hardening**: Mixer registry switched to a recursive mutex so control calls can safely nest from callbacks.
* **API ergonomics**: `FaustInstrument.create()` sample-rate argument is now optional (defaults to the mixer's sample rate).

## 0.5.7

* **Bass gain recalibrated to 0.3**: Re-ran fix_instrument_gain.py with --target 0.3 (drone/comping level instead of melody 0.5). Max gain 0.52 folded into DSP. Verified: 82Hz=0.329, 196Hz=0.298, 392Hz=0.329.

## 0.5.6

* **Debug-log spam fix**: `DEBUG_INSTRUMENT` is no longer compiled in by CMake — it's now a `#define` in `FaustInstrument.cpp` (default 0). The per-note `[LUT]`/`[NOTEON]` printf spam (100k+ lines per song) is gone from all release builds. Also fixed the corresponding pre-release check in `publish.md`.
* **Snare pitch + gain calibration**: Removed the stale `freq_nudge` (±15% detune) from `snare_calibration.csv` — the snare's shell tone is a pure `os.osc`, so it needed no pitch correction. The nudge was also shifting LUT gain lookups off the CSV grid, which made `f=100` impossible to calibrate. Snare gain re-calibrated to the 0.5 target with `max_gain` folded into the DSP.
* **Bass / Cowbell gain calibration**: Completed steps 5–7 of the gain-fix procedure (normalize CSV, fold `max_gain` into DSP, revert slider to 0–1). Bass calibrated to 0.5, cowbell to 0.3.

## 0.5.5

* **Song-switch crash fix (Android/iOS)**: Sequences now use `std::shared_ptr` lifetime shared between Dart and the audio thread, with an FFI-side `UMLSequence*` registry holding the Dart-owned reference. Switching songs no longer `delete`s a sequence while the audio thread is still rendering it (no more `pthread_mutex_lock: abort` / destroyed-mutex crashes).
* **Singleton orchestrator API**: `FaustEngine.getOrchestrator()` and `FaustEngine.getMixer()` now expose the sequence orchestrator / mixer as true singletons.
* **Deprecated legacy endpoints**: `SequenceOrchestrator()` constructor and `dispose()`, and native `orchestrator_create`/`orchestrator_destroy`, are deprecated (still functional) — will be removed in a future build. Prefer `FaustEngine.getOrchestrator()` / `orchestrator_get_instance()` and `clearSequences()`.
* **New native APIs**: `orchestrator_get_instance()`, `orchestrator_clear_sequence()`, `orchestrator_clear_sequences()`.
* **Memory leak fix**: `loadSong()` no longer leaks the sequence allocation.

## 0.5.4

* **UML parser regex crash fix**: The tokenizer regex used `\~`, `\_`, `\>` escapes that LLVM libc++ (`std::regex`) rejects — this crashed **any** UML sequence parse (song load, inline `addSequence`, etc.) on Android and iOS. Escapes removed; parsing behavior unchanged.

## 0.5.3

* **FaustEngine.init() Skip-Logic**: Now skips re-extracting DSP assets when the target file's size and mtime already match the bundled source asset (byte-identical fallback), making init near-instant on repeat launches.
* **Init in Examples & Tests**: `FaustEngine.init()` added to example apps and Flutter tests, and documented in READMEs.
* **Native Track Muting**: `muteTrack`/`unmuteTrack`/`isTrackMuted` mixer APIs.
* **ChurchBell Fix**: Reduced hum subharmonic gain (modeGains(0) 1.0→0.4) so the prime/fundamental dominates pitch; fixed header capitalization so the generated DSP is `FaustChurchbellDSP.hpp` (case-sensitive iOS build).

## 0.5.2

* **Frequency Calibration for All Instruments**: Per-instrument pitch calibration tables (bansuri, sitar, sarod, tanpura) with cents-model correction and `pitchcorrect.py` automation for pitch drift.
* **Volume Calibration for All Instruments**: Gain calibration to target levels across instruments, including bansuri gain calibration to 0.5 target and piano/sitar DSP gain tuning.
* **Instrument Fixes**: Fixed pitch drift (violin, flute), improved bansuri breath attack, tanpura DSP updates, snare hiss parameter, and general DSP physical-model refinements across all instruments.

## 0.5.1

* **Packaging fix**: Include vendored `deps/oboe` in published package for Android builds.

## 0.5.0

*   **50+ Calibrated Instruments**: All instruments tuned and calibrated across multiple frequencies with measured energy (RMS, peak, Goertzel) per-instrument measurement windows.
*   **Kick Drum Gain Recalibrated**: 37.5→15 multiplier, E=0.32 P=0.84 target.
*   **Tibetan Percussion Balance**: Chougong, LagNga, Ngachen gain tuning for balanced energy levels.
*   **InstrumentMapper Measurement Tables**: Per-instrument `getMeasureStart()`/`getMeasureDuration()` for accurate energy measurement windows.
*   **Goertzel Energy in test_instruments**: `--render` mode now reports Goertzel energy at fundamental frequency.
*   **UML Sequencer & Mixer Updates**: Envelope support for track volume control.
*   **cmake OBJECT_DEPENDS Fix**: `FaustInstrument.cpp` depends on all generated hpp headers for correct rebuild propagation.
*   **computeRMS Stereo Fix**: Corrected stereo energy division (numFrames*2).

## 0.4.0

*   **Ghatam Instrument** (ID 50): Clay pot percussion with rich midrange resonance.
*   **Mridangam Instrument** (ID 49): South Indian double-headed drum physical model.
*   **Dayan DSP Redesign**: Dual-bank composite membrane model — Syahi (perfect harmonic 1×–5×) + Maidan (Bessel inharmonic 1.000, 1.593, 2.135, 2.295, 2.653), with per-stroke mix ratios.
*   **Violin Physical Model**: Safety clamps removed for clean gate-off, gain multiplier 1.1, strike=2 bowVelocity 0.15 for ≥392 Hz.
*   **FAUST_DISABLE_INTERPRETER**: New build macro; iOS (only) cannot use interpreter mode. Android guarded similarly. All other platforms support both StaticCompiled and InterpretedByte.
*   **Vendored FAUST Headers**: Architecture headers copied to `src/faust_arch/` for portable builds without FAUST SDK.
*   **iOS/macOS Forwarders**: Renamed from `.c` to `.mm` for Objective-C++ compilation; includes path fixed.
*   **CMake Portability**: `libfaust` linked via `find_library` instead of hardcoded path; system libfaust found automatically; test binaries use vendored headers.
*   **Podspec Metadata**: Proper homepage, author, description; iOS definines `FAUST_DISABLE_INTERPRETER`.
*   **Case-Sensitive HPP Fix**: Removed duplicate `FaustChurchbellDSP.hpp` / `FaustMaster_reverbDSP.hpp` conflicting with `FaustChurchBellDSP.hpp` / `FaustMasterReverbDSP.hpp`.
*   **analysis_options.yaml**: Added to root for pub.dev compliance.

## 0.3.1

*   **Tibetan Bowl Instrument**: Added `tibetanbowl` physical model (ID 47), assigned to idiophone → melody track.
*   **Dual LagNga Rhythm**: Interleaved 111 Hz and 222 Hz LagNga oscillators at BPM=60 for ~1 hit/second.
*   **UML Cell Count Fix**: Standalone `~`/`^` operators now create ContinuityDot tokens at current gridIndex, fixing inter-instrument desync.
*   **Instrument Classification**: Added `isMembraneophone()` / `isIdiophone()` for track routing instead of flat percussion flag.
*   **Mixer Weight Fix**: `setInstrumentWeight()` now properly updates `TrackInstrument::instrumentWeight` in mixer track registry.
*   **Amplitude Glide Rename**: `velocityGlide` → `amplitudeGlide` (correct naming for amplitude parameter).
*   **Base Frequency API**: Exposed `sequence_get_basefreq` / `sequence_set_basefreq` in Dart FFI.
*   **Dead Code Removal**: Removed unused `mAssignedWeight` from FaustInstrument.
*   **Dartdoc Coverage**: Added documentation comments to all public constructors, methods, and getters.

## 0.3.0

*   **Bansuri Breath Attack**: Added post-waveguide pink noise burst with rising-edge detection and 80ms decaying envelope for realistic breath attacks at note start.
*   **Bansuri Glide Fix**: Resolved pitch glitches during meend transitions using K=3 Inverse Distance Weighting (IDW) LUT blending and DSP `glide` parameter synchronization.
*   **Chak Click Fix**: Implemented early noteOff (30ms lookahead) in UMLParser to prevent residual waveguide energy from causing pop artifacts on fast note transitions.
*   **Memory Leak Fixes**: All test files now properly deallocate heap-allocated `UMLSequence` and `FaustInstrument` objects. Verified clean across all test suites with ASan.
*   **DSP Stability**: Added `si.smoo` smoothing to bansuri gain parameter to prevent zipper noise during parameter updates.
*   **Native Sequencer**: Sample-accurate native C++ engine for layered audio patterns — refined timing and reduced drift.
*   **Improved Strike Realism**: Enhanced noise-burst contact simulation for percussive instruments (Bell, Bowl, Dayan, Bayan).

## 0.2.0

*   Added **FaustBell**: High-fidelity physical modeling synthesis of a tuned meditative bell.
*   Added **FaustBowl**: High-fidelity Tibetan Singing Bowl with strike and sustain (rubbing) physics.
*   Added **Native Audio Sequencer**: Sample-accurate native C++ engine for layered audio patterns.
*   Implemented **Duration-based decay**: Precisely control ring length in seconds for Bell and Bowl.
*   Improved **Strike Realism**: Added noise-burst contact simulation for percussive instruments.
*   Expanded native bindings to include all percussion and melodic instruments (Dayan, Bayan, Kick, Snare, HiHat, Tom, Ride, Sitar).

## 0.1.0

* Initial release.
* High-fidelity Faust Flute physical model.
* Raw PCM data rendering interface via FFI.
* Support for Android, iOS, Linux, MacOS, and Windows.
* MIT License.
