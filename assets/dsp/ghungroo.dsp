declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN: GHUNGROO (6-BEAD RANDOM PELLET CLUSTER) ===
// Description: Traditional Indian Kathak/folk brass ankle-bell cluster (Ghungroo).
// Models 6 differently-sized tiny hollow brass beads (4.4-8.1 kHz), each driven
// by its own decorrelated random micro-pellet collision stream (no.multinoise(6)).
// As the foot-motion envelope decays, collision density and amplitude taper off
// organically — producing a soft, natural, non-repeating jingle shimmer.
//
// Parameters:
//   - freq        (250-1200 Hz control scaling cluster pitch; default 500 Hz)
//   - strike      (0=Crisp foot step/Chhan, 1=Soft ankle shake/Jhan)
//   - gain        (0-1, default 0.8)
//   - velocity    (0-1, default 1.0)
//   - gate        (button)
//   - decay_scale (0.1-4.0, default 1.0)
// =============================================================================
import("stdfaust.lib");

freq        = hslider("freq",        500.0, 250, 1200, 1.0);
strike      = hslider("strike",      0,     0,   1,    1);
gain        = hslider("gain",        0.8,   0,   1,    0.01);
velocity    = hslider("velocity",    1.0,   0,   1,    0.01);
gate        = button("gate");
decayScale  = hslider("decay_scale", 1.0,   0.1, 4.0,  0.05);

// Delicate high-Q tiny brass bead resonator
bellMode(f, t60, g, x) = x * 0.002 : + ~ (routing) : *(g)
with {
    T60 = max(0.005, t60);
    r = pow(0.001, 1.0 / (T60 * ma.SR));
    omega = 2.0 * ma.PI * min(f, ma.SR * 0.44) / ma.SR;
    b1 = 2.0 * r * cos(omega);
    b2 = r * r;
    routing(fb) = b1 * fb - b2 * fb';
};

// One tiny brass ghungroo bead (3 delicate high-pitched partials, fast individual decay)
tinyBell(fBase, tBase, x) =
    bellMode(fBase * 1.00, tBase * 1.10, 1.00, x) +
    bellMode(fBase * 1.41, tBase * 0.85, 0.70, x) +
    bellMode(fBase * 1.93, tBase * 0.65, 0.45, x);

trig = gate : ba.impulsify;
isShake = (strike >= 1);

// Foot-motion energy envelope: drives both collision probability and impact strength
motionAtt = ba.if(isShake, 0.022, 0.008);
motionRel = ba.if(isShake, 0.160, 0.085);
motionEnv = en.ar(motionAtt, motionRel, trig);

// Random micro-hit generator per bead: sparse soft pellet taps whose density
// and loudness naturally taper off as motionEnv decays.
pelletStream(env, n) = hit : fi.highpass(1, 4000.0)
with {
    // Threshold rises as motionEnv falls -> dense micro-hits at onset, sparse tail
    thresh = 0.96 - 0.35 * env;
    mag = max(0.0, abs(n) - thresh) / max(0.04, 1.0 - thresh);
    // Softly smooth each micro-hit (no harsh metal-banging click)
    hit = (n * mag) * env * velocity : fi.lowpass(1, 11000.0);
};

// 6 independent decorrelated noise streams -> 6 tiny detuned brass beads
tBase = decayScale * ba.if(isShake, 0.22, 0.16);
beads(n1, n2, n3, n4, n5, n6) =
    (tinyBell(freq * 8.80,  tBase * 1.10, pelletStream(motionEnv,        n1)) * 1.00 +
     tinyBell(freq * 10.00, tBase * 1.04, pelletStream(motionEnv @ 160,  n2)) * 0.94 +
     tinyBell(freq * 11.40, tBase * 0.98, pelletStream(motionEnv @ 370,  n3)) * 0.90 +
     tinyBell(freq * 12.80, tBase * 0.92, pelletStream(motionEnv @ 610,  n4)) * 0.85 +
     tinyBell(freq * 14.40, tBase * 0.86, pelletStream(motionEnv @ 890,  n5)) * 0.80 +
     tinyBell(freq * 16.20, tBase * 0.80, pelletStream(motionEnv @ 1220, n6)) * 0.74) * 0.40;

cluster = no.multinoise(6) : beads;

// Clean linear output, high-passed at 3.5 kHz for pure delicate jingle
process = (cluster * 9.0 : fi.highpass(2, 3500.0)) * (gain * 10.20)
        : min(0.85) : max(-0.85);
