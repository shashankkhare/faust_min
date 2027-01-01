declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: KARTAL / KHARTAL (WOOD CLAPPER + BRASS JINGLES) ===
// Based on Rajasthani/bhajan kartal idiophone acoustics:
//   - Dense Sheesham/teak hardwood clapper: crisp Hertzian wood-on-wood impact
//     exciting 4 damped wood-block modes (1.00, 1.87, 2.74, 3.92 * f0)
//   - Open (strike == 0: bouncing wood clack) vs Closed (strike > 0: choked grip)
//   - Loose brass jingle zills (jingle_mix, default 0.35; 0.0 = pure wooden
//     Rajasthani khartal): 4 inharmonic brass discs driven by stochastic rattle
//
// Parameters:
//   - freq        (700-1800 Hz, default 1050 Hz — primary wood block resonance)
//   - strike      (0 = open clack, 1/2 = closed/choked grip)
//   - jingle_mix  (0-1, default 0.35 — brass jingle rattle level)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
// =============================================================================
import("stdfaust.lib");

freq      = hslider("freq",       1050.0, 700, 1800, 1.0);
strike    = hslider("strike",     0.0,    0,   3,    1.0);
jingleMix = hslider("jingle_mix", 0.35,   0.0, 1.0,  0.01);
gain      = hslider("gain",       0.8,    0,   1,    0.01);
velocity  = hslider("velocity",   1.0,    0,   1,    0.01);
gate      = button("gate");

trig     = gate : ba.impulsify;
isClosed = (strike >= 0.5);

// 1. Crisp Hertzian Wood-on-Wood Impact Exciter
woodEnv  = en.ar(0.00012, 0.0022, trig);
woodExc  = (trig * 0.75 + no.noise * woodEnv * 0.85) * velocity : fi.highpass(2, 450.0);

// 2. Dense Sheesham Hardwood Modal Block (4 fast-damping resonant modes)
wScale   = select2(isClosed, 1.0, 0.38);
f0       = max(650.0, min(1900.0, freq));
woodMode(ratio, t60Base, amp) = woodExc : pm.modeFilter(min(ma.SR * 0.44, f0 * ratio), max(0.006, t60Base * wScale), amp);

woodClack = (woodMode(1.00, 0.032, 1.00)
           + woodMode(1.87, 0.022, 0.78)
           + woodMode(2.74, 0.015, 0.55)
           + woodMode(3.92, 0.010, 0.35))
          : fi.highpass(2, 400.0) : fi.lowpass(1, 8500.0);

// 3. Loose Brass Jingle Zills (stochastic multi-hit rattle in 3.8-7.6 kHz)
rattleEnv = en.ar(0.001, select2(isClosed, 0.11, 0.035), trig) * velocity;
zillHit(nIn, fZill, thresh) = hit : pm.modeFilter(fZill, 0.055, 0.55)
with {
    rawHit = (abs(nIn) > thresh) * nIn * rattleEnv;
    hit    = rawHit : fi.highpass(1, 2200.0);
};

nZ = no.multinoise(4);
jingles = (zillHit((nZ : _, !, !, !), 3850.0, 0.90)
         + zillHit((nZ : !, _, !, !), 4920.0, 0.91)
         + zillHit((nZ : !, !, _, !), 6180.0, 0.92)
         + zillHit((nZ : !, !, !, _), 7540.0, 0.92)) * jingleMix * 1.4;

kartalOut = woodClack + jingles;

process = (kartalOut * 0.45) * gain : min(0.95) : max(-0.95);
