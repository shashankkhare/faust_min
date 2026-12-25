declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";
declare options "[nvoices:4]";

// =============================================================================
// === COUPLED PHYSICAL FREE-REED HARMONICA (FLETCHER / MILLOT MODEL) ===
// =============================================================================
// Acoustic System:
//   Mouth Pressure p_m(t) ─► Δp = p_m - p_c
//                         ─► Brass Cantilever Reed ODE (y, v)
//                         ─► Asymmetric Slot Area y_eff(y) = sqrt(y0^2 + (y + y_rest)^2)
//                         ─► Bernoulli Slot Flow U = C_d * y_eff * sgn(Δp) * sqrt(|Δp|)
//                         ─► Airflow-Modulated Turbulence (chiff)
//                         ─► Oral Cavity / Comb Feedback (p_c ─► Δp)
//                         ─► Open / Cupped Vocal-Tract Formants ─► Audio Out
//
// Why this is true physical modelling (zero static oscillators):
//   - Sound emerges from self-excited oscillation of the mass-spring-damper
//     brass reed coupled to Bernoulli slot airflow and oral-cavity pressure.
//   - Attack chiff, pressure-driven harmonic distortion, and blow/draw asymmetry
//     all emerge organically from the nonlinear equations.
//   - Per-note pitch pull from the acoustic coupling is measured and trimmed by
//     the companion `harmonica_calibration.csv` (FaustInstrument::applyCalibration).
//
// Parameters:
//   freq          [100..2200 Hz]  Reed natural tuning frequency.
//   gate          [0|1]           Breath gate (mouth pressure on/off).
//   velocity      [0..1]          Breath pressure / dynamic intensity.
//   gain          [0..1]          Master voice output gain.
//   style         [0..3]          0=Open Folk, 1=Cupped Blues, 2=Tremolo, 3=Tongue-Block.
//   glide         [0..0.1 s]      Minimal anti-click tuning slew (default 0.002s).
//   calibration   [-100..100 ct]  Per-note pitch trim from harmonica_calibration.csv.
//   breath        [0..0.5]        Slot turbulence / chiff coefficient.
//   vibrato_depth [0..0.02]       Subtle pitch vibrato (clamped <= 0.0045).
//   vibrato_rate  [2..9 Hz]       Hand/throat vibrato frequency.
//   cup_tone      [0..1]          0.0 = open bright metal, 1.0 = cupped vocal wah.
// =============================================================================

import("stdfaust.lib");

freq          = hslider("freq", 440.0, 100, 2200, 0.01);
gate          = button("gate");
velocity      = hslider("velocity", 0.75, 0, 1, 0.01) : si.smoo;
gain          = hslider("gain", 1.0, 0, 1, 0.01) : si.smoo;
style         = hslider("style", 0, 0, 3, 1) : int;
glide         = hslider("glide", 0.001, 0.001, 0.10, 0.001);

calibration   = hslider("calibration", 0, -100, 100, 0.01);
target_cfreq  = freq * (2.0 ^ (calibration / 1200.0));
cfreq         = target_cfreq : si.smooth(ba.tau2pole(max(0.001, glide)));

breath        = hslider("breath", 0.22, 0.0, 0.5, 0.01) : si.smoo;
vibrato_depth = hslider("vibrato_depth", 0.0025, 0.0, 0.02, 0.0005) : si.smoo;
vibrato_rate  = hslider("vibrato_rate", 5.2, 2.0, 9.0, 0.1) : si.smoo;
cup_tone      = hslider("cup_tone", 0.35, 0.0, 1.0, 0.01) : si.smoo;

eff_cup = ba.if(style == 1, max(cup_tone, 0.80),
          ba.if(style == 0, min(cup_tone, 0.18), cup_tone));
is_trem = (style == 2);
is_tb   = (style == 3);

// --- 1. Mouth Pressure Envelope (p_m) & Vibrato ---
// Style-specific human breath contours (ADSR instead of flat bellows sustain):
//   0 Open Folk:    gentle singing onset & relaxed hold
//   1 Cupped Blues: punchy push settling into a gritty draw hold
//   2 Tremolo:      soft breathing swell for waltz/folk shimmer
//   3 Tongue-Block: crisp percussive pop/chug tapering quickly
att_s   = ba.if(style == 3, 0.006, ba.if(style == 1, 0.012, ba.if(style == 2, 0.032, 0.024)));
dec_s   = ba.if(style == 3, 0.090, ba.if(style == 1, 0.120, ba.if(style == 2, 0.220, 0.160)));
sus_lvl = ba.if(style == 3, 0.72,  ba.if(style == 1, 0.80,  ba.if(style == 2, 0.88,  0.90)));
rel_s   = ba.if(style == 3, 0.050, ba.if(style == 1, 0.070, ba.if(style == 2, 0.095, 0.080)));
p_env   = en.adsr(att_s, dec_s, sus_lvl, rel_s, gate);
p_mouth = p_env * (0.12 + 0.88 * velocity); // Dynamic lung-driven pressure range

// Organic breath micro-turbulence (triggers & gives authentic reedy grit)
p_turb  = no.noise : fi.bandpass(1, 250.0, 2800.0) * 0.075 * p_env;

// Subtle onset breath impulse to help the reed lock smoothly without clicking
kick_ev = en.ar(0.002, 0.012, gate) * (0.35 + 0.65 * velocity);

