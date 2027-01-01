declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: EKTARA (SINGLE-STRING GOURD FOLK LUTE) ===
// Based on Baul / Indian folk ektara (gopichand) acoustics:
//   - Single high-tension steel/brass wire plucked with fingernail
//   - Signature split-bamboo neck "squeeze" tension pitch bend:
//       Pitch dips smoothly downward on pluck and elastically springs back up
//   - Hollowed gourd (tumba) + stretched skin diaphragm fixed formants
//       (~260 Hz gourd Helmholtz, ~580 Hz skin resonance, ~1350 Hz bridge twang)
//       creating characteristic vowel-like wah/boing as pitch sweeps past formants
//
// Parameters:
//   - freq        (110-600 Hz, default 196 Hz G3)
//   - strike      (0=open drone, 1=deep bamboo squeeze, 2=muted chik, 3=elastic bounce)
//   - bend_depth  (0-0.30, default 0.11 — base split-bamboo squeeze pitch dip)
//   - bend_time   (0.03-0.35 s, default 0.12 s — elastic neck spring-back)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
//   - decay_scale (0.2-3.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq       = hslider("freq",        196.0, 110,  600,  0.1);
strike     = hslider("strike [style:knob]", 0, 0, 3, 1);
bendDepth  = hslider("bend_depth",  0.11,  0.0,  0.30, 0.01);
bendTime   = hslider("bend_time",   0.12,  0.03, 0.35, 0.01);
gain       = hslider("gain",        0.8,   0,    1,    0.01);
velocity   = hslider("velocity",    1.0,   0,    1,    0.01);
gate       = button("gate");
decayScale = hslider("decay_scale", 1.0,   0.2,  3.0,  0.05);

isSqueeze  = (strike == 1);
isMuted    = (strike == 2);
isBounce   = (strike == 3);

trig = gate : ba.impulsify;

// 1. Fingernail Pluck Exciter (crisp metallic nail snap on steel wire)
nailEnv   = en.ar(0.0002, select2(isMuted, 0.0035, 0.0020), trig);
nailNoise = no.noise * nailEnv * velocity : fi.bandpass(2, 1200.0, 6200.0);
nailImp   = trig * velocity * select2(isMuted, 0.72, 0.90) : fi.lowpass(1, 6500.0);
exc       = nailImp + nailNoise * select2(isMuted, 0.80, 1.05);

// 2. Split-Bamboo Neck Squeeze Tension Pitch-Bend
//    strike 0: subtle 0.04 flex (clean drone)
//    strike 1: deep 0.22 squeeze ("boing / gub-gub")
//    strike 2: muted 0.02 ("chik")
//    strike 3: elastic damped bounce (dip + slight upward overshoot)
effBend    = select2(isSqueeze, select2(isMuted, select2(isBounce, bendDepth * 0.45, bendDepth * 1.45), 0.02), max(bendDepth * 2.0, 0.22));
effTime    = select2(isSqueeze, select2(isBounce, bendTime, 0.22), max(bendTime, 0.18));
bendEnv    = en.ar(0.012, effTime, trig);
bounceOsc  = select2(isBounce, 1.0, cos(en.ar(0.001, 0.24, trig) * 4.2));
f0         = max(85.0, freq * (1.0 - effBend * bendEnv * bounceOsc));
period     = max(2.0, ma.SR / f0);

// High-tension steel wire waveguide coupled to lossy skin diaphragm
baseT60    = max(0.45, 1.45 * decayScale * pow(196.0 / max(110.0, freq), 0.25));
t60        = select2(isMuted, baseT60, 0.13);
rho        = pow(0.001, period / (t60 * ma.SR));
wireLoop   = fi.lowpass(1, select2(isMuted, 3800.0 + velocity * 2600.0, 2400.0)) : *(rho);
wireOut    = exc : (+ : de.fdelay3(4096, period)) ~ wireLoop;

// 3. Gourd (Tumba) + Stretched Skin Diaphragm Formants (creates wah/boing on bend)
gourdBody  = wireOut
           : fi.highpass(2, 95.0)
           : fi.peak_eq(5.5, 260.0,  110.0)   // Hollowed gourd Helmholtz cavity
           : fi.peak_eq(4.5, 580.0,  290.0)   // Stretched goat/deer-skin diaphragm
           : fi.peak_eq(3.5, 1350.0, 620.0)   // Bridge / gourd nasal twang
           : fi.lowpass(1, 4800.0);

process = (gourdBody * 74.4) * gain : min(0.95) : max(-0.95);
