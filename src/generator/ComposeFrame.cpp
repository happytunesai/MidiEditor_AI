#include "ComposeFrame.h"

#include <QCoreApplication>

#include "MidiComposerBackend.h"

#include "../midi/MidiFile.h"

namespace {

// Letters and digits only, lower case: "Acoustic Guitar(nylon)" and
// "Acoustic Guitar (nylon)" are the same instrument.
QString plain(const QString &name) {
    QString out;
    out.reserve(name.size());
    for (const QChar c : name) {
        if (c.isLetterOrNumber()) out.append(c.toLower());
    }
    return out;
}

} // namespace

QStringList ComposeFrame::instruments() {
    QStringList names;
    names.reserve(128);
    for (int program = 0; program < 128; ++program) {
        names << MidiFile::gmInstrumentNameEnglish(program);
    }
    return names;
}

QStringList ComposeFrame::instrumentsDisplay() {
    QStringList names;
    names.reserve(128);
    for (int program = 0; program < 128; ++program) {
        names << MidiFile::gmInstrumentName(program);
    }
    return names;
}

QStringList ComposeFrame::drumKits() {
    // midi-composer's kits (NativeBackend::drumKitProgram has their programs)
    return {QStringLiteral("None"),     QStringLiteral("Standard"), QStringLiteral("Room"),
            QStringLiteral("Power"),    QStringLiteral("Electric"), QStringLiteral("TR-808"),
            QStringLiteral("Jazz"),     QStringLiteral("Blush"),    QStringLiteral("Orchestra")};
}

QString ComposeFrame::drumKitDisplay(const QString &id) {
    // "TR-808" is a name; the others are words
    const QString k = id.trimmed().toLower();
    if (k == QLatin1String("none"))
        return QCoreApplication::translate("ComposeFrame", "None", "drum kit");
    if (k == QLatin1String("standard"))
        return QCoreApplication::translate("ComposeFrame", "Standard", "drum kit");
    if (k == QLatin1String("room"))
        return QCoreApplication::translate("ComposeFrame", "Room", "drum kit");
    if (k == QLatin1String("power"))
        return QCoreApplication::translate("ComposeFrame", "Power", "drum kit");
    if (k == QLatin1String("electric"))
        return QCoreApplication::translate("ComposeFrame", "Electric", "drum kit");
    if (k == QLatin1String("jazz"))
        return QCoreApplication::translate("ComposeFrame", "Jazz", "drum kit");
    if (k == QLatin1String("blush")) {
        // the id is the model's own spelling and stays "Blush" as a value; the kit is GM's brush kit
        //: the drum kit played with brushes (General MIDI's "Brush" kit)
        return QCoreApplication::translate("ComposeFrame", "Brush", "drum kit");
    }
    if (k == QLatin1String("orchestra"))
        return QCoreApplication::translate("ComposeFrame", "Orchestra", "drum kit");
    return id;
}

QString ComposeFrame::valueDisplay(const QString &value) {
    if (value == QLatin1String("auto")) {
        return QCoreApplication::translate("ComposeFrame", "auto", "meter or key: the model chooses");
    }
    return value;
}

QStringList ComposeFrame::meters() {
    return {QStringLiteral("auto"), QStringLiteral("4/4"), QStringLiteral("2/4"), QStringLiteral("3/4"),
            QStringLiteral("6/4"),  QStringLiteral("7/4"), QStringLiteral("2/2"), QStringLiteral("3/2"),
            QStringLiteral("4/2"),  QStringLiteral("3/8"), QStringLiteral("5/8"), QStringLiteral("6/8"),
            QStringLiteral("7/8"),  QStringLiteral("9/8"), QStringLiteral("12/8")};
}

QStringList ComposeFrame::keys() {
    // by key signature, seven flats to seven sharps, each major with its relative minor
    static const char *const kKeys[] = {"Cb", "Abm", "Gb", "Ebm", "Db", "Bbm", "Ab", "Fm", "Eb", "Cm",
                                        "Bb", "Gm",  "F",  "Dm",  "C",  "Am",  "G",  "Em", "D",  "Bm",
                                        "A",  "F#m", "E",  "C#m", "B",  "G#m", "F#", "D#m", "C#", "A#m"};
    QStringList keys{QStringLiteral("auto")};
    for (const char *key : kKeys) {
        keys << MidiComposerBackend::normalizeKey(QString::fromLatin1(key));
    }
    return keys;
}

int ComposeFrame::programOf(const QString &name, const QStringList &serverNames) {
    const QString wanted = plain(name);
    if (wanted.isEmpty()) {
        return -1;
    }
    // a server's own list first: a name that was taken from it means its row
    for (int program = 0; program < serverNames.size() && program < 128; ++program) {
        if (plain(serverNames.at(program)) == wanted) return program;
    }
    const QStringList own = instruments();
    for (int program = 0; program < own.size(); ++program) {
        if (plain(own.at(program)) == wanted) return program;
    }
    // a shorter spelling of exactly one instrument
    int found = -1;
    for (int program = 0; program < own.size(); ++program) {
        if (plain(own.at(program)).startsWith(wanted)) {
            if (found >= 0) return -1; // two begin that way: not told apart
            found = program;
        }
    }
    return found;
}

QList<int> ComposeFrame::programsOf(const QStringList &names, const QStringList &serverNames,
                                    QStringList *unknown) {
    QList<int> programs;
    for (const QString &name : names) {
        const int program = programOf(name, serverNames);
        if (program < 0) {
            if (unknown) unknown->append(name);
        } else if (!programs.contains(program)) {
            programs.append(program);
        }
    }
    return programs;
}
