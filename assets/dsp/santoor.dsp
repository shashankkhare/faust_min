declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === KASHMIRI / HINDUSTANI CONCERT SANTOOR PHYSICAL MODEL ===
// Physical Architecture:
//   1. Curved walnut mallets (Kalam) with gravity-rebound multi-bounce physics:
//      - strike = 0: Single crisp kalam strike (Madhya / Drut phrases)
//      - strike = 1: Gentle 6-rebound Kalam placement (accelerating & softening
//                    115->92->74->59->47->38 ms as the mallet settles on the string)
//      - strike = 2: Extended 8-rebound Alaap shimmer placement (140..33 ms)
//   2. Direct bridge-foot wood knock transient (transmitted through the movable
//      chess-piece walnut bridge into the stiffened top plate on each contact).
//   3. 3-string triplet course waveguide (+/-1.2 cents) with brass-rod bridge
//      cap termination (preserving crystalline upper harmonics) & 60ms '_' damp.
//   4. Shallow soundpost-stiffened trapezoidal walnut box resonator (6 staggered
//      transverse plate modes 345..4800 Hz from wide base to narrow apex, no
//      boomy guitar Helmholtz hole) + coupled 100-string sympathetic plate halo.
// =============================================================================
import("stdfaust.lib");

// Expert Play Range: Santoor typical range C3 (130 Hz) to C6 (1046 Hz).
freq        = hslider("freq", 440.0, 130, 1046, 0.01);
velocity    = hslider("velocity", 0.8, 0, 1, 0.01);
gate        = button("gate");
strike      = nentry("strike", 0, 0, 2, 1);
gain        = hslider("gain", 1.0, 0, 1, 0.01);
calibration = hslider("calibration", 0, -100, 100, 0.01);
sympathetic = hslider("sympathetic", 1.0, 0.0, 2.0, 0.01) : si.smoo;

cfreq = freq * (2.0 ^ (calibration / 1200.0));

