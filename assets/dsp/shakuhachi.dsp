declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN ===
// Description: Traditional Japanese bamboo flute (Shakuhachi) using the
// calibrated precision flute waveguide (fm.lib) for accurate pitch tracking,
// coupled with airy breath turbulence and warm bamboo tone shaping.
//
// Parameters (Controls):
//   - freq
//   - velocity
//   - gate
//   - gain
//   - calibration
//   - pressure
//   - mouthPosition
//   - loss
//   - breath_noise
// =============================================================================
import("stdfaust.lib");
import("fm.lib");

// Frequency & pitch calibration (cents)
f = hslider("freq", 440, 140, 2000, 0.1) : si.smooth(0.995);
cal = hslider("calibration", 0.0, -1200.0, 1200.0, 0.01);

// Performance controls
t = button("gate");
velocity = hslider("velocity", 0.8, 0.0, 1.0, 0.01);
gain = hslider("gain", 0.5, 0, 1, 0.01) : si.smooth(0.03);

// Physical parameters (mapped via shakuhachi.csv)
pressure = hslider("pressure", 0.75, 0.0, 1.5, 0.001) : si.smoo;
mouthPosition = hslider("mouthPosition", 0.18, 0.01, 1.0, 0.001) : si.smoo;
loss = hslider("loss", 0.025, 0.0, 1.0, 0.001) : si.smoo;
breathNoiseTarget = hslider("breath_noise", 0.14, 0.0, 1.0, 0.001) : si.smoo;

// Shakuhachi breath envelope (smooth onset, gentle release)
attackTime = 0.06;
rawEnv = en.asr(attackTime, 1.0, 0.06, t);
breathEnv = rawEnv : si.smooth(0.995);
releaseEnv = rawEnv : si.smooth(0.995);

// Signature shakuhachi airy breath chiff
breathAir = no.pink_noise
            : fi.highpass(2, 350.0)
            : fi.lowpass(2, 2800.0)
            : *(breathNoiseTarget * 0.25 * breathEnv);

// Calibrated waveguide core (fm.lib) + subtle warm bamboo rolloff
fluteCore = fluteModel(f, pressure, breathEnv, mouthPosition, loss, cal, 0.0, 0.45)
            : fi.lowpass(1, 3200.0);

process = (fluteCore + breathAir) * releaseEnv * gain * 0.2715782 : max(-1.0) : min(1.0);
