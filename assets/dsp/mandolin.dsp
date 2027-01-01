declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: MANDOLIN (DOUBLE-COURSE ARCHTOP) ===
// Based on mandolin acoustics (paired steel courses, carved-top body formants):
//   - Paired unison steel waveguides (1.000x & 1.0032x) with subtle bridge
//     cross-coupling and double-decay behavior (fast initial sink + warm tail)
//   - Crisp plectrum/pick transient with pluck-position comb filtering
//   - Stationary carved-spruce archtop body formants:
//       A0 Helmholtz air (~310 Hz), T1 top breathing (~425 Hz),
//       wood warmth (~960 Hz), natural upper-register rolloff
//
// Parameters:
//   - freq        (196-1600 Hz, default 440 Hz)
//   - strike      (0=normal pick, 1=muted chop, 2=tremolo, 3=soft/dolce sul tasto)
//   - detune      (0-10 cents, step 1, default 6 cents paired-course detuning)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
//   - decay_scale (0.2-3.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq       = hslider("freq",        440.0, 196, 1600, 0.1);
strike     = hslider("strike [style:knob]", 0, 0, 3, 1);
detune     = hslider("detune",      6.0,   0.0, 10.0, 1.0);
gain       = hslider("gain",        0.8,   0,   1,    0.01);
velocity   = hslider("velocity",    1.0,   0,   1,    0.01);
gate       = button("gate");
decayScale = hslider("decay_scale", 1.0,   0.2, 3.0,  0.05);

isChop    = (strike == 1);
isTremolo = (strike == 2);
isDolce   = (strike == 3);

trig      = gate : ba.impulsify;
tremRate  = 11.5;
tremTrig  = (os.lf_imptrain(tremRate) * gate) > 0.5;
actTrig   = select2(isTremolo, trig, max(trig, tremTrig));
tremGain  = select2(isTremolo, 1.0, 0.60 * (0.76 + 0.24 * (0.5 + 0.5 * os.osc(tremRate * 0.5))));

// 1. Crisp Plectrum / Pick Exciter with pluck-position comb
//    Normal/Chop/Tremolo: beta = 0.16 (near bridge, bright)
//    Dolce (strike == 3): beta = 0.34 (over fingerboard, warm & round)
pickDecay = select2(isDolce, 0.0022, 0.0042);
pickEnv   = en.ar(0.00015, pickDecay, actTrig);
pickLp    = select2(isDolce, 7200.0, 2600.0);
pickNoise = no.noise * pickEnv * velocity * tremGain : fi.bandpass(2, 1600.0, select2(isDolce, 7500.0, 3800.0));
pickImp   = actTrig * velocity * tremGain * select2(isChop, select2(isDolce, 0.70, 0.42), 0.95) : fi.lowpass(1, pickLp);
f0        = max(180.0, freq);
beta      = select2(isDolce, 0.16, 0.34);
combDelay = max(1.0, min(512.0, (ma.SR / f0) * beta));
exc       = (pickImp + pickNoise * select2(isDolce, 0.85, 0.35)) <: (_, de.fdelay1(512, combDelay) * -0.78) :> _;

// 2. Paired Double-Course Steel Waveguides (micro-detuned unison + double-decay)
perA  = max(2.0, ma.SR / f0);
perB  = max(2.0, ma.SR / (f0 * pow(2.0, detune / 1200.0)));  // Parameterized double-course detune (default 6c)

baseT60 = max(0.42, 1.50 * decayScale * pow(440.0 / f0, 0.35));
t60A    = select2(isChop, select2(isTremolo, baseT60, baseT60 * 0.55), 0.11);
t60B    = t60A * 1.18;
rhoA    = pow(0.001, perA / (t60A * ma.SR));
rhoB    = pow(0.001, perB / (t60B * ma.SR));

lpCut = select2(isChop, select2(isDolce, max(5200.0 + velocity * 3200.0, f0 * 6.0), 3000.0 + velocity * 1400.0), 2600.0 + velocity * 1200.0);
loopA = fi.lowpass(1, lpCut) : *(rhoA);
loopB = fi.lowpass(1, lpCut * 0.94) : *(rhoB);

// Subtle stiffness dispersion + ~1.8 ms plectrum sweep delay across paired strings
wgA = exc : (+ : de.fdelay3(4096, perA)) ~ loopA;
wgB = (exc @ 86) * 0.96 : (+ : de.fdelay3(4096, perB)) ~ loopB;
strings = (wgA + wgB) * 0.52;

// 3. Stationary Carved-Top Archtop Body Formants (A0, T1, mid-wood, rolloff)
body = strings
     : fi.highpass(2, 165.0)
     : fi.peak_eq(4.5, 310.0,  140.0)   // A0 Helmholtz f-hole air resonance
     : fi.peak_eq(3.5, 425.0,  210.0)   // T1 carved top-plate breathing mode
     : fi.peak_eq(3.0, 960.0,  580.0)   // Warm spruce/maple body cluster
     : fi.lowpass(1, select2(isDolce, 5800.0, 3800.0));

process = (body * 330.0) * gain : min(0.95) : max(-0.95);
