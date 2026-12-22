#include "fxtest.h"
enum { SUB, DEEP, TUNE, DECAY, DRIVE, MONO, OUTPUT, MIX };
void pluginTests()
{
    for (double f : {45.0, 55.0, 82.4, 110.0}) { auto v = values(); v[DRIVE] = 0; v[SUB] = 1; v[DEEP] = 1; auto o = run(v, sine(48000, 3, f, -12), 48000); const double a = toneDb(o.L, f / 2, 48000, 96000), b = toneDb(o.L, f / 4, 48000, 96000), n = toneDb(o.L, f * 0.77, 48000, 96000); std::printf("  %.1f Hz: an octave below %.1f dB, two below %.1f dB, beside it %.0f dB\n", f, a, b, n); CHECK(a > -16 && b > -17, "%.1f Hz: no sub", f); CHECK(n < a - 30, "%.1f Hz: not clean", f); }
    { auto v = values(); v[SUB] = 1; v[MONO] = 20; auto t = drums(48000, 3), o = run(v, t, 48000); double d = 0; Take c = o; fx::Biquad h; h.hp(3000, 0.7, 48000); fx::Biquad k; k.hp(3000, 0.7, 48000); for (size_t i = 0; i < c.L.size(); i++) { const float q = k(h(c.L[i] - t.L[i])); if (i > 2000) d = std::max(d, (double)std::fabs(q)); } std::printf("  clicks above 3 kHz: %.4f\n", d); CHECK(d < 0.02, "clicks"); }
    { auto v = values(); v[SUB] = 0; Take t = sine(48000, 1, 50, -12); for (auto &x : t.R) x = -x; auto o = run(v, t, 48000); CHECK(rms(o.L, 24000) < -24, "MONO BELOW"); }
}