// --- 1. Sample counter from noteOn & Kalam gravity-rebound schedule ---
rawTrig = (gate - gate') > 0.0;

elapsedSamples = loop ~ _
with {
    loop(s) = ba.if(rawTrig, 0.0, min(ma.SR * 4.0, s + 1.0));
};

hitAt(tSec) = (abs(elapsedSamples - int(tSec * ma.SR)) < 0.5) * ((tSec == 0.0) | (gate > 0.0));

singlePulse  = rawTrig * 1.0;

// Strike 1: gentle 6-rebound gravity placement (intervals: 115, 92, 74, 59, 47, 38 ms)
bounce1Pulse = rawTrig * 1.00
             + hitAt(0.115) * 0.58
             + hitAt(0.207) * 0.38
             + hitAt(0.281) * 0.25
             + hitAt(0.340) * 0.17
             + hitAt(0.387) * 0.11
             + hitAt(0.425) * 0.07;

// Strike 2: extended 8-rebound Alaap shimmer placement (intervals: 140, 114, 92, 75, 61, 50, 41, 33 ms)
bounce2Pulse = rawTrig * 1.00
             + hitAt(0.140) * 0.65
             + hitAt(0.254) * 0.46
             + hitAt(0.346) * 0.33
             + hitAt(0.421) * 0.24
             + hitAt(0.482) * 0.17
             + hitAt(0.532) * 0.12
             + hitAt(0.573) * 0.08
             + hitAt(0.606) * 0.05;

activeStrikeAmp = ba.if(strike >= 1.5, bounce2Pulse,
                  ba.if(strike >= 0.5, bounce1Pulse, singlePulse));

// --- 2. Curved walnut Kalam mallet excitation + bridge-foot wood knock ---
malletSamples = max(10.0, min(96.0, ma.SR * 0.62 / cfreq));

strikeTrigger = activeStrikeAmp > 0.001;
latchedAmp    = ba.latch(strikeTrigger, activeStrikeAmp);

malletTimer = strikeTrigger : pulse_counter
with {
    pulse_counter(t) = loop ~ _
    with {
        loop(cnt) = ba.if(t > 0.0, malletSamples, max(0.0, cnt - 1.0));
    };
};

malletActive   = malletTimer > 0.0;
malletProgress = 1.0 - (malletTimer / malletSamples);
woodTap        = sin(ma.PI * malletProgress) * malletActive;
woodClick      = no.noise * sin(ma.PI * malletProgress) * malletActive * 0.24;

effVel = velocity * latchedAmp;
exc    = (woodTap * 0.80 + woodClick) * effVel
       : fi.lowpass(2, 1800.0 + effVel * 6500.0);

// Direct bridge-to-tabli walnut knock (short woody transient on each kalam bounce)
bridgeKnock = woodClick * effVel * 0.45
            : (_ <: (fi.resonbp(355.0, 5.0, 1.0), fi.resonbp(740.0, 6.0, 0.7)) :> _);

// --- 3. 3-String Triplet Course Waveguide (brass-capped walnut bridges) ---
targetT60 = ba.if(gate > 0.0, max(1.9, 3.4 - 1.3 * (cfreq / 1046.0)), 0.060)
          : si.smooth(ba.tau2pole(0.008));
loopGain  = pow(0.001, 1.0 / max(1.0, cfreq * targetT60));

santoor_string(detune) = exc : + ~ (
    de.fdelay(4096, delayLen)
    : dispersion
    : stringLPF
    : *(loopGain)
)
with {
    sfreq      = cfreq * detune;
    delayLen   = max(2.0, (ma.SR / sfreq) - 1.85);
    dispersion = fi.allpassnn(1, 0.055 * max(0.0, 1.0 - sfreq / 2600.0));
    // Brass rod cap on walnut bridge preserves bright metallic upper partials
    stringLPF  = fi.lowpass(1, min(16000.0, 4800.0 + sfreq * 9.0));
};

rawCourse = (santoor_string(1.0000) + santoor_string(1.0007) * 0.92 + santoor_string(0.9993) * 0.92) / 2.84;

// Near-bridge strike point (kalam strikes ~1/7th of string length from the bridge,
// enriching shimmering 2nd-6th harmonics characteristic of Santoor)
strikeCombDelay = max(1.5, (ma.SR / cfreq) * 0.14);
courseOut = rawCourse - 0.55 * de.fdelay(1024, strikeCombDelay, rawCourse);

// --- 4. Shallow Soundpost-Stiffened Trapezoidal Walnut Box + Sympathetic Halo ---
// Unlike hollow guitars/gourds (90-110 Hz Helmholtz boom), Santoor is a shallow
// closed walnut trapezoid (~8 cm deep) braced with internal soundposts (dandi),
// spreading transverse plate modes from wide bass end (345 Hz) to narrow treble
// apex (1850 Hz), plus brass bridge-cap bell sheen (3350 & 4800 Hz).
trapezoidBox(x) = x : fi.highpass(2, 155.0) <: (
    *(0.42),
    fi.resonbp(345.0,  4.5, 0.20),
    fi.resonbp(540.0,  5.5, 0.18),
    fi.resonbp(815.0,  6.5, 0.20),
    fi.resonbp(1240.0, 7.0, 0.18),
    fi.resonbp(1850.0, 6.0, 0.15),
    fi.resonbp(3350.0, 4.5, 0.12),
    fi.resonbp(4800.0, 4.0, 0.08)
) :> _;

// Tuned sympathetic string feedback coupled across the tabli:
//   - 0.5x (sub-octave, range-gated to >= 130 Hz): warm 2nd-harmonic bloom
//   - 1.0x (unison course across adjacent bridges)
//   - 2.0x (octave above)
//   - 3.0x (octave + fifth / 12th)
sympString(mul, amt) = loop
with {
    sf     = max(100.0, min(ma.SR * 0.42, cfreq * mul));
    dLen   = max(2.0, (ma.SR / sf) - 1.0);
    sT60   = ba.if(gate > 0.0, 2.2, 0.080) : si.smooth(ba.tau2pole(0.010));
    sGain  = pow(0.001, 1.0 / max(1.0, sf * sT60));
    sLPF   = fi.lowpass(1, min(14000.0, 3200.0 + sf * 4.0));
    loop   = (+ ~ (de.fdelay(4096, dLen) : sLPF : *(sGain))) : *(amt);
};

hasSubOctave = ba.if(cfreq * 0.5 >= 130.0, 1.0, 0.0);

sympatheticStrings(x) = x : fi.highpass(1, 140.0) : fi.lowpass(1, 7500.0) <: (
    sympString(0.5, 0.025 * hasSubOctave),
    sympString(1.0, 0.055),
    sympString(2.0, 0.045),
    sympString(3.0, 0.028)
) :> _;

bodyOut = (courseOut + bridgeKnock) : trapezoidBox <: (_, (sympatheticStrings : *(sympathetic))) :> _;

process = bodyOut
        : fi.dcblocker
        : *(gain * 17.5)
        : ma.tanh;
