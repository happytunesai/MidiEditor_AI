/*
 * MidiEditor AI
 *
 * ExportFormatSetting - the audio export format as a stable id in the
 * settings (Phase 54, the display bridge - see src/UiText.h).
 *
 * Export/format holds the format id - "wav", "flac", "oga" (OGG Vorbis) or
 * "mp3" - the same id the Export Audio dialog keeps in the format list's item
 * data. Versions before 3.1 stored the list's shown text instead, e.g.
 * "FLAC — Lossless Compressed (.flac)"; such a value is still understood by
 * the file extension in it. Header-only.
 */

#ifndef EXPORTFORMATSETTING_H_
#define EXPORTFORMATSETTING_H_

#include <QString>

namespace ExportFormatSetting {

/** The format id a stored value stands for, or an empty string when it is
 *  none of them (the dialog then keeps its default). */
inline QString idFromStored(const QString &stored) {
    const QString value = stored.trimmed();
    static const char *const kIds[] = {"wav", "flac", "oga", "mp3"};
    for (const char *id : kIds) {
        if (value == QLatin1String(id)) {
            return value;
        }
    }
    // An older version's shown text: the extension in brackets names it.
    static const struct {
        const char *marker;
        const char *id;
    } kLegacy[] = {
        {"(.wav)", "wav"},
        {"(.flac)", "flac"},
        {"(.ogg)", "oga"},
        {"(.mp3)", "mp3"},
    };
    for (const auto &legacy : kLegacy) {
        if (value.contains(QLatin1String(legacy.marker), Qt::CaseInsensitive)) {
            return QString::fromLatin1(legacy.id);
        }
    }
    return QString();
}

} // namespace ExportFormatSetting

#endif // EXPORTFORMATSETTING_H_
