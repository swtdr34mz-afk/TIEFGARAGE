/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (TIEFGARAGE) */
/* Three parking levels: the note on the first, an octave below on the second, two below on the third. The lamps light up as the levels are used. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float hz = 0, env = 0, a[3] = {}, ph = 0, shown = -1; int still = 0;
    bool advance(const fx::View &v) override
    {
        if (v.meter(0) > 1) hz = hz > 1 ? hz * std::pow(v.meter(0) / hz, 0.3f) : v.meter(0); const float e = juce::jlimit(0.0f, 1.0f, (fx::lin2db(v.meter(1)) + 42) / 36); env += (e - env) * (e > env ? 0.6f : 0.14f);
        const float to[] = {env, env * std::sqrt(v.value(0)), env * std::sqrt(v.value(1))}; for (int i = 0; i < 3; i++) a[i] += (to[i] - a[i]) * 0.5f; ph += v.dt * 1.3f * env;
        const float s = env * 40 + a[1] * 30 + a[2] * 37 + ph + hz * 0.1f; still = std::abs(s - shown) < 0.01f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        for (int i = 0; i < 3; i++) {
            const float y0 = (float)i * 33.4f, y1 = y0 + 31, d = 1 - 0.18f * (float)i, on = 0.18f + 0.82f * a[i];
            layer([&](fx::Canvas &c) {
                const auto con = [&](float l) { return c.a.interpolatedWith(Colour(0xff8f8b85), 0.35f).withMultipliedBrightness(l * d); };
                c.g.setGradientFill({con(0.16f), 0, y0, con(0.07f), 0, y1, false}); c.g.fillRect(juce::Rectangle<float>(0, y0, c.A, 31)); juce::Path p; p.startNewSubPath(0, y1); p.lineTo(0, y1 - 3); p.lineTo(c.A * 0.3f, y1 - 10); p.lineTo(c.A * 0.7f, y1 - 10); p.lineTo(c.A, y1 - 3); p.lineTo(c.A, y1); p.closeSubPath(); c.fill(p, con(0.12f));
                for (float q : {0.22f, 0.5f, 0.78f}) { juce::Path l; const float x = c.A * q; l.startNewSubPath(x - 6, y0 + 3); l.lineTo(x + 6, y0 + 3); l.lineTo(x + 15, y1 - 6); l.lineTo(x - 15, y1 - 6); l.closeSubPath(); c.g.setGradientFill({c.a.withAlpha(0.22f * on), 0, y0, c.a.withAlpha(0.0f), 0, y1 - 4, false}); c.g.fillPath(l); }
                for (float q : {0.355f, 0.645f}) { const float x = c.A * q; juce::ColourGradient g(con(0.06f), x - 2.4f, 0, con(0.05f), x + 2.4f, 0, false); g.addColour(0.4, con(0.30f)); c.g.setGradientFill(g); c.g.fillRect(juce::Rectangle<float>(x - 2.4f, y0, 4.8f, 31)); c.rect(x - 2.4f, y0 + 22, 4.8f, 5, c.a.withAlpha(0.8f * d)); c.rect(x - 2.4f, y0 + 23.6f, 4.8f, 1.6f, Colour(0xff0a0a0a)); }
            }, 0);
            layer([&](fx::Canvas &c) { for (float q : {0.22f, 0.5f, 0.78f}) c.rect(c.A * q - 7, y0 + 2.2f, 14, 1.1f, c.hi.withAlpha(0.25f + 0.75f * on)); }, 0.3f + 0.9f * on);
            layer([&](fx::Canvas &c) { juce::Path p; const float cyc = 8.0f / (float)(1 << i); for (int k = 0; k <= 200; k++) { const float t = (float)k / 200, y = y0 + 18 - (0.4f + (5.0f + 2.5f * (float)i) * a[i]) * std::sin(fx::PI * 2 * (t * cyc - ph / (float)(1 << i))) * std::pow(juce::jmax(0.0f, std::sin(fx::PI * t)), 0.35f); k ? p.lineTo(c.A * t, y) : p.startNewSubPath(0, y); } c.stroke(p, 1.0f + 0.45f * (float)i, c.hi.withAlpha(0.35f + 0.65f * on)); }, 0.3f + 1.0f * on);
            layer([&](fx::Canvas &c) { c.g.setColour(Colour(0xf00a0909)); c.g.fillRoundedRectangle(3, y0 + 7, 16, 14, 1.5f); c.g.fillRoundedRectangle(c.A - 27, y0 + 7, 24, 9.5f, 1.5f); c.text("-" + juce::String(i + 1), 11, y0 + 18.4f, 16, Colour(0xffede8d9), 0.5f, true); c.text(hz > 1 ? juce::String(juce::roundToInt(hz / (float)(1 << i))) + " Hz" : juce::String("-- Hz"), c.A - 15, y0 + 14.3f, 7.4f, c.hi, 0.5f);
                c.g.setGradientFill({Colour(0xff363431), 0, y1, Colour(0xff090908), 0, y1 + 2.6f, false}); c.g.fillRect(juce::Rectangle<float>(0, y1, c.A, 2.6f)); }, 0);
        }
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
