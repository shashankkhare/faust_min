declare copyright "Copyright (c) 2026 Shashank Khare, MIT License";

// =============================================================================
// === PHYSICAL MODEL DESIGN ===
// Description: Traditional Indian Dholak — Right Head (Chanti / Dayan).
// Taut, high-pitched goatskin membrane (~260-420 Hz) with bright Bessel modes
// and crisp finger-edge snap (strike=0: Open/Na/Ta, strike=1: Closed/Ti/Te).
//
// Parameters (Controls):
//   - freq [unit:Hz]   (180-500 Hz, default 330 Hz)
//   - strike           (0=Open/Na/Ta ringing, 1=Closed/Ti/Te dry finger slap)
//   - gain
//   - velocity
//   - gate
//   - decay_scale
// =============================================================================
import("stdfaust.lib");

freq = hslider("freq [unit:Hz]", 330.0, 180, 500, 0.1);
strike = hslider("strike", 0, 0, 3, 1);
gain = hslider("gain", 1.0, 0.0, 1.0, 0.01);
velocity = hslider("velocity", 1.0, 0.0, 1.0, 0.01);
gate = button("gate");
decayScaleSlider = hslider("decay_scale", 1.0, 0.1, 4.0, 0.05);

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
// UMLParser maps Na -> 3 (open), Ti -> 2 (closed); also support 0=open, 1=closed
isClosed = ((strike == 1) + (strike == 2)) > 0;
dayanDecay = decayScaleSlider * ba.if(isClosed, 0.18, 1.0);

// Sharp finger impulse + brief 3-4ms skin-snap transient (routed through resonators)
finger_imp = trig * velocity * 0.40 : fi.lowpass(2, 4200.0);
snap_env = en.ar(0.0002, ba.if(isClosed, 0.004, 0.003), trig);
finger_snap = no.noise * snap_env * velocity * ba.if(isClosed, 0.12, 0.07)
              : fi.bandpass(2, 2200.0, 5200.0);
exc = finger_imp + finger_snap;

// Subtle tension snap on attack
pitch_env = en.ar(0.001, 0.025, trig);
f0 = freq * (1.0 + 0.04 * pitch_env * velocity);

m1 = resonator(f0 * 1.00, 0.34 * dayanDecay, 1.00, exc);
m2 = resonator(f0 * 1.59, 0.21 * dayanDecay, 0.58, exc);
m3 = resonator(f0 * 2.14, 0.13 * dayanDecay, 0.35, exc);
m4 = resonator(f0 * 2.30, 0.09 * dayanDecay, 0.22, exc);
m5 = resonator(f0 * 2.65, 0.06 * dayanDecay, 0.14, exc);
m6 = resonator(f0 * 2.92, 0.04 * dayanDecay, 0.08, exc);
barrel = resonator(215.0, 0.09, 0.18, exc * 0.25);

body = m1 + m2 + m3 + m4 + m5 + m6 + barrel;
process = (body * 5.0 : ma.tanh : fi.highpass(1, 120.0) : fi.lowpass(1, 6500.0)) * (gain * 18.0);
