/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "SUB", u8"How much of the octave below." },
    { "DEEP", u8"How much of two octaves below. Careful with your speakers." },
    { "TUNE", u8"The highest note it listens to. Lower it if it gets confused." },
    { "DECAY", u8"How long the sub rings after the note." },
    { "DRIVE", u8"Harmonics for the sub: you hear it on small speakers too." },
    { "MONO BELOW", u8"Everything below this is mono." },
    { "OUTPUT", u8"The level at the end." },
    { "MIX", u8"Dry to wet." },
    { "DISPLAY", u8"Level -1 is your note, -2 an octave below, -3 two octaves below." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"It adds a clean sine an octave below what is playing, and one more below that.", u8"" },
    { 'H', u8"Down in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a kick or a bass, one note at a time (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn SUB up." },
    { 'R', u8"STEP 3", u8"DRIVE until you hear it on small speakers." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"It follows one note at a time. On chords, lower TUNE so it only hears the bass.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
