/*
 * MidiEditor AI
 *
 * GmNames - see GmNames.h.
 */

#include "GmNames.h"

#include <QCoreApplication>

namespace GmNames {

namespace {

const char *const kContext = "MidiFile";
const char *const kOutOfRange = QT_TRANSLATE_NOOP("MidiFile", "out of range");
const char *const kUndefined = QT_TRANSLATE_NOOP("MidiFile", "undefined");

// General MIDI Level 1 programs, index = program number.
const char *const kInstruments[128] = {
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Grand Piano"), // 0
    QT_TRANSLATE_NOOP("MidiFile", "Bright Acoustic Piano"), // 1
    QT_TRANSLATE_NOOP("MidiFile", "Electric Grand Piano"), // 2
    QT_TRANSLATE_NOOP("MidiFile", "Honky-tonk Piano"), // 3
    QT_TRANSLATE_NOOP("MidiFile", "Electric Piano 1"), // 4
    QT_TRANSLATE_NOOP("MidiFile", "Electric Piano 2"), // 5
    QT_TRANSLATE_NOOP("MidiFile", "Harpsichord"), // 6
    QT_TRANSLATE_NOOP("MidiFile", "Clavinet (Clavi)"), // 7
    QT_TRANSLATE_NOOP("MidiFile", "Celesta"), // 8
    QT_TRANSLATE_NOOP("MidiFile", "Glockenspiel"), // 9
    QT_TRANSLATE_NOOP("MidiFile", "Music Box"), // 10
    QT_TRANSLATE_NOOP("MidiFile", "Vibraphone"), // 11
    QT_TRANSLATE_NOOP("MidiFile", "Marimba"), // 12
    QT_TRANSLATE_NOOP("MidiFile", "Xylophone"), // 13
    QT_TRANSLATE_NOOP("MidiFile", "Tubular Bells"), // 14
    QT_TRANSLATE_NOOP("MidiFile", "Dulcimer"), // 15
    QT_TRANSLATE_NOOP("MidiFile", "Drawbar Organ"), // 16
    QT_TRANSLATE_NOOP("MidiFile", "Percussive Organ"), // 17
    QT_TRANSLATE_NOOP("MidiFile", "Rock Organ"), // 18
    QT_TRANSLATE_NOOP("MidiFile", "Church Organ"), // 19
    QT_TRANSLATE_NOOP("MidiFile", "Reed Organ"), // 20
    QT_TRANSLATE_NOOP("MidiFile", "Accordion"), // 21
    QT_TRANSLATE_NOOP("MidiFile", "Harmonica"), // 22
    QT_TRANSLATE_NOOP("MidiFile", "Tango Accordion"), // 23
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Guitar (nylon)"), // 24
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Guitar (steel)"), // 25
    QT_TRANSLATE_NOOP("MidiFile", "Electric Guitar (jazz)"), // 26
    QT_TRANSLATE_NOOP("MidiFile", "Electric Guitar (clean)"), // 27
    QT_TRANSLATE_NOOP("MidiFile", "Electric Guitar (muted)"), // 28
    QT_TRANSLATE_NOOP("MidiFile", "Overdriven Guitar"), // 29
    QT_TRANSLATE_NOOP("MidiFile", "Distortion Guitar"), // 30
    QT_TRANSLATE_NOOP("MidiFile", "Guitar harmonics"), // 31
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Bass"), // 32
    QT_TRANSLATE_NOOP("MidiFile", "Electric Bass (finger)"), // 33
    QT_TRANSLATE_NOOP("MidiFile", "Electric Bass (pick)"), // 34
    QT_TRANSLATE_NOOP("MidiFile", "Fretless Bass"), // 35
    QT_TRANSLATE_NOOP("MidiFile", "Slap Bass 1"), // 36
    QT_TRANSLATE_NOOP("MidiFile", "Slap Bass 2"), // 37
    QT_TRANSLATE_NOOP("MidiFile", "Synth Bass 1"), // 38
    QT_TRANSLATE_NOOP("MidiFile", "Synth Bass 2"), // 39
    QT_TRANSLATE_NOOP("MidiFile", "Violin"), // 40
    QT_TRANSLATE_NOOP("MidiFile", "Viola"), // 41
    QT_TRANSLATE_NOOP("MidiFile", "Cello"), // 42
    QT_TRANSLATE_NOOP("MidiFile", "Contrabass"), // 43
    QT_TRANSLATE_NOOP("MidiFile", "Tremolo Strings"), // 44
    QT_TRANSLATE_NOOP("MidiFile", "Pizzicato Strings"), // 45
    QT_TRANSLATE_NOOP("MidiFile", "Orchestral Harp"), // 46
    QT_TRANSLATE_NOOP("MidiFile", "Timpani"), // 47
    QT_TRANSLATE_NOOP("MidiFile", "String Ensemble 1"), // 48
    QT_TRANSLATE_NOOP("MidiFile", "String Ensemble 2"), // 49
    QT_TRANSLATE_NOOP("MidiFile", "Synth Strings 1"), // 50
    QT_TRANSLATE_NOOP("MidiFile", "Synth Strings 2"), // 51
    QT_TRANSLATE_NOOP("MidiFile", "Choir Aahs"), // 52
    QT_TRANSLATE_NOOP("MidiFile", "Voice Oohs"), // 53
    QT_TRANSLATE_NOOP("MidiFile", "Synth Choir"), // 54
    QT_TRANSLATE_NOOP("MidiFile", "Orchestra Hit"), // 55
    QT_TRANSLATE_NOOP("MidiFile", "Trumpet"), // 56
    QT_TRANSLATE_NOOP("MidiFile", "Trombone"), // 57
    QT_TRANSLATE_NOOP("MidiFile", "Tuba"), // 58
    QT_TRANSLATE_NOOP("MidiFile", "Muted Trumpet"), // 59
    QT_TRANSLATE_NOOP("MidiFile", "French Horn"), // 60
    QT_TRANSLATE_NOOP("MidiFile", "Brass Section"), // 61
    QT_TRANSLATE_NOOP("MidiFile", "Synth Brass 1"), // 62
    QT_TRANSLATE_NOOP("MidiFile", "Synth Brass 2"), // 63
    QT_TRANSLATE_NOOP("MidiFile", "Soprano Sax"), // 64
    QT_TRANSLATE_NOOP("MidiFile", "Alto Sax"), // 65
    QT_TRANSLATE_NOOP("MidiFile", "Tenor Sax"), // 66
    QT_TRANSLATE_NOOP("MidiFile", "Baritone Sax"), // 67
    QT_TRANSLATE_NOOP("MidiFile", "Oboe"), // 68
    QT_TRANSLATE_NOOP("MidiFile", "English Horn"), // 69
    QT_TRANSLATE_NOOP("MidiFile", "Bassoon"), // 70
    QT_TRANSLATE_NOOP("MidiFile", "Clarinet"), // 71
    QT_TRANSLATE_NOOP("MidiFile", "Piccolo"), // 72
    QT_TRANSLATE_NOOP("MidiFile", "Flute"), // 73
    QT_TRANSLATE_NOOP("MidiFile", "Recorder"), // 74
    QT_TRANSLATE_NOOP("MidiFile", "Pan Flute"), // 75
    QT_TRANSLATE_NOOP("MidiFile", "Blown Bottle"), // 76
    QT_TRANSLATE_NOOP("MidiFile", "Shakuhachi"), // 77
    QT_TRANSLATE_NOOP("MidiFile", "Whistle"), // 78
    QT_TRANSLATE_NOOP("MidiFile", "Ocarina"), // 79
    QT_TRANSLATE_NOOP("MidiFile", "Lead 1 (square)"), // 80
    QT_TRANSLATE_NOOP("MidiFile", "Lead 2 (sawtooth)"), // 81
    QT_TRANSLATE_NOOP("MidiFile", "Lead 3 (calliope)"), // 82
    QT_TRANSLATE_NOOP("MidiFile", "Lead 4 (chiff)"), // 83
    QT_TRANSLATE_NOOP("MidiFile", "Lead 5 (charang)"), // 84
    QT_TRANSLATE_NOOP("MidiFile", "Lead 6 (voice)"), // 85
    QT_TRANSLATE_NOOP("MidiFile", "Lead 7 (fifths)"), // 86
    QT_TRANSLATE_NOOP("MidiFile", "Lead 8 (bass + lead)"), // 87
    QT_TRANSLATE_NOOP("MidiFile", "Pad 1 (new age)"), // 88
    QT_TRANSLATE_NOOP("MidiFile", "Pad 2 (warm)"), // 89
    QT_TRANSLATE_NOOP("MidiFile", "Pad 3 (polysynth)"), // 90
    QT_TRANSLATE_NOOP("MidiFile", "Pad 4 (choir)"), // 91
    QT_TRANSLATE_NOOP("MidiFile", "Pad 5 (bowed)"), // 92
    QT_TRANSLATE_NOOP("MidiFile", "Pad 6 (metallic)"), // 93
    QT_TRANSLATE_NOOP("MidiFile", "Pad 7 (halo)"), // 94
    QT_TRANSLATE_NOOP("MidiFile", "Pad 8 (sweep)"), // 95
    QT_TRANSLATE_NOOP("MidiFile", "FX 1 (rain)"), // 96
    QT_TRANSLATE_NOOP("MidiFile", "FX 2 (soundtrack)"), // 97
    QT_TRANSLATE_NOOP("MidiFile", "FX 3 (crystal)"), // 98
    QT_TRANSLATE_NOOP("MidiFile", "FX 4 (atmosphere)"), // 99
    QT_TRANSLATE_NOOP("MidiFile", "FX 5 (brightness)"), // 100
    QT_TRANSLATE_NOOP("MidiFile", "FX 6 (goblins)"), // 101
    QT_TRANSLATE_NOOP("MidiFile", "FX 7 (echoes)"), // 102
    QT_TRANSLATE_NOOP("MidiFile", "FX 8 (sci-fi)"), // 103
    QT_TRANSLATE_NOOP("MidiFile", "Sitar"), // 104
    QT_TRANSLATE_NOOP("MidiFile", "Banjo"), // 105
    QT_TRANSLATE_NOOP("MidiFile", "Shamisen"), // 106
    QT_TRANSLATE_NOOP("MidiFile", "Koto"), // 107
    QT_TRANSLATE_NOOP("MidiFile", "Kalimba"), // 108
    QT_TRANSLATE_NOOP("MidiFile", "Bag pipe"), // 109
    QT_TRANSLATE_NOOP("MidiFile", "Fiddle"), // 110
    QT_TRANSLATE_NOOP("MidiFile", "Shanai"), // 111
    QT_TRANSLATE_NOOP("MidiFile", "Tinkle Bell"), // 112
    QT_TRANSLATE_NOOP("MidiFile", "Agogo"), // 113
    QT_TRANSLATE_NOOP("MidiFile", "Steel Drums"), // 114
    QT_TRANSLATE_NOOP("MidiFile", "Woodblock"), // 115
    QT_TRANSLATE_NOOP("MidiFile", "Taiko Drum"), // 116
    QT_TRANSLATE_NOOP("MidiFile", "Melodic Tom"), // 117
    QT_TRANSLATE_NOOP("MidiFile", "Synth Drum"), // 118
    QT_TRANSLATE_NOOP("MidiFile", "Reverse Cymbal"), // 119
    QT_TRANSLATE_NOOP("MidiFile", "Guitar Fret Noise"), // 120
    QT_TRANSLATE_NOOP("MidiFile", "Breath Noise"), // 121
    QT_TRANSLATE_NOOP("MidiFile", "Seashore"), // 122
    QT_TRANSLATE_NOOP("MidiFile", "Bird Tweet"), // 123
    QT_TRANSLATE_NOOP("MidiFile", "Telephone Ring"), // 124
    QT_TRANSLATE_NOOP("MidiFile", "Helicopter"), // 125
    QT_TRANSLATE_NOOP("MidiFile", "Applause"), // 126
    QT_TRANSLATE_NOOP("MidiFile", "Gunshot"), // 127
};
// Control change numbers with a name, index = controller number.
const char *const kControllers[128] = {
    QT_TRANSLATE_NOOP("MidiFile", "Bank Select (MSB)"), // 0
    QT_TRANSLATE_NOOP("MidiFile", "Modulation Wheel (MSB)"), // 1
    QT_TRANSLATE_NOOP("MidiFile", "Breath Controller (MSB)"), // 2
    nullptr, // 3
    QT_TRANSLATE_NOOP("MidiFile", "Foot Controller (MSB)"), // 4
    QT_TRANSLATE_NOOP("MidiFile", "Portamento Time (MSB)"), // 5
    QT_TRANSLATE_NOOP("MidiFile", "Data Entry (MSB)"), // 6
    QT_TRANSLATE_NOOP("MidiFile", "Channel Volume (MSB)"), // 7
    QT_TRANSLATE_NOOP("MidiFile", "Balance (MSB)"), // 8
    nullptr, // 9
    QT_TRANSLATE_NOOP("MidiFile", "Pan (MSB)"), // 10
    QT_TRANSLATE_NOOP("MidiFile", "Expression (MSB)"), // 11
    QT_TRANSLATE_NOOP("MidiFile", "Effect Control 1 (MSB)"), // 12
    QT_TRANSLATE_NOOP("MidiFile", "Effect Control 2 (MSB)"), // 13
    nullptr, // 14
    nullptr, // 15
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 1 (MSB)"), // 16
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 2 (MSB)"), // 17
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 3 (MSB)"), // 18
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 4 (MSB)"), // 19
    nullptr, // 20
    nullptr, // 21
    nullptr, // 22
    nullptr, // 23
    nullptr, // 24
    nullptr, // 25
    nullptr, // 26
    nullptr, // 27
    nullptr, // 28
    nullptr, // 29
    nullptr, // 30
    nullptr, // 31
    QT_TRANSLATE_NOOP("MidiFile", "Bank Select (LSB)"), // 32
    QT_TRANSLATE_NOOP("MidiFile", "Modulation Wheel (LSB)"), // 33
    QT_TRANSLATE_NOOP("MidiFile", "Breath Controller (LSB)"), // 34
    nullptr, // 35
    QT_TRANSLATE_NOOP("MidiFile", "Foot Controller (LSB)"), // 36
    QT_TRANSLATE_NOOP("MidiFile", "Portamento Time (LSB)"), // 37
    QT_TRANSLATE_NOOP("MidiFile", "Data Entry (LSB) Channel"), // 38
    QT_TRANSLATE_NOOP("MidiFile", "Channel Volume (LSB)"), // 39
    QT_TRANSLATE_NOOP("MidiFile", "Balance (LSB)"), // 40
    nullptr, // 41
    QT_TRANSLATE_NOOP("MidiFile", "Pan (LSB)"), // 42
    QT_TRANSLATE_NOOP("MidiFile", "Expression (LSB)"), // 43
    QT_TRANSLATE_NOOP("MidiFile", "Effect Control 1 (LSB)"), // 44
    QT_TRANSLATE_NOOP("MidiFile", "Effect Control 2 (LSB)"), // 45
    nullptr, // 46
    nullptr, // 47
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 1 (LSB)"), // 48
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 2 (LSB)"), // 49
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 3 (LSB)"), // 50
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 4 (LSB)"), // 51
    nullptr, // 52
    nullptr, // 53
    nullptr, // 54
    nullptr, // 55
    nullptr, // 56
    nullptr, // 57
    nullptr, // 58
    nullptr, // 59
    nullptr, // 60
    nullptr, // 61
    nullptr, // 62
    nullptr, // 63
    QT_TRANSLATE_NOOP("MidiFile", "Sustain Pedal"), // 64
    QT_TRANSLATE_NOOP("MidiFile", "Portamento On/Off"), // 65
    QT_TRANSLATE_NOOP("MidiFile", "Sostenuto"), // 66
    QT_TRANSLATE_NOOP("MidiFile", "Soft Pedal"), // 67
    QT_TRANSLATE_NOOP("MidiFile", "Legato Footswitch"), // 68
    QT_TRANSLATE_NOOP("MidiFile", "Hold 2"), // 69
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 1"), // 70
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 2"), // 71
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 3"), // 72
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 4"), // 73
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 5"), // 74
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 6"), // 75
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 7"), // 76
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 8"), // 77
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 9"), // 78
    QT_TRANSLATE_NOOP("MidiFile", "Sound Controller 10 (GM2 default: Undefined)"), // 79
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 5"), // 80
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 6"), // 81
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 7"), // 82
    QT_TRANSLATE_NOOP("MidiFile", "General Purpose Controller 8"), // 83
    QT_TRANSLATE_NOOP("MidiFile", "Portamento Control"), // 84
    nullptr, // 85
    nullptr, // 86
    nullptr, // 87
    nullptr, // 88
    nullptr, // 89
    nullptr, // 90
    QT_TRANSLATE_NOOP("MidiFile", "Effects 1 Depth (default: Reverb Send)"), // 91
    QT_TRANSLATE_NOOP("MidiFile", "Effects 2 Depth (default: Tremolo Depth)"), // 92
    QT_TRANSLATE_NOOP("MidiFile", "Effects 3 Depth (default: Chorus Send)"), // 93
    QT_TRANSLATE_NOOP("MidiFile", "Effects 4 Depth (default: Celeste [Detune] Depth)"), // 94
    QT_TRANSLATE_NOOP("MidiFile", "Effects 5 Depth (default: Phaser Depth)"), // 95
    QT_TRANSLATE_NOOP("MidiFile", "Data Increment"), // 96
    QT_TRANSLATE_NOOP("MidiFile", "Data Decrement"), // 97
    QT_TRANSLATE_NOOP("MidiFile", "Non-Registered Parameter Number (LSB)"), // 98
    QT_TRANSLATE_NOOP("MidiFile", "Non-Registered Parameter Number(MSB)"), // 99
    QT_TRANSLATE_NOOP("MidiFile", "Registered Parameter Number (LSB)"), // 100
    QT_TRANSLATE_NOOP("MidiFile", "Registered Parameter Number(MSB)"), // 101
    nullptr, // 102
    nullptr, // 103
    nullptr, // 104
    nullptr, // 105
    nullptr, // 106
    nullptr, // 107
    nullptr, // 108
    nullptr, // 109
    nullptr, // 110
    nullptr, // 111
    nullptr, // 112
    nullptr, // 113
    nullptr, // 114
    nullptr, // 115
    nullptr, // 116
    nullptr, // 117
    nullptr, // 118
    nullptr, // 119
    QT_TRANSLATE_NOOP("MidiFile", "All Sound Off"), // 120
    QT_TRANSLATE_NOOP("MidiFile", "Reset All Controllers"), // 121
    QT_TRANSLATE_NOOP("MidiFile", "Local Control On/Off"), // 122
    QT_TRANSLATE_NOOP("MidiFile", "All Notes Off"), // 123
    QT_TRANSLATE_NOOP("MidiFile", "Omni Mode Off"), // 124
    QT_TRANSLATE_NOOP("MidiFile", "Omni Mode On"), // 125
    QT_TRANSLATE_NOOP("MidiFile", "Poly Mode Off"), // 126
    QT_TRANSLATE_NOOP("MidiFile", "Poly Mode On"), // 127
};
// GM percussion key map (channel 10), index = note - 35.
const char *const kDrums[47] = {
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Bass Drum"), // 35
    QT_TRANSLATE_NOOP("MidiFile", "Bass Drum 1"), // 36
    QT_TRANSLATE_NOOP("MidiFile", "Side Stick"), // 37
    QT_TRANSLATE_NOOP("MidiFile", "Acoustic Snare"), // 38
    QT_TRANSLATE_NOOP("MidiFile", "Hand Clap"), // 39
    QT_TRANSLATE_NOOP("MidiFile", "Electric Snare"), // 40
    QT_TRANSLATE_NOOP("MidiFile", "Low Floor Tom"), // 41
    QT_TRANSLATE_NOOP("MidiFile", "Closed Hi-Hat"), // 42
    QT_TRANSLATE_NOOP("MidiFile", "High Floor Tom"), // 43
    QT_TRANSLATE_NOOP("MidiFile", "Pedal Hi-Hat"), // 44
    QT_TRANSLATE_NOOP("MidiFile", "Low Tom"), // 45
    QT_TRANSLATE_NOOP("MidiFile", "Open Hi-Hat"), // 46
    QT_TRANSLATE_NOOP("MidiFile", "Low-Mid Tom"), // 47
    QT_TRANSLATE_NOOP("MidiFile", "Hi-Mid Tom"), // 48
    QT_TRANSLATE_NOOP("MidiFile", "Crash Cymbal 1"), // 49
    QT_TRANSLATE_NOOP("MidiFile", "High Tom"), // 50
    QT_TRANSLATE_NOOP("MidiFile", "Ride Cymbal 1"), // 51
    QT_TRANSLATE_NOOP("MidiFile", "Chinese Cymbal"), // 52
    QT_TRANSLATE_NOOP("MidiFile", "Ride Bell"), // 53
    QT_TRANSLATE_NOOP("MidiFile", "Tambourine"), // 54
    QT_TRANSLATE_NOOP("MidiFile", "Splash Cymbal"), // 55
    QT_TRANSLATE_NOOP("MidiFile", "Cowbell"), // 56
    QT_TRANSLATE_NOOP("MidiFile", "Crash Cymbal 2"), // 57
    QT_TRANSLATE_NOOP("MidiFile", "Vibraslap"), // 58
    QT_TRANSLATE_NOOP("MidiFile", "Ride Cymbal 2"), // 59
    QT_TRANSLATE_NOOP("MidiFile", "Hi Bongo"), // 60
    QT_TRANSLATE_NOOP("MidiFile", "Low Bongo"), // 61
    QT_TRANSLATE_NOOP("MidiFile", "Mute Hi Conga"), // 62
    QT_TRANSLATE_NOOP("MidiFile", "Open Hi Conga"), // 63
    QT_TRANSLATE_NOOP("MidiFile", "Low Conga"), // 64
    QT_TRANSLATE_NOOP("MidiFile", "High Timbale"), // 65
    QT_TRANSLATE_NOOP("MidiFile", "Low Timbale"), // 66
    QT_TRANSLATE_NOOP("MidiFile", "High Agogo"), // 67
    QT_TRANSLATE_NOOP("MidiFile", "Low Agogo"), // 68
    QT_TRANSLATE_NOOP("MidiFile", "Cabasa"), // 69
    QT_TRANSLATE_NOOP("MidiFile", "Maracas"), // 70
    QT_TRANSLATE_NOOP("MidiFile", "Short Whistle"), // 71
    QT_TRANSLATE_NOOP("MidiFile", "Long Whistle"), // 72
    QT_TRANSLATE_NOOP("MidiFile", "Short Guiro"), // 73
    QT_TRANSLATE_NOOP("MidiFile", "Long Guiro"), // 74
    QT_TRANSLATE_NOOP("MidiFile", "Claves"), // 75
    QT_TRANSLATE_NOOP("MidiFile", "Hi Wood Block"), // 76
    QT_TRANSLATE_NOOP("MidiFile", "Low Wood Block"), // 77
    QT_TRANSLATE_NOOP("MidiFile", "Mute Cuica"), // 78
    QT_TRANSLATE_NOOP("MidiFile", "Open Cuica"), // 79
    QT_TRANSLATE_NOOP("MidiFile", "Mute Triangle"), // 80
    QT_TRANSLATE_NOOP("MidiFile", "Open Triangle"), // 81
};

QString shown(const char *source) {
    return source && *source ? QCoreApplication::translate(kContext, source) : QString();
}

} // namespace

const char *context() {
    return kContext;
}

const char *instrumentSource(int program) {
    if (program < 0 || program > 127) {
        return kOutOfRange;
    }
    return kInstruments[program];
}

QString instrumentEnglish(int program) {
    return QString::fromUtf8(instrumentSource(program));
}

QString instrumentDisplay(int program) {
    return shown(instrumentSource(program));
}

const char *controlSource(int control) {
    if (control < 0 || control > 127 || !kControllers[control]) {
        return kUndefined;
    }
    return kControllers[control];
}

QString controlEnglish(int control) {
    return QString::fromUtf8(controlSource(control));
}

QString controlDisplay(int control) {
    return shown(controlSource(control));
}

const char *drumSource(int note) {
    if (note < 35 || note > 81) {
        return nullptr;
    }
    return kDrums[note - 35];
}

QString drumEnglish(int note) {
    const char *source = drumSource(note);
    return source ? QString::fromUtf8(source) : QString();
}

QString drumDisplay(int note) {
    return shown(drumSource(note));
}

} // namespace GmNames