vib_env   = en.asr(0.14, 1.0, 0.10, gate);
lfo       = os.osc(vibrato_rate);
vib       = lfo * min(vibrato_depth, 0.0045) * vib_env;
inst_freq = cfreq * (1.0 + vib);

// --- 2. Coupled Free-Reed ODE + Bernoulli Slot Flow ---
// Single physical reed voice parameterized by natural frequency f0.
// Uses normalized symplectic Euler integration for exact pitch & unconditional
// stability across the entire 100..2200 Hz harmonica register.
free_reed(f0, p_m, chiff_gain, asym_rest) = flow_out
with {
    // Dimensionless angular step c = 2*pi*f0 / SR (clamped for Nyquist safety)
    c = min(0.45, 2.0 * ma.PI * f0 / ma.SR);

    // High mechanical Q of a thin brass cantilever tongue (slightly damped by style)
    q_mech = ba.if(style == 1, 24.0, 30.0);
    damp   = max(0.0, 1.0 - c / q_mech);

    // Side-gap clearance & asymmetric one-sided slot opening
    y0     = 0.09;
    y_rest = asym_rest;

    // 1-sample coupled recursive loop using Faust's letrec (y, v, u states)
    // Driven gently below hard clamp so velocity shapes timbre organically.
    u_flow = u
    letrec {
        'dp = max(-1.5, min(1.5, p_m + p_turb - 0.30 * u));
        'f_self = (p_m * 0.075) * max(-1.5, min(1.5, v)) * (1.0 - 0.90 * y * y);
        'v = max(-1.8, min(1.8, damp * v - c * y + c * (0.26 * dp + kick_ev * 0.30 + f_self)));
        'y = max(-1.8, min(1.8, y + c * v));
        // Asymmetric one-sided slot: opens mainly on the positive half-cycle (no 2x full-wave buzz)
        'y_open = max(0.0, y + y_rest);
        'y_gap = sqrt(y0 * y0 + y_open * y_open) - y0;
        'u = max(-1.4, min(1.4, y_gap * ba.if(dp >= 0.0, 1.0, -1.0) * sqrt(abs(dp) + 1e-6) * 1.35));
    };

    // Airflow-modulated slot turbulence (prominent breathy mouth-organ chiff)
    slot_noise = no.noise : fi.bandpass(2, 1600.0, 4800.0);
    chiff_env  = en.ar(0.003, ba.if(is_tb, 0.045, 0.035), gate);
    u_chiff    = slot_noise * (chiff_gain * (abs(u_flow) * 0.65 + chiff_env * 1.15)) * p_env;

    // Gentle asymmetric reed warmth without heavy accordion-like clipping
    flow_out = ((u_flow + 0.16 * u_flow * u_flow) * 0.95 : ma.tanh) * p_env + u_chiff * p_env;
};

// Style-specific reed coupling:
//   0 Open Folk:    single clean reed, mild asymmetry
//   1 Cupped Blues: single hotter reed, stronger asymmetry (gritty draw-harp bite)
//   2 Tremolo:      paired reeds driven by same p_m (subtle +1.0 cent shimmer)
//   3 Tongue-Block: primary reed + subtle lower-octave ghost reed
asym = ba.if(style == 1, 0.28, 0.20);
r1   = free_reed(inst_freq, p_mouth, breath, asym);
r2   = free_reed(inst_freq * 1.0006, p_mouth * 0.92, breath * 0.5, asym);
rsub = free_reed(max(110.0, inst_freq * 0.5), p_mouth * 0.50, breath * 0.3, asym);

reed_mix = ba.if(is_trem, (r1 * 0.72 + r2 * 0.36),
           ba.if(is_tb,   (r1 * 0.92 + rsub * 0.18),
                          r1));

// --- 3. Hand-Cupped Wah Modulation ---
trem_depth = 0.02 + 0.09 * eff_cup;
hand_wah   = 1.0 - trem_depth * (0.5 + 0.5 * lfo) * vib_env;

// --- 4. Oral Cavity, Cover Plates & Cupped-Hand Formants ---
// More focused oral-cavity resonance (less flat dry buzz than an accordion box)
open_mouth(x) =
    (  (x * 0.22)
     + (x : fi.resonbp(1450.0, 3.6, 0.45))   // Focused oral-cavity vowel peak
     + (x : fi.resonbp(2550.0, 3.2, 0.30))   // Soft cover-plate brass edge
     + (x : fi.resonbp(3600.0, 2.6, 0.18))   // Subtle airy shimmer
    );

cupped_mouth(x) =
    (  (x * 0.20)
     + (x : fi.resonbp(920.0,  3.2, 0.38))   // Cupped-hand lower vocal resonance
     + (x : fi.resonbp(1650.0, 3.8, 0.48))   // Blues harp "wah" nasal peak
     + (x : fi.resonbp(2400.0, 2.6, 0.14))   // Rounded upper rolloff
    );

mouth_filter(x) = open_mouth(x) * (1.0 - eff_cup) + cupped_mouth(x) * eff_cup;

process = (reed_mix * hand_wah)
        : mouth_filter
        : fi.dcblocker
        : fi.highpass(2, 240.0)
        : fi.lowpass(2, 5200.0)
        : *(gain * 0.95)
        : ma.tanh;
