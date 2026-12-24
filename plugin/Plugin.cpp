/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (TIEFGARAGE) */
/* TIEFGARAGE: goes one and two floors below the note. The fundamental is picked out of the low end, its period measured
 * from crossing to crossing, and two clean sines are locked to half and a quarter of it; they breathe with the original. */
#include "FxCore.h"
using namespace fx;

enum { SUB, DEEP, TUNE, DECAY, DRIVE, MONO, OUTPUT, MIX };
const Spec &fxSpec()
{
    static const Spec s{
        "TIEFGARAGE", "TIEFGARAGE", "tiefgarage", "SUB GENERATOR", 0xffff4128u, 4, Lay::L5,
        {{"sub", "Sub", 0, 1, 0.5f}, {"deep", "Deep", 0, 1, 0}, {"tune", "Tune", 50, 300, 130, Unit::Hz, 130}, {"decay", "Decay", 20, 800, 120, Unit::Ms, 150},
         {"drive", "Drive", 0, 1, 0.2f}, {"mono", "Mono Below", 20, 250, 100, Unit::Hz, 100, nullptr, "OFF"}, {"output", "Output", -12, 12, 0, Unit::Db}, {"mix", "Mix", 0, 1, 1}},
        -1, "", {SUB, TUNE, DRIVE, MIX}, {SUB, DEEP, TUNE, DECAY, DRIVE, MONO, OUTPUT, MIX},
        {{"INIT", {}},
         {"KICK BASEMENT", {{SUB, 0.6f}, {TUNE, 90}, {DECAY, 180}, {DRIVE, 0.3f}}},
         {"BASS ELEVATOR", {{SUB, 0.45f}, {TUNE, 200}, {DECAY, 90}, {DRIVE, 0.45f}, {MONO, 140}}},
         {"LEVEL MINUS THREE", {{SUB, 0.7f}, {DEEP, 0.6f}, {TUNE, 220}, {DECAY, 250}, {DRIVE, 0.6f}, {OUTPUT, -2}}}}};
    return s;
}
namespace
{
struct Garage : Engine {
    double sr = 48000; Biquad lp[3], sideHp; Smooth sS, sD, sDr, sO, sMix; float tune = -1, mono = -1, env = 0, pk = 0, period = 0, amp = 0, inc = 0, lastX = 0, pull = 0, slew = 0, glide = 0; double phase = 0; int since = 0, good = 0; bool armed = false, flip = false; int quarter = 0;
    double tail() const override { return 10; }         /* DECAY up to 800 ms, down to nothing */
    void prepare(double r, int) override { sr = r; for (auto *s : {&sS, &sD, &sDr, &sO, &sMix}) s->prepare(sr, 30); reset(); }
    void reset() override { for (auto &b : lp) b.reset(); sideHp.reset(); tune = mono = -1; env = pk = period = amp = inc = lastX = pull = slew = glide = 0; phase = 0; since = good = quarter = 0; armed = flip = false; for (auto *s : {&sS, &sD, &sDr, &sO, &sMix}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        if (p[TUNE] != tune) { tune = p[TUNE]; lp[0].lp(tune, 0.54, sr); lp[1].lp(tune, 1.31, sr); lp[2].hp(24, 0.7071, sr); }
        if (p[MONO] != mono) { mono = p[MONO]; sideHp.hp(mono, 0.7071, sr); }
        const float kR = coef(p[DECAY], sr), kA = coef(4, sr), kP = coef(60, sr), kG = coef(6, sr), kQ = 1 - coef(10, sr), kV = 1 - coef(2.5f, sr); float top = 0;
        for (int i = 0; i < n; i++) {
            const float x = lp[2](lp[1](lp[0](0.5f * (L[i] + R[i])))), a = std::fabs(x); pk = a > pk ? a : a + kP * (pk - a); since++;
            /* a crossing counts once the wave has been well below zero */
            if (x < -0.3f * pk) armed = true;
            if (armed && x >= 0 && pk > 3e-4f) {
                armed = false; const float T = (float)since - x / std::max(1e-9f, x - lastX); since = 0;
                if (T > sr / 400 && T < sr / 24) {
                    good = std::fabs(T / std::max(1.0f, period) - 1) < 0.12f ? std::min(8, good + 1) : 0; period = good > 0 ? period + 0.4f * (T - period) : T;
                    inc = (float)(0.25 / period); quarter = (quarter + 1) & 3;
                    /* the sines are pulled towards the original's own zero, eased over 10 ms, never set there: no clicks */
                    double err = quarter * 0.25 - phase; err -= std::floor(err + 0.5); if (amp < 0.0008f) phase = quarter * 0.25; else pull = (float)(0.4 * err);
                }
            }
            lastX = x; if (since > sr / 20) good = 0;
            env = a > env ? a + kA * (env - a) : a + kR * (env - a); const float want = period > 0 ? env * 1.5f : 0; amp = want + kA * (amp - want);
            glide = amp < 0.02f ? inc : inc + kG * (glide - inc); { slew += kV * (pull * kQ - slew); pull -= slew; phase += glide + slew; } if (phase >= 1) phase -= 1; if (phase < 0) phase += 1;
            const float s = sS(p[SUB]), d = sD(p[DEEP]), dr = sDr(p[DRIVE]), g = 1 + 5 * dr, o = db2lin(sO(p[OUTPUT])), w = sMix(p[MIX]);
            float y = (float)std::sin(12.566370614359172 * phase) * s * 1.6f + (float)std::sin(6.283185307179586 * phase) * d * 1.6f;
            y = fx::mix(y, std::tanh(y * g) / (0.55f + 0.45f * g) * 1.25f, std::min(1.0f, dr * 4)) * amp; top = std::max(top, std::fabs(y));
            float mid = 0.5f * (L[i] + R[i]), sd = 0.5f * (L[i] - R[i]); const float sf = mono > 21 ? sideHp(sd) : sd;
            const float l = (mid + sf + y) * o, r = (mid - sf + y) * o; L[i] += w * (l - L[i]); R[i] += w * (r - R[i]);
        }
        m[0] = period > 0 ? (float)sr / period : 0; m[1] = env; m[2] = top; m[3] = (float)phase;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Garage>(); }
