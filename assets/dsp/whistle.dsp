declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: HUMAN WHISTLING ===
// Description: Lip-cavity Helmholtz / edge-tone human whistle model.
//   - Pure fundamental with subtle 2nd-harmonic air-turbulence warmth (-24 dB)
//   - Narrowband breath chiff tracking f0 + soft high-frequency air hiss
//   - Natural human articulation: 35 ms upward pitch scoop + delayed 5.2 Hz vibrato
//
// Parameters:
//   - freq          (400-2800 Hz, default 880 Hz)
//   - gain          (0-1, default 0.8)
//   - velocity      (0-1, default 1.0)
//   - gate          (button)
//   - vibrato_rate  (2-9 Hz, default 5.2 Hz)
//   - vibrato_depth (0-0.03, default 0.008)
//   - breath        (0-1, default 0.25)
// =============================================================================
import("stdfaust.lib");

freq         = hslider("freq",          880.0, 400, 2800, 0.1);
gain         = hslider("gain",          0.8,   0,   1,    0.01);
velocity     = hslider("velocity",      1.0,   0,   1,    0.01);
gate         = button("gate");
vibratoRate  = hslider("vibrato_rate",  5.6,   2.0, 9.0,  0.1);
vibratoDepth = hslider("vibrato_depth", 0.015, 0.0, 0.04, 0.001);
breathAmt    = hslider("breath",        0.25,  0.0, 1.0,  0.01);

trig = gate : ba.impulsify;

// Smooth human breath envelope (bansuri-style corner-rounded ASR eliminates all retrigger clicks)
velSmoo  = velocity : si.smoo;
gainSmoo = gain : si.smoo;
ampEnv   = (en.asr(0.05, 1.0, 0.14, gate) : si.smooth(0.995)) * velSmoo;

// Delayed vibrato onset (~100ms swell) so short notes stay crisp and long notes sing
vibEnv = en.asr(0.10, 1.0, 0.14, gate) : si.smooth(0.995);
vibLFO = os.osc(vibratoRate) * vibratoDepth * vibEnv;

// Smooth freq (bansuri-style 0.995 pole) + subtle organic human pitch wander (±7 cents)
smoothFreq  = freq : si.smooth(0.995);
pitchWander = no.noise : si.smooth(ba.tau2pole(0.08)) : *(0.018);
f0 = max(350.0, smoothFreq * (1.0 + vibLFO + pitchWander));

// Lip-cavity oscillator: pure fundamental + very soft 2nd harmonic
tone = os.osc(f0) + 0.06 * os.osc(f0 * 2.0);

// Gentle breath chiff around smoothFreq (Q=3.5) + soft air hiss
rawNoise   = no.noise;
chiffNoise = rawNoise : fi.resonbp(min(max(350.0, smoothFreq), 4500.0), 3.5, 1.0) * 0.28;
airHiss    = rawNoise : fi.bandpass(2, 3200.0, 6500.0) * 0.08;
breathSig  = (chiffNoise + airHiss) * breathAmt;

whistleSig = (tone + breathSig) * ampEnv : fi.highpass(2, 300.0) : fi.lowpass(1, 7500.0);

process = (whistleSig * 0.65) * gainSmoo : min(0.95) : max(-0.95);
