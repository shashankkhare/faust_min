declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: SARANGI (BOWED GUT + GOATSKIN + TARAF HALO) ===
// True physical bowed-string model distinct from Erhu/Violin:
//   - Faust pm.violinBowedString Helmholtz slip-stick friction waveguide
//     (velocity-dependent rosin friction table, bow pressure/velocity/position)
//   - Heavy viscoelastic sheep-gut string damping (dark, husky, chest-voice
//     fundamental-heavy tone; rolls off high partials much earlier than steel)
//   - Deep carved tun-wood + loose goatskin membrane resonator
//     (~230 Hz chest belly, ~520 Hz deep vocal F1, ~920 Hz bridge-sink dip,
//     ~1150 Hz warm vocal F2, nonlinear skin compliance)
//   - 4-string metallic sympathetic taraf bank (1x, 1.5x, 2x, 3x) coupled to
//     the bridge — raga-universal harmonic shimmer (follows freq when
//     taraf_freq=0, or fixed Sa/Pa/Sa'/Pa' when taraf_freq>0)
//
// Parameters:
//   - freq          (130-1000 Hz, default 293.66 Hz D4)
//   - strike        (0=normal bowed, 1=accented bite, 2=intense/sul ponticello, 3=soft/sul tasto)
//   - bowPressure   (0-1, default 0.52)
//   - bowVelocity   (0-1, default 0.50)
//   - bowPosition   (0-1, default 0.68)
//   - taraf_freq    (0=follow freq; >0=fixed Sa tonic Hz for 1x/1.5x/2x/3x taraf)
//   - taraf_gain    (0-1, default 0.55)
//   - vibrato_rate  (2-9 Hz, default 5.0 Hz)
//   - vibrato_depth (0-0.05, default 0.0)
//   - calibration   (-0.1..0.1, default 0.0)
//   - gain          (0-1, default 0.8)
//   - velocity      (0-1, default 1.0)
//   - gate          (button)
// =============================================================================
import("stdfaust.lib");

freq              = hslider("freq",          293.66, 130, 1000, 0.1);
strike            = hslider("strike [style:knob]", 0, 0, 3, 1);
bowPressureTarget = hslider("bowPressure",   0.64,   0.0, 1.0,  0.01) : si.smoo;
bowVelocityTarget = hslider("bowVelocity",   0.62,   0.0, 1.0,  0.01) : si.smoo;
bowPositionTarget = hslider("bowPosition",   0.80,   0.0, 1.0,  0.01) : si.smoo;
tarafFreq         = hslider("taraf_freq",    0.0,    0.0, 600,  0.1);
tarafGain         = hslider("taraf_gain",    0.85,   0.0, 1.0,  0.01);
vibratoRate       = hslider("vibrato_rate",  5.0,    2.0, 9.0,  0.1) : si.smoo;
vibratoDepth      = hslider("vibrato_depth", 0.0,    0.0, 0.05, 0.001) : si.smoo;
calibration       = hslider("calibration",   0.0,   -0.1, 0.1,  0.001);
gain              = hslider("gain",          0.8,    0.0, 1.0,  0.01) : si.smoo;
velocity          = hslider("velocity",      1.0,    0.0, 1.0,  0.01) : si.smoo;
gate              = button("gate");

isAccent   = (strike == 1);
isIntense  = (strike == 2);
isSoft     = (strike == 3);

// 1. Physical Bow Envelope & Articulation (rugged underhand bow grip)
attackTime  = select2(isAccent, select2(isSoft, 0.024, 0.055), 0.008);
releaseTime = select2(isAccent, 0.055, 0.028);
bowEnv      = gate : si.smooth(ba.tau2pole(select2(gate > 0.5, releaseTime, attackTime)));

// Initial heavy-rosin catch-bite transient (grips the gut string on attack)
catchBite  = (gate : si.smooth(ba.tau2pole(0.012))) * (1.0 - (gate : si.smooth(ba.tau2pole(0.036))));
catchBoost = select2(isAccent, select2(isSoft, catchBite * 0.14, 0.0), catchBite * 0.28);

effBowPress = (select2(isSoft, select2(isIntense, select2(isAccent, bowPressureTarget, 0.72), 0.78), 0.48) : si.smoo) + catchBoost;
effBowVel   = (select2(isSoft, select2(isIntense, select2(isAccent, bowVelocityTarget, 0.68), 0.66), 0.48) : si.smoo);
effBowPos   = select2(isSoft, select2(isIntense, bowPositionTarget, 0.87), 0.70) : si.smoo;

