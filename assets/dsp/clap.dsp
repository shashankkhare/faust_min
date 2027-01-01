declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: HAND CLAP WITH ECHO (PELTOLA 2007 + REPP 1987) ===
// Exact implementation of:
//   - Peltola et al. (2007), "Synthesis of Hand Clapping Sounds" (IEEE TASLP):
//       Single short exponentially decaying noise pulse exciting a 2-pole
//       digital palm-cavity resonator:
//       y(n) = A*x(n) + 2*R*cos(theta)*y(n-1) - R^2*y(n-2)
//       with R = exp(-pi * B / SR), theta = 2*pi*f0 / SR
//   - Repp (1987), "The sound of two hands clapping" (JASA) A1/P1 palm-to-palm:
//       Flat broadband impact noise + prominent <1 kHz cavity peak +
//       characteristic spectral notch around 2.5 kHz
//   - Clean uncolored hall/courtyard echo (feedback delay + 5.2 kHz air LP)
//
// Parameters:
//   - freq          (450-1600 Hz, default 780 Hz — cupped-palm cavity f0)
//   - gain          (0-1, default 0.8)
//   - velocity      (0-1, default 1.0)
//   - gate          (button)
//   - echo_time     (0.05-0.80 s, default 0.28 s)
//   - echo_feedback (0.0-0.85, default 0.36)
//   - echo_mix      (0.0-1.0, default 0.35)
// =============================================================================
import("stdfaust.lib");

freq         = hslider("freq",          780.0,  450,  1600, 1.0);
gain         = hslider("gain",          0.8,    0,    1,    0.01);
velocity     = hslider("velocity",      1.0,    0,    1,    0.01);
gate         = button("gate");
echoTime     = hslider("echo_time",     0.22,   0.05, 0.80, 0.01);
echoFeedback = hslider("echo_feedback", 0.22,   0.0,  0.85, 0.01);
echoMix      = hslider("echo_mix",      0.22,   0.0,  1.0,  0.01);

trig = gate : ba.impulsify;

// 1. Single short exponentially decaying noise excitation (Peltola 2007)
excEnv = en.ar(0.0001, 0.0095, trig) * velocity;
exc    = no.noise * excEnv;

// 2. Peltola 2-pole palm-cavity resonator:
//    Lower freq (cupped hands) -> narrower bandwidth B (higher R)
//    Higher freq (flatter hands) -> wider bandwidth B (lower R)
f0    = max(450.0, min(1600.0, freq));
B     = 190.0 + (f0 - 450.0) * 0.28;
R     = exp((-1.0 * ma.PI) * B / ma.SR);
theta = 2.0 * ma.PI * f0 / ma.SR;
A     = (1.0 - R) * sqrt(max(1e-6, 1.0 - 2.0 * R * cos(2.0 * theta) + R * R));

cavityRes = exc : fi.tf2(A, 0.0, 0.0, -2.0 * R * cos(theta), R * R);

// 3. Repp (1987) A1/P1 palm-to-palm spectral profile:
//    Broadband flesh-impact noise + <1 kHz cavity resonance + 2.5 kHz spectral notch
flatImpact = exc : fi.highpass(1, 400.0) : fi.lowpass(1, 5500.0);
dryClap    = (cavityRes * 0.95 + flatImpact * 0.18)
           : fi.peak_eq(-8.0, 2500.0, 900.0)
           : fi.highpass(1, 180.0);

// 4. Clean courtyard/hall echo (warm air absorption @ 5.2 kHz)
delaySamples = max(1.0, min(40000.0, echoTime * ma.SR));
echoLoop     = (+ : de.fdelay(48000, delaySamples)) ~ (fi.lowpass(1, 5200.0) : *(echoFeedback));
wetEcho      = dryClap : echoLoop;

clapOut = dryClap + wetEcho * echoMix;

process = (clapOut * 95.0) * gain : min(0.95) : max(-0.95);
