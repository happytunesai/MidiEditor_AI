/*
 * MidiEditor AI
 *
 * TrackNames - the names the editor gives tracks (Phase 54, the display bridge).
 *
 * A track name is document content: MidiTrack::setName() writes it into the
 * file as the TRACKNAME event, the game reads it (in FFXIV the track name
 * picks the instrument), the editor compares it (the paste that reuses a
 * track, the guard against splitting a split drum track again) and the AI
 * receives it. Every name the editor makes up itself is therefore English,
 * whatever the interface language - never tr().
 *
 * The one exception is shown(): a track without a name event is displayed
 * with a translated placeholder. It is for widgets only; MidiTrack::name()
 * itself returns the English untitled() for such a track, because that name
 * is copied into other documents and sent to the AI.
 *
 * Header only (Qt Core, GmNames for forChannel()), so every unit and test can
 * use it without another source file.
 */

#ifndef TRACKNAMES_H_
#define TRACKNAMES_H_

#include <QCoreApplication>
#include <QString>

#include "GmNames.h"
#include "MidiTrack.h"

namespace TrackNames {

/** What MidiTrack::name() returns for a track without a name event. */
inline QString untitled() { return QStringLiteral("Untitled track"); }

/** The same placeholder in the interface language - for widgets only. */
inline QString untitledDisplay() { return QCoreApplication::translate("MidiTrack", "Untitled track"); }

/** The name of \a track as a widget shows it: its own name, or the translated
 *  placeholder when it has none. Never stored, compared or sent. */
inline QString shown(MidiTrack *track) {
    if (!track) {
        return QString();
    }
    return track->nameEvent() ? track->name() : untitledDisplay();
}

/** The two tracks of a new document. */
inline QString tempoTrack() { return QStringLiteral("Tempo Track"); }
inline QString newInstrument() { return QStringLiteral("New Instrument"); }

/** A track added by hand (MidiFile::addTrack(), the Add Track dialog). */
inline QString newTrack() { return QStringLiteral("New Track"); }

/** A track that stands for MIDI channel \a channel (0-based, as shown). */
inline QString channel(int channel) { return QStringLiteral("Channel %1").arg(channel); }

/** Drum tracks of the channel and drum splits. otherPercussion() is also the
 *  name of a group of the FFXIV drum split, which recognises its own result
 *  by that name. */
inline QString drums() { return QStringLiteral("Drums"); }
inline QString drumsOther() { return QStringLiteral("Drums (Other)"); }
inline QString otherPercussion() { return QStringLiteral("Other Percussion"); }

/** Split Channels to Tracks: the drums on channel 9 (0-based), else the
 *  English General MIDI name of the channel's first program, else
 *  channel(). \a program < 0: the channel has no program change. */
inline QString forChannel(int channelNumber, int program) {
    if (channelNumber == 9) {
        return drums();
    }
    if (program >= 0 && program <= 127) {
        return GmNames::instrumentEnglish(program);
    }
    return channel(channelNumber);
}

/** Explode Chords: part \a number (1-based) of the track named \a base. */
inline QString chord(const QString &base, int number) {
    return base + QStringLiteral(" - Chord ") + QString::number(number);
}

/** Clone Track: the copy of the track named \a base. */
inline QString copyOf(const QString &base) { return base + QStringLiteral(" (copy)"); }

/** Paste into new tracks: a source track without a name (by its clipboard
 *  id), and a named one. pastedTrack() is also the key a later paste reuses
 *  the track by, so it must not change with the language. */
inline QString pastedTrack(int sourceId) { return QStringLiteral("Pasted Track %1").arg(sourceId); }
inline QString pasted(const QString &sourceName) { return QStringLiteral("Pasted: ") + sourceName; }

} // namespace TrackNames

#endif // TRACKNAMES_H_