// Full-amplitude rosin slip-stick pressure jitter (gives rugged bowed grit!)
microPress  = no.lfnoise(16.0) * 0.08 * effBowPress * bowEnv;
bowPressure = (effBowPress + microPress) * bowEnv;
bowVelocity = effBowVel * bowEnv;
bowPosition = effBowPos;

// Expressive pitch humanization + delayed vibrato (gamak/andolan)
drift         = no.lfnoise(2.2) * 0.0018 * freq;
vibEnv        = gate : si.smooth(ba.tau2pole(0.16));
vibratoLFO    = os.osc(max(0.1, vibratoRate)) * vibratoDepth * vibEnv * freq;
humanizedFreq = max(110.0, (freq : si.smooth(0.994)) + drift + vibratoLFO);

// 2. True Physical Bowed Gut-String Waveguide (Helmholtz slip-stick friction)
sarangiStringModel(stringLength, bPress, bVel, bPos) =
    pm.endChain(pm.chain(
        pm.violinNuts :
        pm.violinBowedString(max(0.04, stringLength - 0.08), bPress, bVel, bPos) :
        pm.violinBridge :
        pm.out
    ));

rawBowed = sarangiStringModel(pm.f2l(humanizedFreq) + calibration, bowPressure, bowVelocity, bowPosition);

// Preserve full bowed Helmholtz upper harmonics (only gentle LP on strike=3 soft)
gutString = select2(isSoft, rawBowed, rawBowed : fi.lowpass(1, 5200.0));

// Crisp horsehair-on-gut rosin scrape (removes flute-like purity, adds rugged bowed grit)
rosinAmt  = select2(isIntense, select2(isSoft, 0.048, 0.024), 0.068);
rosinAir  = no.noise * bowEnv * (0.7 + 0.3 * velocity) * rosinAmt : fi.highpass(2, 2200.0);

// 3. 4-String Sympathetic Taraf Bank (1x, 1.5x, 2x, 3x — raga-universal!)
//    taraf_freq = 0 -> tracks played note harmonics; >0 -> fixed Sa/Pa/Sa'/Pa' bank.
tfBase = select2(tarafFreq > 0.0, humanizedFreq, max(80.0, tarafFreq) * 2.0);
tarafString(mult, t60) = *(0.22) : (+ : de.fdelay3(4096, per)) ~ (fi.lowpass(1, 6400.0) : *(rho))
with {
    per = max(2.0, ma.SR / (tfBase * mult));
    rho = pow(0.001, per / (t60 * ma.SR));
};

tarafRaw  = (rawBowed : tarafString(1.0, 1.6))  // 1x   (Unison / Sa)
          + (rawBowed : tarafString(1.5, 1.5))  // 1.5x (Fifth / Pa)
          + (rawBowed : tarafString(2.0, 1.3))  // 2x   (Octave / Sa')
          + (rawBowed : tarafString(3.0, 1.1)); // 3x   (Twelfth / Pa')

// Metallic steel sheen on the sympathetic cloud (contrasts with rugged gut main string)
tarafHalo = (tarafRaw * 0.48) : fi.highpass(2, 260.0) : fi.peak_eq(5.0, 3200.0, 1600.0);

// 4. Carved Tun-Wood + Goatskin Soundbox Resonator (balanced warmth + bright clarity)
tMix       = (tarafGain * select2(isSoft, 1.0, 1.35)) : si.smoo;
skinBuzz(x) = x * (1.0 - 0.25 * x * x);
bodyA0     = fi.resonbp(240.0,  4.0, 0.42);   // Carved tun-wood Helmholtz chest cavity
skinMode1  = fi.resonbp(520.0,  4.5, 0.50);   // Goatskin vocal F1 resonance
skinMode2  = fi.resonbp(1150.0, 4.5, 0.50);   // Husky vocal F2 nasal wood/skin mode
skinMode3  = fi.resonbp(2300.0, 4.0, 0.50);   // Rugged gut-bridge bite
skinAir    = fi.resonbp(3400.0, 3.5, 0.45);   // Bright upper bow-string presence

skinOut    = (gutString + rosinAir) : fi.highpass(2, 110.0) : skinBuzz
           <: (bodyA0 + skinMode1 + skinMode2 + skinMode3 + skinAir + (_ * 0.75)) : *(0.58);

bodyOut    = (skinOut + tarafHalo * tMix) : ma.tanh;

process    = (bodyOut * 0.85) * gain : min(0.95) : max(-0.95);
