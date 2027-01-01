declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: DHOLAK BAYAN (DAGGA) ===
// Description: Left bass head of the traditional Indian Dholak.
// Inner masala (tar/clay/sand) lowers the fundamental (~80-120 Hz) and damps
// harsh upper harmonics, producing a warm, round booming bass with a smooth
// 3-semitone palm-heel meend on open strokes (strike=0: Ge) and a dry muted
// palm slap on closed strokes (strike=1: Ka), coupled to a wooden barrel cavity.
//
// Parameters:
//   - freq           (50-200 Hz, default 100 Hz)
//   - gain           (0-1, default 0.8)
//   - velocity       (0-1, default 1.0)
//   - gate           (button)
//   - strike         (0=Ge/Open with meend, 1=Ka/Closed muted)
//   - meend_inc_freq (semitones to bend up on open Ge, default 3.0)
//   - decay_scale    (0.1-4.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq           = hslider("freq",           100.0, 50,  200,  0.1);
gain           = hslider("gain",           0.8,   0,   1,    0.01);
velocity       = hslider("velocity",       1.0,   0,   1,    0.01);
gate           = button("gate");
strike         = hslider("strike",         0,     0,   4,    1);
meend_inc_freq = hslider("meend_inc_freq", 5.5,   0.0, 12.0, 0.01);
decayScale     = hslider("decay_scale",    1.0,   0.1, 4.0,  0.05);

resonator(f, t60, g, x) = x * 0.002 : + ~ (routing) : *(g)
with {
    T60 = max(0.001, t60);
    r = pow(0.001, 1.0 / (T60 * ma.SR));
    omega = 2.0 * ma.PI * min(f, ma.SR * 0.45) / ma.SR;
    b1 = 2.0 * r * cos(omega);
    b2 = r * r;
    routing(fb) = b1 * fb - b2 * fb';
};

trig = gate : ba.impulsify;
int_strike = int(strike + 0.5);
is_closed = (int_strike == 1) | (int_strike == 2) | (int_strike == 4);
is_open   = 1 - is_closed;

bayanDecay = decayScale * ba.if(is_closed, 0.16, 1.0);

// Smooth, expressive palm-heel meend on open strokes
meend_env = en.ar(0.075, 0.35, trig * is_open);
meend_mult = 1.0 + (pow(2.0, meend_inc_freq / 12.0) - 1.0) * meend_env * (0.5 + 0.5 * velocity);
f0 = freq * meend_mult;

// Soft 4ms palm thump on open Ge (full bass energy, zero noise clap);
// crisp muted palm tap on closed Ka.
palm_pulse = en.ar(0.001, ba.if(is_closed, 0.002, 0.004), trig) * velocity;
palm_imp   = palm_pulse * 0.25 : fi.lowpass(1, ba.if(is_closed, 900.0, 260.0));
slap_env   = en.ar(0.0004, 0.006, trig * is_closed);
palm_slap  = no.noise * slap_env * velocity * 0.08 : fi.bandpass(2, 500.0, 1800.0);
exc = palm_imp + palm_slap;

// Masala-damped circular membrane modes (deep, warm, booming fundamental)
m1 = resonator(f0 * 1.00, 0.70 * bayanDecay, 1.00, exc);
m2 = resonator(f0 * 1.59, 0.30 * bayanDecay, 0.32, exc);
m3 = resonator(f0 * 2.14, 0.12 * bayanDecay, 0.12, exc);
// Hollow wooden barrel air-cavity resonance
barrel = resonator(185.0, 0.10, 0.18, exc * 0.30);

body = m1 + m2 + m3 + barrel;
process = (body * 1.2 : ma.tanh : fi.highpass(2, 35.0) : fi.lowpass(2, 850.0)) * (gain * 1.575)
        : min(0.95) : max(-0.95);
