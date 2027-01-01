declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: INDIAN BENJO (BULBUL TARANG) ===
// Description: Electric Indian folk Benjo (Bulbul Tarang) with metal keys,
// twin steel melody strings, and a hot single-coil magnetic pickup.
//   - Instant fretting (no pitch-glide overshoot) + crisp metal-key plectrum snap
//   - Twin unison steel waveguides (1.000x & 1.0045x) for bright bulbul-tarang chorus
//   - Hot magnetic pickup: spatial comb (beta=0.14) + nasal 1.9 kHz coil peak +
//     asymmetric magnetic saturation (distinct electric benjo bite vs acoustic guzheng)
//
// Parameters:
//   - freq        (130-1400 Hz, default 392 Hz)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
//   - decay_scale (0.1-4.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq        = hslider("freq",        392.0, 130, 2200, 0.1);
jhala_freq  = hslider("jhala_freq",  0.0,   0,   2200, 0.1);  // 0 = follow freq (f & 1.5f); >0 = fixed drone tonic (Sa & Pa)
jhala_ratio = hslider("jhala_ratio", 1.5,   0.5, 4.0,  0.01); // 2nd Jhala string ratio (default 1.5x = fifth)
jhala_gain  = hslider("jhala_gain",  0.65,  0.0, 1.0,  0.01);
gain        = hslider("gain",        0.8,   0,   1,    0.01);
velocity    = hslider("velocity",    1.0,   0,   1,    0.01);
gate        = button("gate");
decayScale  = hslider("decay_scale", 1.0,   0.1, 4.0,  0.05);

trig = gate : ba.impulsify;

// --- 1. Crisp Metallic Plectrum / Mizrab Pluck Exciter ---
pluckEnv  = en.ar(0.00015, 0.0025, trig);
pickNoise = no.noise * pluckEnv * velocity : fi.bandpass(2, 2200.0, 9000.0);
pickImp   = trig * velocity * 0.65 : fi.lowpass(1, 9500.0);
exc       = pickImp + pickNoise * 0.85;

// --- 2. Multi-String Steel Course Waveguides (2 detuned unisons + subtle octave shimmer) ---
f0      = max(100.0, freq);
periodA = max(2.0, ma.SR / f0);
periodB = max(2.0, ma.SR / (f0 * 1.009));   // ~15 cents detuned unison -> rich chorus on fast notes
periodC = max(2.0, ma.SR / (f0 * 2.003));   // Upper-octave steel shimmer string

// Longer singing steel-string sustain (~2.4s)
t60  = max(0.60, 2.40 * decayScale * pow(392.0 / f0, 0.18));
rhoA = pow(0.001, periodA / (t60 * ma.SR));
rhoB = pow(0.001, periodB / (t60 * ma.SR));
rhoC = pow(0.001, periodC / (t60 * 0.80 * ma.SR));

loopLP = fi.lowpass(1, 9500.0 + velocity * 3500.0);
wgA = exc : (+ : de.fdelay3(4096, periodA)) ~ (loopLP : *(rhoA));
wgB = (exc @ 22) * 0.95 : (+ : de.fdelay3(4096, periodB)) ~ (loopLP : *(rhoB));
wgC = (exc @ 38) * 0.42 : (+ : de.fdelay3(4096, periodC)) ~ (loopLP : *(rhoC));

strings = (wgA + wgB + wgC) * 0.45;

// --- 3. Two Unfretted Jhala Drone Strings (default: f and 1.5*f; override via jhala_freq / jhala_ratio) ---
// Brushed lightly after the melody strings on each plectrum sweep.
jfSa = select2(jhala_freq > 0.0, f0, max(65.0, jhala_freq));
jfPa = jfSa * jhala_ratio;
perSa = max(2.0, ma.SR / jfSa);
perPa = max(2.0, ma.SR / jfPa);
t60J  = max(0.80, 2.80 * decayScale);
rhoSa = pow(0.001, perSa / (t60J * ma.SR));
rhoPa = pow(0.001, perPa / (t60J * ma.SR));
jhalaLP = fi.lowpass(1, 9000.0 + velocity * 3500.0);

wgJhalaSa = (exc @ 55) * 0.85 : (+ : de.fdelay3(4096, perSa)) ~ (jhalaLP : *(rhoSa));
wgJhalaPa = (exc @ 85) * 0.75 : (+ : de.fdelay3(4096, perPa)) ~ (jhalaLP : *(rhoPa));
jhalaStrings = (wgJhalaSa + wgJhalaPa) * jhala_gain;

// Pure acoustic steel-string bulbul tarang (melody course + Jhala drone strings)
body = (strings + jhalaStrings) : fi.highpass(2, 140.0) : fi.lowpass(1, 11000.0);

process = (body * 150.0) * gain : min(0.95) : max(-0.95);
