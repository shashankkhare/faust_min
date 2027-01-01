declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: SHEHNAI (QUADRUPLE-REED CONICAL OBOE) ===
// Distinct quadruple-reed (peegee) blown-valve model (NOT bowed-string):
//   - Hard-beating asymmetric reed closure (4 reed blades slam shut for ~40%
//     of each cycle -> piercing, woody, celebratory buzz)
//   - Crisp 12 ms tongued reed-chiff attack with brief pressure overshoot
//   - Automatic overblowing (Taar Saptak): above ~650 Hz, higher reed drive,
//     brighter 3.4 kHz brass bell, and slightly more air turbulence
//   - Automatic diaphragmatic gamak: gentle amplitude + reed-pressure swell
//     coupled directly to vibrato (vibLFO)
//   - True double/quadruple-reed nasal formant + anti-formant contour:
//       HP @ 420 Hz, hollow anti-resonance dip @ 850 Hz (-6.5 dB),
//       intense nasal reed formant @ 1850 Hz (+12 dB), brass bell @ 3400 Hz
//
// Parameters:
//   - freq          (240-1400 Hz, default 440 Hz)
//   - strike        (0=normal/legato, 1=tongued khatka accent, 2=overblown piercing, 3=soft/sur-shehnai drone)
//   - gain          (0-1, default 0.8)
//   - velocity      (0-1, default 1.0)
//   - gate          (button)
//   - vibrato_rate  (2-9 Hz, default 5.4 Hz)
//   - vibrato_depth (0-0.05, default 0.0)
//   - breath        (0-1, default 0.25)
// =============================================================================
import("stdfaust.lib");

freq         = hslider("freq",          440.0, 240,  1400, 0.1);
strike       = hslider("strike [style:knob]", 0, 0, 3, 1);
gain         = hslider("gain",          0.8,   0,    1,    0.01);
velocity     = hslider("velocity",      1.0,   0,    1,    0.01);
gate         = button("gate");
vibratoRate  = hslider("vibrato_rate",  5.4,   2.0,  9.0,  0.1);
vibratoDepth = hslider("vibrato_depth", 0.0,   0.0,  0.05, 0.001);
breathAmt    = hslider("breath",        0.25,  0.0,  1.0,  0.01);

trig       = gate : ba.impulsify;
velSmoo    = velocity : si.smoo;
gainSmoo   = gain : si.smoo;

isTongued  = (strike == 1);
isOverblow = (strike == 2);
isSoft     = (strike == 3);

// Playing-technique envelope & reed-chiff overshoot
atkTime    = select2(isTongued, select2(isSoft, 0.012, 0.038), 0.004);
chiffAmt   = select2(isTongued, select2(isSoft, 0.35, 0.05), 0.85);
chiffEnv   = en.ar(0.002, 0.022, trig);
ampEnv     = (en.asr(atkTime, 1.0, 0.08, gate) : si.smooth(0.990)) * velSmoo;
vibEnv     = en.asr(0.07, 1.0, 0.09, gate) : si.smooth(0.995);
vibOsc     = os.osc(max(0.1, vibratoRate));
vibLFO     = vibOsc * vibratoDepth * vibEnv;
// Diaphragmatic gamak: breath-pressure & amplitude swell synced with vibrato
gamakSwell = 1.0 + vibOsc * min(0.22, vibratoDepth * 10.0) * vibEnv;
wander     = no.noise : si.smooth(ba.tau2pole(0.08)) : *(0.004);

// Pitch-accurate frequency tracking (clean fast Drut taans + subtle 22ms reed bloom)
scoopEnv   = en.ar(0.002, 0.022, trig) : si.smooth(0.992);
scoopAmt   = select2(isTongued, 0.008, 0.002); // Subtle ~14 cents bloom, dead-on pitch
smoothFreq = freq : si.smooth(0.992);
f0         = max(120.0, smoothFreq * (1.0 - scoopAmt * scoopEnv) * (1.0 + vibLFO + wander));

// Overblowing is controlled cleanly by strike == 2 (so strike 0 vs 2 has clear contrast)
overblow   = select2(isOverblow, 0.0, 1.0);

// 1. Hard-Beating Quadruple-Reed Valve Excitation
//    Overblowing (strike == 2) narrows the reed pulse (0.20 -> 0.09) and drives
//    the reed much harder into asymmetric clipping -> rich piercing upper harmonics
softDrive  = select2(isSoft, 1.0, 0.65);
duty       = select2(isOverblow, 0.20, 0.09);
pressure   = (1.0 + chiffAmt * chiffEnv + 1.10 * overblow) * (0.75 + 0.45 * velSmoo) * softDrive * gamakSwell;
breathJet  = no.noise : fi.bandpass(2, 1800.0, 6800.0) * (0.18 + chiffAmt * chiffEnv + 0.35 * overblow) * breathAmt;
reedPhase  = os.sawtooth(f0) * select2(isOverblow, 0.55, 0.35) + os.pulsetrain(f0, duty) * select2(isOverblow, 0.45, 0.65);
reedValve  = max(-0.28, reedPhase * pressure + 0.15) : ma.tanh;

// 2. Fixed Shehnai Formant Bank (measured acoustic envelope: 1.0-2.5 kHz nasal
//    core + 1.5-4.0 kHz flared brass bell projection; breathJet post-formant)
hpFreq      = select2(isOverblow, 280.0, 520.0);
lpFreq      = select2(isOverblow, select2(isSoft, 3100.0, 2200.0), 8500.0);
shehnaiBody = (reedValve
            : fi.highpass(2, hpFreq)
            : fi.peak_eq(-5.0, 820.0,  340.0)                        // Subtle hollow anti-resonance
            : fi.peak_eq(9.5,  1650.0, 520.0)                        // Core nasal double-reed formant (1-2.5 kHz)
            : fi.peak_eq(select2(isOverblow, 1.5, 10.5), 3200.0, 1300.0) // Brass bell (mellow at 0, blazing at 2)
            : fi.lowpass(2, lpFreq))
            + breathJet * 0.55;

process = (shehnaiBody * ampEnv * gamakSwell * 1.27) * gainSmoo : min(0.95) : max(-0.95);
