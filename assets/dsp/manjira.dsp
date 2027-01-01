declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: MANJIRA (INDIAN BRONZE HAND CYMBALS) ===
// Based on circular-shell bell-metal idiophone modal acoustics:
//   - 8 inharmonic Bessel shell modes (2.2-12 kHz) with paired-disc micro-beating
//   - Crisp rim-to-rim metallic collision transient
//   - Open (strike == 0: long singing ~1.4s bell-metal shimmer) vs
//     Closed/Choked (strike > 0: tight damped ~0.08s chick)
//
// Parameters:
//   - freq        (1200-3600 Hz, default 2200 Hz — primary cup mode)
//   - strike      (0 = open ring, 1/2 = closed/damped chick)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
//   - decay_scale (0.2-3.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq       = hslider("freq",        2200.0, 1200, 3600, 1.0);
strike     = hslider("strike",      0.0,    0,    3,    1.0);
gain       = hslider("gain",        0.8,    0,    1,    0.01);
velocity   = hslider("velocity",    1.0,    0,    1,    0.01);
gate       = button("gate");
decayScale = hslider("decay_scale", 1.0,    0.2,  3.0,  0.05);

trig     = gate : ba.impulsify;
isClosed = (strike >= 0.5);

// 1. Crisp rim-to-rim metallic impact impulse
impEnv = en.ar(0.00008, 0.0018, trig);
exc    = (trig * 0.65 + no.noise * impEnv * 0.75) * velocity : fi.highpass(2, 1200.0);

// 2. Modal shell resonator helper (t60 shrinks sharply on closed/choked stroke)
dScale = select2(isClosed, decayScale, decayScale * 0.065);
f0     = max(1000.0, min(3800.0, freq));

cymbalMode(ratio, t60Base, amp) = exc : pm.modeFilter(fMode, t60, amp)
with {
    fMode = min(ma.SR * 0.44, f0 * ratio);
    t60   = max(0.025, t60Base * dScale);
};

// 8 inharmonic bell-metal cup modes + slight paired-cymbal beating on primaries
m1  = cymbalMode(1.000, 1.45, 0.90) + cymbalMode(1.004, 1.35, 0.75);
m2  = cymbalMode(1.593, 1.15, 0.70) + cymbalMode(1.601, 1.05, 0.55);
m3  = cymbalMode(2.136, 0.88, 0.60);
m4  = cymbalMode(2.653, 0.68, 0.50);
m5  = cymbalMode(3.156, 0.50, 0.42);
m6  = cymbalMode(3.891, 0.36, 0.34);
m7  = cymbalMode(4.521, 0.25, 0.26);
m8  = cymbalMode(5.412, 0.16, 0.18);

// Subtle non-linear metallic shimmer wash on hard strikes
shimmer = (m1 + m2 + m3 + m4 + m5 + m6 + m7 + m8) : fi.highpass(2, 1400.0);

process = (shimmer * 0.22) * gain : min(0.95) : max(-0.95);
