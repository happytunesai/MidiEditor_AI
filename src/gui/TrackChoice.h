/*
 * MidiEditor AI
 *
 * TrackChoice - a track list that keeps the track number in item data
 * (Phase 54, the display bridge - see src/UiText.h).
 *
 * The shown label ("Track 2: Violin", translated) is never compared or read
 * back: the item is found by the number in Qt::UserRole. Used by the track
 * field of the Event properties table (EventWidget). Header-only.
 */

#ifndef TRACKCHOICE_H_
#define TRACKCHOICE_H_

#include <QComboBox>
#include <QList>
#include <QPair>
#include <QString>

namespace TrackChoice {

/** The track number every entry of \a trackNumbers shares, or -1 when the
 *  list is empty or holds different numbers (-1 entries stand for "no
 *  track"). */
inline int commonTrack(const QList<int> &trackNumbers) {
    if (trackNumbers.isEmpty()) {
        return -1;
    }
    const int first = trackNumbers.first();
    for (int number : trackNumbers) {
        if (number != first) {
            return -1;
        }
    }
    return first;
}

/** Fills \a box with one item per (track number, shown label) and selects the
 *  item of \a currentTrack - the first item when there is none. Returns the
 *  selected index. */
inline int fill(QComboBox *box, const QList<QPair<int, QString>> &tracks, int currentTrack) {
    for (const QPair<int, QString> &track : tracks) {
        box->addItem(track.second, track.first);
    }
    int index = currentTrack >= 0 ? box->findData(currentTrack) : -1;
    if (index < 0) {
        index = box->count() > 0 ? 0 : -1;
    }
    box->setCurrentIndex(index);
    return index;
}

} // namespace TrackChoice

#endif // TRACKCHOICE_H_
