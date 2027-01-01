declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN ===
// Description: Traditional Indian folk barrel drum (Dholak) modeled with:
//   - Left head (Dagga/Bayan): masala-loaded bass membrane with palm-heel pitch scoop
//   - Right head (Chanti/Dayan): taut high-pitched goatskin with Bessel modes & crisp finger-slap
//   - Shared wooden barrel body resonance
//
// Parameters (Controls):
//   - freq [unit:Hz]        (Left/Bayan fundamental, ~75-120 Hz)
//   - freq_right [unit:Hz]  (Right/Dayan fundamental, ~280-400 Hz)
//   - strike                (0=Bayan open/Ge, 1=Bayan closed/Ka, 2=Dayan open/Na, 3=Dayan closed/Ti, 4=Composite Dha/Dhin)
//   - gain
//   - velocity
//   - gate
//   - decay_scale
// =============================================================================
import("stdfaust.lib");

// --- Controls ---
freq = hslider("freq [unit:Hz]", 95.0, 65, 300, 0.1);
freq_right = hslider("freq_right [unit:Hz]", 330.0, 150, 500, 0.1);
strike = hslider("strike", 0, 0, 4, 1);
gain = hslider("gain", 1.0, 0.0, 2.0, 0.01);
velocity = hslider("velocity", 1.0, 0.0, 1.0, 0.01);
gate = button("gate");
decayScaleSlider = hslider("decay_scale", 1.0, 0.1, 4.0, 0.05);
meend = hslider("meend", 0.65, 0.0, 1.0, 0.01);

// Robust 2-Pole Resonator (Direct Form II)
resonator(f, t60, g, x) = x * 0.002 : + ~ (routing) : *(g)
with {
    T60 = max(0.001, t60);
    r = pow(0.001, 1.0 / (T60 * ma.SR));
    omega = 2.0 * ma.PI * min(f, ma.SR * 0.45) / ma.SR;
    b1 = 2.0 * r * cos(omega);
    b2 = r * r;
    routing(fb) = b1 * fb - b2 * fb';
};

// Trigger routing by strike code
trig = gate : ba.impulsify;
isBayanOpen   = (strike == 0) + (strike == 4) > 0;
isBayanClosed = (strike == 1);
isDayanOpen   = (strike == 2) + (strike == 4) > 0;
isDayanClosed = (strike == 3);

trigBayan = trig * (isBayanOpen + isBayanClosed > 0);
trigDayan = trig * (isDayanOpen + isDayanClosed > 0);

bayanDecay = decayScaleSlider * ba.if(isBayanClosed, 0.18, 1.0);
dayanDecay = decayScaleSlider * ba.if(isDayanClosed, 0.18, 1.0);

// --- 1. Left Head: Dagga / Bayan (Masala-loaded bass membrane) ---
// Authentic dholak palm-heel meend on open strokes (Ge/Dha/Dhin):
// fundamental blooms first, then palm-heel slides forward gliding pitch up ~45-65%.
bayan_pitch_env = en.ar(0.085, 0.34, trig * isBayanOpen);
bayan_freq = freq * (1.0 + (0.65 * meend) * bayan_pitch_env * (0.5 + 0.5 * velocity));

// Soft palm impulse + brief skin-slap transient (brighter & drier on closed Ka)
bayan_impulse = trigBayan * velocity * 0.45 : fi.lowpass(2, ba.if(isBayanClosed, 900.0, 260.0));
bayan_slap_env = en.ar(0.0004, ba.if(isBayanClosed, 0.006, 0.004), trigBayan);
bayan_slap = no.noise * bayan_slap_env * velocity * ba.if(isBayanClosed, 0.14, 0.04)
             : fi.bandpass(2, 500.0, 2000.0);
excitationBayan = bayan_impulse + bayan_slap;

bayan_mode1 = resonator(bayan_freq * 1.00, 0.78 * bayanDecay, 1.00, excitationBayan);
bayan_mode2 = resonator(bayan_freq * 1.59, 0.40 * bayanDecay, 0.48, excitationBayan);
bayan_mode3 = resonator(bayan_freq * 2.14, 0.18 * bayanDecay, 0.22, excitationBayan);
bayan_mode4 = resonator(bayan_freq * 2.65, 0.08 * bayanDecay, 0.10, excitationBayan);
bayan_body = bayan_mode1 + bayan_mode2 + bayan_mode3 + bayan_mode4;

// --- 2. Right Head: Chanti / Dayan (Taut, bright goatskin, Bessel modes) ---
// Sharp finger strike + brief skin-snap transient (all routed through membrane resonators)
dayan_impulse = trigDayan * velocity * 0.40 : fi.lowpass(2, 4200.0);
dayan_snap_env = en.ar(0.0002, ba.if(isDayanClosed, 0.004, 0.003), trigDayan);
dayan_snap = no.noise * dayan_snap_env * velocity * ba.if(isDayanClosed, 0.12, 0.07)
             : fi.bandpass(2, 2200.0, 5200.0);
excitationDayan = dayan_impulse + dayan_snap;

// Slight upward tension snap on attack
dayan_pitch_env = en.ar(0.001, 0.025, trigDayan);
dayan_freq = freq_right * (1.0 + 0.04 * dayan_pitch_env * velocity);

dayan_mode1 = resonator(dayan_freq * 1.00, 0.32 * dayanDecay, 1.00, excitationDayan);
dayan_mode2 = resonator(dayan_freq * 1.59, 0.20 * dayanDecay, 0.60, excitationDayan);
dayan_mode3 = resonator(dayan_freq * 2.14, 0.13 * dayanDecay, 0.36, excitationDayan);
dayan_mode4 = resonator(dayan_freq * 2.30, 0.09 * dayanDecay, 0.22, excitationDayan);
dayan_mode5 = resonator(dayan_freq * 2.65, 0.06 * dayanDecay, 0.14, excitationDayan);
dayan_mode6 = resonator(dayan_freq * 2.92, 0.04 * dayanDecay, 0.08, excitationDayan);
dayan_body = dayan_mode1 + dayan_mode2 + dayan_mode3 + dayan_mode4 + dayan_mode5 + dayan_mode6;

// --- 3. Shared Wooden Barrel Body Coupling ---
barrel_in = (excitationBayan + excitationDayan) * 0.25;
barrel_res = resonator(210.0, 0.11, 0.35, barrel_in);

// --- Mix & Output Stage ---
drum_mix = bayan_body * 1.05 + dayan_body * 1.15 + barrel_res * 0.35;
process = (drum_mix * 5.0 : ma.tanh : fi.highpass(1, 45.0) : fi.lowpass(1, 6500.0)) * (gain * 1.15);
