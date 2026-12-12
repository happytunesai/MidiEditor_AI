/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "MatrixWidget.h"
#include "../MidiEvent/MidiEvent.h"
#include "../ai/FfxivVoiceAnalyzer.h"
#include <iterator>
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/ControlChangeEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiInput.h"
#include "../midi/MidiPlayer.h"
#include "../midi/SidAudioPlayer.h"
#include "../midi/MidiTrack.h"
#include "../midi/TrackNames.h"
#include "../midi/PlayerThread.h"
#include "../protocol/Protocol.h"
#include "../tool/EditorTool.h"
#include "../tool/Selection.h"
#include "../tool/Tool.h"
#include "../gui/Appearance.h"
#include "../gui/ChannelVisibilityManager.h"
#include "../midi/MidiOutput.h"
#ifdef MIDIEDITOR_COLLAB_ENABLED
#include "../collab/CollabService.h"
#include <QHelpEvent>
#include <QToolTip>
#endif

#include <QList>
#include <QSettings>
#include <QMenu>
#include <QContextMenuEvent>
#include <QPointer>
#include <climits>
#include <cmath>

#include "MainWindow.h"

#define NUM_LINES 139
#define PIXEL_PER_S 100
#define PIXEL_PER_LINE 11
#define PIXEL_PER_EVENT 15

MatrixWidget::MatrixWidget(QSettings *settings, QWidget *parent)
    : PaintWidget(parent), _settings(settings) {
    screen_locked = false;
    startTimeX = 0;
    // Default vertical scroll: center on the C3..C6 range (lines 43..79,
    // midpoint ~61) so a freshly opened editor lands in the playable middle
    // octaves instead of way up at C7+ or down at C1.
    startLineY = 40;
    endTimeX = 0;
    endLineY = 0;
    // The visible tick range is only assigned in paintEvent, but setFile() reads
    // it (through eventInWidget) before the first paint ever runs - so give it a
    // defined start value instead of an indeterminate one.
    startTick = 0;
    endTick = 0;
    file = 0;
    scaleX = 1;
    pianoEvent = new NoteOnEvent(0, 100, 0, 0);
    scaleY = 1;
    lineNameWidth = 110;
    timeHeight = 50;
    markerBarHeight = 0;
    currentTempoEvents = new QList<MidiEvent *>;
    currentTimeSignatureEvents = new QList<TimeSignatureEvent *>;
    msOfFirstEventInList = 0;
    objects = new QList<MidiEvent *>;
    velocityObjects = new QList<MidiEvent *>;
    EditorTool::setMatrixWidget(this);
    setMouseTracking(true);
    setFocusPolicy(Qt::ClickFocus);

    setRepaintOnMouseMove(false);
    setRepaintOnMousePress(false);
    setRepaintOnMouseRelease(false);

    connect(MidiPlayer::playerThread(), SIGNAL(timeMsChanged(int)),
            this, SLOT(timeMsChanged(int)));

    pixmap = 0;
    _div = 2;

    // Cache rendering settings to avoid reading from QSettings on every paint event
    _antialiasing = _settings->value("rendering/antialiasing", true).toBool();
    _smoothPixmapTransform = _settings->value("rendering/smooth_pixmap_transform", true).toBool();

    // Initialize scroll repaint suppression flag
    _suppressScrollRepaints = false;

    // Cache appearance colors to avoid expensive theme checks on every paint event
    updateCachedAppearanceColors();
}

MatrixWidget::~MatrixWidget() {
    // Phase 28: a view is created per editor group and destroyed again when the
    // group is collapsed, so these raw allocations have to be freed here - none
    // of them is a QObject child. The lists only borrow event pointers (the
    // MidiFile owns the events), so deleting the containers is correct.
    delete pixmap;
    pixmap = 0;
    delete objects;
    delete velocityObjects;
    delete currentTempoEvents;
    delete currentTimeSignatureEvents;
    delete pianoEvent;
}

void MatrixWidget::setScreenLocked(bool b) {
    screen_locked = b;
}

bool MatrixWidget::screenLocked() {
    return screen_locked;
}

namespace {
// Playback can be driven by the MIDI player OR the authentic SID player
// (Emulation mode); the playback cursor follows whichever is running.
inline bool sidOrMidiPlaying() {
    return MidiPlayer::isPlaying() || SidAudioPlayer::instance()->isPlaying();
}
// A document plays (the MIDI player or the SID player): not a generated variant
// heard on its own (MidiPlayer::playDetached), whose time is not this document's.
inline bool documentPlaying() {
    return MidiPlayer::playsDocument() || SidAudioPlayer::instance()->isPlaying();
}
inline int playbackTimeMs() {
    return SidAudioPlayer::instance()->isPlaying()
               ? SidAudioPlayer::instance()->positionMs()
               : MidiPlayer::timeMs();
}
} // namespace

void MatrixWidget::timeMsChanged(int ms, bool ignoreLocked) {
    if (!file)
        return;
    // the player's time while a variant plays on its own is the variant's: the view
    // stays where it is (a call that positions the view on purpose passes ignoreLocked)
    if (!ignoreLocked && MidiPlayer::isPlaying() && !documentPlaying())
        return;

    int x = xPosOfMs(ms);
    bool smoothScroll = Appearance::smoothPlaybackScrolling();
    bool isPlaying = sidOrMidiPlaying();

    // Capture dynamic offset when playback starts
    if (isPlaying && !_wasPlaying) {
        _dynamicOffsetMs = ms - startTimeX;
        if (_dynamicOffsetMs < 0) _dynamicOffsetMs = 0;
    }
    _wasPlaying = isPlaying;

    if (!screen_locked || ignoreLocked) {
        if (smoothScroll && isPlaying) {
            int desiredStartTime = ms - _dynamicOffsetMs;
            if (desiredStartTime < 0) desiredStartTime = 0;

            if (file->maxTime() <= endTimeX && desiredStartTime >= startTimeX) {
                update();
                return;
            }

            emit scrollChanged(desiredStartTime, (file->maxTime() - endTimeX + startTimeX), startLineY,
                               NUM_LINES - (endLineY - startLineY));
            return;
        } else if (x < lineNameWidth || ms < startTimeX || ms > endTimeX || x > width() - 100) {
            if (file->maxTime() <= endTimeX && ms >= startTimeX) {
                update();
                return;
            }

            emit scrollChanged(ms, (file->maxTime() - endTimeX + startTimeX), startLineY,
                               NUM_LINES - (endLineY - startLineY));
            return;
        }
    }

    update();
}

void MatrixWidget::revealLine(int line) {
    if (!file || line < 0 || line >= NUM_LINES)
        return;
    const int visibleLines = qMax(1, endLineY - startLineY);
    if (line >= startLineY && line < endLineY)
        return; // already on screen - don't move the view
    int newStartLine = line - visibleLines / 2;
    if (newStartLine < 0)
        newStartLine = 0;
    // Overshoot at the bottom is clamped inside scrollYChanged().
    scrollYChanged(newStartLine);
    emit scrollChanged(startTimeX, file->maxTime() - endTimeX + startTimeX,
                       startLineY, NUM_LINES - (endLineY - startLineY));
}

void MatrixWidget::scrollXChanged(int scrollPositionX) {
    if (!file)
        return;

    startTimeX = scrollPositionX;
    endTimeX = startTimeX + ((width() - lineNameWidth) * 1000) / (PIXEL_PER_S * scaleX);

    // more space than needed: scale x
    if (endTimeX - startTimeX > file->maxTime()) {
        endTimeX = file->maxTime();
        startTimeX = 0;
    } else if (startTimeX < 0) {
        endTimeX -= startTimeX;
        startTimeX = 0;
    } else if (endTimeX > file->maxTime()) {
        startTimeX += file->maxTime() - endTimeX;
        endTimeX = file->maxTime();
    }

    // Only repaint if not suppressed (to prevent cascading repaints)
    if (!_suppressScrollRepaints) {
        registerRelayout();
        update();
    }
}

void MatrixWidget::scrollYChanged(int scrollPositionY) {
    if (!file)
        return;

    startLineY = scrollPositionY;

    double space = height() - timeHeight;
    double lineSpace = scaleY * PIXEL_PER_LINE;
    double linesInWidget = space / lineSpace;
    endLineY = startLineY + linesInWidget;

    if (endLineY > NUM_LINES) {
        int d = endLineY - NUM_LINES;
        endLineY = NUM_LINES;
        startLineY -= d;
        if (startLineY < 0) {
            startLineY = 0;
        }
    }

    // Only repaint if not suppressed (to prevent cascading repaints)
    if (!_suppressScrollRepaints) {
        registerRelayout();
        update();
    }
}

void MatrixWidget::paintEvent(QPaintEvent *event) {
    if (!file)
        return;

    QPainter *painter = new QPainter(this);
    QFont font = Appearance::improveFont(painter->font());
    font.setPixelSize(12);
    painter->setFont(font);
    painter->setClipping(false);

    bool totalRepaint = !pixmap;

    if (totalRepaint) {
        this->pianoKeys.clear();
        // 1.6.1 (upstream 8997ad7): allocate the back-buffer at the device
        // pixel ratio so the cached pixmap matches the actual screen pixel
        // grid at fractional scaling (125% / 150%). Without setDevicePixelRatio
        // the pixmap was upscaled by Qt at paint time, blurring everything.
        qreal dpr = devicePixelRatioF();
        pixmap = new QPixmap(size() * dpr);
        pixmap->setDevicePixelRatio(dpr);
        pixmap->fill(_cachedBackgroundColor);
        QPainter *pixpainter = new QPainter(pixmap);

        // Apply cached user-configurable performance settings
        pixpainter->setRenderHint(QPainter::Antialiasing, _antialiasing);
        pixpainter->setRenderHint(QPainter::SmoothPixmapTransform, _smoothPixmapTransform);

        // background shade
        pixpainter->fillRect(0, 0, width(), height(), _cachedBackgroundColor);

        QFont f = Appearance::improveFont(pixpainter->font());
        f.setPixelSize(12);
        pixpainter->setFont(f);
        pixpainter->setClipping(false);

        for (int i = 0; i < objects->length(); i++) {
            objects->at(i)->setShown(false);
            OnEvent *onev = dynamic_cast<OnEvent *>(objects->at(i));
            if (onev && onev->offEvent()) {
                onev->offEvent()->setShown(false);
            }
        }
        objects->clear();
        velocityObjects->clear();
        currentTempoEvents->clear();
        currentTimeSignatureEvents->clear();
        currentDivs.clear();

        startTick = file->tick(startTimeX, endTimeX, &currentTempoEvents,
                               &endTick, &msOfFirstEventInList);

        // A degenerate time range (e.g. a freshly-created side-by-side view
        // before the splitter has given it a real width) can yield no tempo
        // events; at(0) on the empty list would be an out-of-bounds crash.
        // Bail gracefully - a valid resize triggers a correct repaint.
        if (currentTempoEvents->isEmpty()) {
            delete pixpainter;
            delete painter;
            return;
        }

        TempoChangeEvent *ev = dynamic_cast<TempoChangeEvent *>(
            currentTempoEvents->at(0));
        if (!ev) {
            pixpainter->fillRect(0, 0, width(), height(), _cachedErrorColor);
            delete pixpainter;
            delete painter;
            return;
        }
        int numLines = endLineY - startLineY;
        if (numLines == 0) {
            delete pixpainter;
            delete painter;
            return;
        }

        // fill background of the line descriptions
        pixpainter->fillRect(PianoArea, _cachedSystemWindowColor);

        // fill the pianos background
        int pianoKeys = numLines;
        if (endLineY > 127) {
            pianoKeys -= (endLineY - 127);
        }
        if (pianoKeys > 0) {
            pixpainter->fillRect(0, timeHeight, lineNameWidth - 10,
                                 pianoKeys * lineHeight(), _cachedPianoWhiteKeyColor);
        }

        // draw background of lines, pianokeys and linenames. when i increase ,the tune decrease.
        // Use cached appearance values to avoid expensive calls during paint

        for (int i = startLineY; i <= endLineY; i++) {
            int startLine = yPosOfLine(i);
            QColor c;
            if (i <= 127) {
                bool isHighlighted = false;
                bool isRangeLine = false;

                // Check for C3/C6 range lines if enabled
                if (_cachedShowRangeLines) {
                    // C3 = MIDI note 48, C6 = MIDI note 84
                    // Matrix widget uses inverted indexing (127-i), so:
                    // For C3: 127-48 = 79
                    // For C6: 127-84 = 43
                    if (i == 79 || i == 43) {
                        // C3 or C6 lines
                        isRangeLine = true;
                    }
                }
                switch (_cachedStripStyle) {
                    case Appearance::onOctave:
                        // MIDI note 0 = C, so we want (127-i) % 12 == 0 for C notes
                        // Since i is inverted (127-i gives actual MIDI note), we need:
                        isHighlighted = ((127 - static_cast<unsigned int>(i)) % 12) == 0;
                        // Highlight C notes (octave boundaries)
                        break;
                    case Appearance::onSharp:
                        isHighlighted = !((1 << (static_cast<unsigned int>(i) % 12)) & sharp_strip_mask);
                        break;
                    case Appearance::onEven:
                        isHighlighted = (static_cast<unsigned int>(i) % 2);
                        break;
                }

                if (isRangeLine) {
                    c = _cachedRangeLineColor; // Range line color (C3/C6)
                } else if (isHighlighted) {
                    c = _cachedStripHighlightColor;
                } else {
                    c = _cachedStripNormalColor;
                }
            } else {
                // Program events section (lines >127) - use different colors than strips
                if (i % 2 == 1) {
                    c = _cachedProgramEventHighlightColor;
                } else {
                    c = _cachedProgramEventNormalColor;
                }
            }
            pixpainter->fillRect(lineNameWidth, startLine, width(),
                                 startLine + lineHeight(), c);
        }

        // paint measures and timeline background
        pixpainter->fillRect(0, 0, width(), timeHeight, _cachedSystemWindowColor);

        // Draw subtle separator between marker bar and timeline
        if (markerBarHeight > 0) {
            pixpainter->setPen(_cachedDarkGrayColor);
            pixpainter->drawLine(lineNameWidth, markerBarHeight, width(), markerBarHeight);
        }

        pixpainter->setClipping(true);
        pixpainter->setClipRect(lineNameWidth, 0, width() - lineNameWidth - 2,
                                height());

        pixpainter->setPen(_cachedDarkGrayColor);
        // For the brand theme, fill the timeline strip with the brand bg
        // instead of the (light grey) piano white-key colour so the top bar
        // stays in the navy palette.
        if (Appearance::theme() == Appearance::ThemeBrand) {
            pixpainter->setBrush(_cachedSystemWindowColor);
        } else {
            pixpainter->setBrush(_cachedPianoWhiteKeyColor);
        }
        pixpainter->drawRect(lineNameWidth, 2, width() - lineNameWidth - 1, timeHeight - 2);
        pixpainter->setPen(_cachedForegroundColor);

        pixpainter->fillRect(0, timeHeight - 3, width(), 3, _cachedSystemWindowColor);

        // paint time text in ms
        int numbers = (width() - lineNameWidth) / 80;
        if (numbers > 0) {
            int step = (endTimeX - startTimeX) / numbers;
            int realstep = 1;
            int nextfak = 2;
            int tenfak = 1;
            while (realstep <= step) {
                realstep = nextfak * tenfak;
                if (nextfak == 1) {
                    nextfak++;
                    continue;
                }
                if (nextfak == 2) {
                    nextfak = 5;
                    continue;
                }
                if (nextfak == 5) {
                    nextfak = 1;
                    tenfak *= 10;
                }
            }
            int startNumber = ((startTimeX) / realstep);
            startNumber *= realstep;
            if (startNumber < startTimeX) {
                startNumber += realstep;
            }
            if (Appearance::theme() == Appearance::ThemeBrand) {
                pixpainter->setPen(QColor(0xEA, 0xF3, 0xFF)); // brand --text for high contrast
            } else if (_cachedShouldUseDarkMode) {
                pixpainter->setPen(QColor(200, 200, 200)); // Light gray for dark mode
            } else {
                pixpainter->setPen(Qt::gray); // Original color for light mode
            }
            while (startNumber < endTimeX) {
                int pos = xPosOfMs(startNumber);
                QString text = "";
                int hours = startNumber / (60000 * 60);
                int remaining = startNumber - (60000 * 60) * hours;
                int minutes = remaining / (60000);
                remaining = remaining - minutes * 60000;
                int seconds = remaining / 1000;
                int ms = remaining - 1000 * seconds;

                text += QString::number(hours) + ":";
                text += QString("%1:").arg(minutes, 2, 10, QChar('0'));
                text += QString("%1").arg(seconds, 2, 10, QChar('0'));
                text += QString(".%1").arg(ms / 10, 2, 10, QChar('0'));
                int textlength = QFontMetrics(pixpainter->font()).horizontalAdvance(text);
                if (startNumber > 0) {
                    pixpainter->drawText(pos - textlength / 2, timeHeight / 2 - 6, text);
                }
                pixpainter->drawLine(pos, timeHeight / 2 - 1, pos, timeHeight);
                startNumber += realstep;
            }
        }

        // draw measures foreground and text
        int measure = file->measure(startTick, endTick, &currentTimeSignatureEvents);

        TimeSignatureEvent *currentEvent = currentTimeSignatureEvents->at(0);
        int i = 0;
        if (!currentEvent) {
            return;
        }
        int tick = currentEvent->midiTime();
        // Guarantee loop progress: ticksPerMeasure() truncates to 0 for a
        // degenerate time signature (a file whose FF 58 denominator outweighs
        // the numerator * PPQ product), which would spin these loops forever
        // inside paintEvent. Same floor as the division raster below.
        int ticksPerMeasure = qMax(1, currentEvent->ticksPerMeasure());
        while (tick + ticksPerMeasure <= startTick) {
            tick += ticksPerMeasure;
        }
        // Measure thinning reference (see below): pixels per millisecond
        // without rounding, and the room a three-digit number needs.
        const QFontMetrics measureFm(pixpainter->font());
        const int numberRoom = measureFm.horizontalAdvance(QStringLiteral("888")) + 8;
        const double pxPerMs = double(width() - lineNameWidth) / double(qMax(1, endTimeX - startTimeX));
        while (tick < endTick) {
            TimeSignatureEvent *measureEvent = currentTimeSignatureEvents->at(i);
            int xfrom = xPosOfMs(msOfTick(tick));
            currentDivs.append(QPair<int, int>(xfrom, tick));
            measure++;
            int measureStartTick = tick;
            const int nominalTicks = ticksPerMeasure; // before a meter change cuts it short
            tick += ticksPerMeasure;
            if (i < currentTimeSignatureEvents->length() - 1) {
                if (currentTimeSignatureEvents->at(i + 1)->midiTime() <= tick) {
                    currentEvent = currentTimeSignatureEvents->at(i + 1);
                    tick = currentEvent->midiTime();
                    i++;
                    ticksPerMeasure = qMax(1, currentEvent->ticksPerMeasure());
                }
            }
            int xto = xPosOfMs(msOfTick(tick));
            // Zoomed far out a measure is only a few pixels wide and the bar,
            // the number, the line and the division raster merge into a grey
            // wash. When a three-digit number no longer fits a measure, the
            // number goes on every n-th measure only (n a power of two),
            // left-aligned at its line; the bars are left out (they would
            // paint over it), and the lines of the other measures stay below
            // the ruler - or, under 4 px, away. The step is decided on the
            // unrounded width of a full measure of this meter and that fixed
            // room, so measures of 13 and 14 px, numbers of one to three digits
            // and a measure cut short by a meter change get the same step.
            // No division raster closer than 6 px (the snap points stay).
            const int measureWidth = xto - xfrom;
            const double measurePx =
                (msOfTick(measureStartTick + nominalTicks) - msOfTick(measureStartTick)) * pxPerMs;
            QString text = tr("Measure %1").arg(measure - 1);
            const QFontMetrics &fm = measureFm;
            int textlength = fm.horizontalAdvance(text);
            if (textlength + 4 > measureWidth) {
                text = QString::number(measure - 1);
                textlength = fm.horizontalAdvance(text);
            }
            int labelEvery = 1;
            if (measurePx < numberRoom) {
                labelEvery = 2;
                while (labelEvery * qMax(1.0, measurePx) < numberRoom && labelEvery < 4096) {
                    labelEvery *= 2;
                }
            }
            const bool labelled = labelEvery == 1 || ((measure - 2) % labelEvery) == 0; // 1, 1+n ...
            if (labelEvery == 1 && measureWidth > 6) {
                pixpainter->setBrush(_cachedMeasureBarColor);
                pixpainter->setPen(Qt::NoPen);
                pixpainter->drawRoundedRect(xfrom + 2, timeHeight / 2 + 4, measureWidth - 4, timeHeight / 2 - 10, 5, 5);
            }
            if (tick > startTick) {
                pixpainter->setPen(_cachedMeasureLineColor);
                if (labelled) {
                    pixpainter->drawLine(xfrom, timeHeight / 2, xfrom, height());
                } else if (measureWidth >= 4) {
                    pixpainter->drawLine(xfrom, timeHeight, xfrom, height());
                }

                // Align text to pixel boundaries for sharper rendering
                int pos = labelEvery > 1 ? xfrom + textlength / 2 + 3 : (xfrom + xto) / 2;
                int textX = static_cast<int>(std::round(pos - textlength / 2.0));
                // Use constant Y so measure numbers don't shift when marker bar appears
                int textY = 41;

                if (labelled) {
                    pixpainter->setPen(_cachedMeasureTextColor);
                    pixpainter->drawText(textX, textY, text);
                }

                if (_div >= 0 || _div <= -100) {
                    int ticksPerDiv;

                    if (_div >= 0) {
                        // Regular divisions: _div=0 (whole), _div=1 (half), _div=2 (quarter), etc.
                        // Formula: 4 / 2^_div quarters per division
                        double metronomeDiv = 4 / std::pow(2.0, _div);
                        ticksPerDiv = metronomeDiv * file->ticksPerQuarter();
                    } else if (_div <= -100) {
                        // Extended subdivision system:
                        // -100 to -199: Triplets (÷3)
                        // -200 to -299: Quintuplets (÷5)
                        // -300 to -399: Sextuplets (÷6)
                        // -400 to -499: Septuplets (÷7)
                        // -500 to -599: Dotted notes (×1.5)
                        // -600 to -699: Double dotted notes (×1.75)

                        int subdivisionType = (-_div) / 100; // 1=triplets, 2=quintuplets, etc.
                        int baseDivision = (-_div) % 100; // Extract base division

                        double baseDiv = 4 / std::pow(2.0, baseDivision);

                        if (subdivisionType == 1) {
                            // Triplets: divide by 3
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) / 3;
                        } else if (subdivisionType == 2) {
                            // Quintuplets: divide by 5
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) / 5;
                        } else if (subdivisionType == 3) {
                            // Sextuplets: divide by 6
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) / 6;
                        } else if (subdivisionType == 4) {
                            // Septuplets: divide by 7
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) / 7;
                        } else if (subdivisionType == 5) {
                            // Dotted notes: multiply by 1.5
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) * 1.5;
                        } else if (subdivisionType == 6) {
                            // Double dotted notes: multiply by 1.75
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) * 1.75;
                        } else {
                            // Fallback to triplets for unknown types
                            ticksPerDiv = (baseDiv * file->ticksPerQuarter()) / 3;
                        }
                    }

                    // Guarantee loop progress: integer division above can
                    // truncate the per-division step to 0 on low-PPQ files with
                    // dense tuplet rasters, which would hang the paint loop.
                    if (ticksPerDiv < 1) ticksPerDiv = 1;
                    int startTickDiv = ticksPerDiv;
                    const bool drawDivs =
                        xPosOfMs(msOfTick(measureStartTick + ticksPerDiv)) - xfrom >= 6;
                    QPen oldPen = pixpainter->pen();
                    QPen dashPen = QPen(_cachedTimelineGridColor, 1, Qt::DashLine);
                    pixpainter->setPen(dashPen);
                    while (startTickDiv < measureEvent->ticksPerMeasure()) {
                        int divTick = startTickDiv + measureStartTick;
                        int xDiv = xPosOfMs(msOfTick(divTick));
                        currentDivs.append(QPair<int, int>(xDiv, divTick));
                        if (drawDivs) {
                            pixpainter->drawLine(xDiv, timeHeight, xDiv, height());
                        }
                        startTickDiv += ticksPerDiv;
                    }
                    pixpainter->setPen(oldPen);
                }
            }
        }

        // line between time texts and matrixarea
        pixpainter->setPen(_cachedBorderColor);
        // Horizontal line between headers and matrix area
        pixpainter->drawLine(0, timeHeight, width(), timeHeight);

        // Full-height vertical divider between headers and play area
        pixpainter->drawLine(lineNameWidth, 0, lineNameWidth, height());

        pixpainter->setPen(_cachedForegroundColor);

        // paint the events
        pixpainter->setClipping(true);
        pixpainter->setClipRect(lineNameWidth, timeHeight, width() - lineNameWidth,
                                height() - timeHeight);

        for (int i = 0; i < 19; i++) {
            paintChannel(pixpainter, i);
        }

        pixpainter->setClipping(false);

        delete pixpainter;
    }

    painter->drawPixmap(0, 0, *pixmap);

    painter->setRenderHint(QPainter::Antialiasing);
    // Collect the selected lines ONCE per paint: paintPianoKey used to scan the
    // whole selection for every visible key, so a large selection cost
    // O(visible lines x selection) on every repaint (mouse move / playback tick).
    QSet<int> selectedLines;
    if (Selection *fileSel = Selection::forFile(file)) {
        foreach(MidiEvent *selEvent, fileSel->selectedEvents()) {
            selectedLines.insert(selEvent->line());
        }
    }
    // draw the piano / linenames
    for (int i = startLineY; i <= endLineY; i++) {
        int startLine = yPosOfLine(i);
        if (i >= 0 && i <= 127) {
            paintPianoKey(painter, 127 - i, 0, startLine,
                          lineNameWidth, lineHeight(), selectedLines);
        } else {
            QString text = "";
            switch (i) {
                case MidiEvent::CONTROLLER_LINE: {
                    text = tr("Control Change");
                    break;
                }
                case MidiEvent::TEMPO_CHANGE_EVENT_LINE: {
                    text = tr("Tempo Change");
                    break;
                }
                case MidiEvent::TIME_SIGNATURE_EVENT_LINE: {
                    text = tr("Time Signature");
                    break;
                }
                case MidiEvent::KEY_SIGNATURE_EVENT_LINE: {
                    text = tr("Key Signature");
                    break;
                }
                case MidiEvent::PROG_CHANGE_LINE: {
                    text = tr("Program Change");
                    break;
                }
                case MidiEvent::KEY_PRESSURE_LINE: {
                    text = tr("Key Pressure");
                    break;
                }
                case MidiEvent::CHANNEL_PRESSURE_LINE: {
                    text = tr("Channel Pressure");
                    break;
                }
                case MidiEvent::TEXT_EVENT_LINE: {
                    text = tr("Text");
                    break;
                }
                case MidiEvent::PITCH_BEND_LINE: {
                    text = tr("Pitch Bend");
                    break;
                }
                case MidiEvent::SYSEX_LINE: {
                    text = tr("System Exclusive");
                    break;
                }
                case MidiEvent::UNKNOWN_LINE: {
                    text = tr("(Unknown)");
                    break;
                }
            }

            if (text != "") {
                if (_cachedShouldUseDarkMode) {
                    painter->setPen(QColor(200, 200, 200)); // Light gray for dark mode
                } else {
                    painter->setPen(_cachedDarkGrayColor); // Use dark gray for better contrast in light mode
                }
                QFont font = Appearance::improveFont(painter->font());
                font.setPixelSize(10);
                painter->setFont(font);
                int textlength = QFontMetrics(font).horizontalAdvance(text);
                painter->drawText(lineNameWidth - 15 - textlength, startLine + lineHeight(), text);
            }
        }
    }

    // Phase 28: the active tool belongs to the FOCUSED view only. The tool
    // resolves event positions through EditorTool::matrixWidget (the focused
    // pane), so a non-focused pane drawing the overlay would paint the focused
    // doc's selection rects at the focused view's coords -> a ghost selection.
    // Only the pane that is the current tool target draws the overlay (this also
    // covers the old read-only _editingLocked compare view).
    if (Tool::currentTool() && !_editingLocked && EditorTool::currentMatrixWidget() == this) {
        painter->setClipping(true);
        painter->setClipRect(ToolArea);
        Tool::currentTool()->draw(painter);
        painter->setClipping(false);
    }

    // Paint timeline markers (CC/PC/Text) before cursor
    paintTimelineMarkers(painter);
    paintMarkerBar(painter);

    // Phase 32.2: FFXIV voice-load overlay (yellow/red tint over note area)
    paintVoiceLoadOverlay(painter);

    if (enabled && mouseInRect(TimeLineArea)) {
        painter->setPen(_cachedPlaybackCursorColor);
        painter->drawLine(mouseX, 0, mouseX, height());
        painter->setPen(_cachedForegroundColor);
    }

    if (documentPlaying()) {
        painter->setPen(_cachedPlaybackCursorColor);
        int x = xPosOfMs(playbackTimeMs());
        if (x >= lineNameWidth) {
            painter->drawLine(x, 0, x, height());
        }
        painter->setPen(_cachedForegroundColor);
    }

    // paint the cursorTick of file
    if (midiFile()->cursorTick() >= startTick && midiFile()->cursorTick() <= endTick) {
        painter->setPen(Qt::darkGray); // Original color for both modes
        int x = xPosOfMs(msOfTick(midiFile()->cursorTick()));
        painter->drawLine(x, 0, x, height());
        QPointF points[3] = {
            QPointF(x - 8, timeHeight / 2 + 2),
            QPointF(x + 8, timeHeight / 2 + 2),
            QPointF(x, timeHeight - 2),
        };

        painter->setBrush(QBrush(_cachedCursorTriangleColor, Qt::SolidPattern));

        painter->drawPolygon(points, 3);
        painter->setPen(Qt::gray); // Original color for both modes
    }

    // paint the pauseTick of file if >= 0
    if (!MidiPlayer::playsDocument() && midiFile()->pauseTick() >= startTick && midiFile()->pauseTick() <= endTick) {
        int x = xPosOfMs(msOfTick(midiFile()->pauseTick()));

        QPointF points[3] = {
            QPointF(x - 8, timeHeight / 2 + 2),
            QPointF(x + 8, timeHeight / 2 + 2),
            QPointF(x, timeHeight - 2),
        };

        painter->setBrush(QBrush(Appearance::grayColor(), Qt::SolidPattern));

        painter->drawPolygon(points, 3);
    }

    /* border removed — cleaner without bottom/right edge lines */

    // if the recorder is recording, show red circle
    if (MidiInput::recording()) {
        painter->setBrush(_cachedRecordingIndicatorColor);
        painter->drawEllipse(width() - 20, timeHeight + 5, 15, 15);
    }
    delete painter;

    // if MouseRelease was not used, delete it
    mouseReleased = false;

    if (totalRepaint) {
        emit objectListChanged();
    }
}

void MatrixWidget::paintChannel(QPainter *painter, int channel) {
    // File-scoped visibility: this widget may render a non-active document
    // (split view), whose visibility state differs from the active one.
    if (!ChannelVisibilityManager::instance().isChannelVisible(channel, file)) {
        return;
    }
    QColor cC = *file->channel(channel)->color();

    // PERFORMANCE: Cache selected events to avoid expensive lookups during this channel's painting.
    // Use THIS widget's own file's selection (not the global active one) so a
    // side-by-side pane doesn't draw the focused document's selection as a ghost.
    QSet<MidiEvent*> cachedSelection;
    Selection *fileSelection = Selection::forFile(file);
    if (fileSelection) {
        for (MidiEvent* event : fileSelection->selectedEvents()) {
            cachedSelection.insert(event);
        }
    }

    // filter events
    QMultiMap<int, MidiEvent *> *map = file->channelEvents(channel);

    // PERFORMANCE: Create local QSets for fast lookups during this paint cycle
    // These are rebuilt each time so they can't get out of sync
    QSet<MidiEvent*> localObjectsSet;
    QSet<MidiEvent*> localVelocityObjectsSet;

    // PERFORMANCE: Use const iterator for faster iteration
    // Note: Spatial culling disabled to avoid missing notes that extend into viewport
    // The color caching optimization provides the main performance benefit
    QMultiMap<int, MidiEvent *>::const_iterator it = map->constBegin();
    QMultiMap<int, MidiEvent *>::const_iterator end = map->constEnd();

    for (; it != end; ++it) {
        MidiEvent *currentEvent = it.value();

        // Fast early rejection: check line visibility first (cheapest test)
        int line = currentEvent->line();
        if (line < startLineY || line > endLineY) {
            // The rows below the notes (controllers, pitch bend, pressure,
            // tempo, ...) are usually scrolled out of view, but the controller
            // lane under the piano roll reads their values from velocityObjects
            // for the whole visible time range - it stayed flat (and drawing in
            // it doubled the events it could not see) unless that row was on
            // screen. Velocities stay limited to the notes on screen.
            if (line >= MidiEvent::TEMPO_CHANGE_EVENT_LINE && !currentEvent->track()->hidden()) {
                const int tick = currentEvent->midiTime();
                if (tick >= startTick && tick <= endTick
                    && !localVelocityObjectsSet.contains(currentEvent)) {
                    currentEvent->setX(xPosOfMs(msOfTick(tick)));
                    velocityObjects->prepend(currentEvent);
                    localVelocityObjectsSet.insert(currentEvent);
                }
            }
            continue;
        }

        // Only do full eventInWidget check if line is visible
        if (!eventInWidget(currentEvent)) {
            continue;
        }

        // insert all Events in objects, set their coordinates
        // Only onEvents are inserted. When there is an On
        // and an OffEvent, the OnEvent will hold the coordinates
        // (line already declared above for early rejection check)

        // Cache dynamic_cast results to avoid repeated calls
        OffEvent *offEvent = dynamic_cast<OffEvent *>(currentEvent);
        OnEvent *onEvent = dynamic_cast<OnEvent *>(currentEvent);

        MidiEvent *event = currentEvent; // The event we'll process (may be reassigned to onEvent)

        // PERFORMANCE: Cache coordinate calculations (VTune shows GraphicObject::y taking 0.173s)
        int x, width;
        int y = yPosOfLine(line);
        int height = lineHeight();

        if (onEvent || offEvent) {
            if (onEvent) {
                offEvent = onEvent->offEvent();
            } else if (offEvent) {
                onEvent = dynamic_cast<OnEvent *>(offEvent->onEvent());
            }

            // Calculate raw coordinates
            int rawX = xPosOfMs(msOfTick(onEvent->midiTime()));
            int rawEndX = xPosOfMs(msOfTick(offEvent->midiTime()));

            // Clamp coordinates to viewport for partially visible notes
            x = qMax(rawX, lineNameWidth); // Don't start before the piano area
            int endX = qMin(rawEndX, this->width()); // Don't extend beyond widget width
            width = qMax(endX - x, 1); // Ensure minimum width of 1 pixel

            event = onEvent;
            if (localObjectsSet.contains(event)) {
                continue;
            }
        } else {
            width = PIXEL_PER_EVENT;
            x = xPosOfMs(msOfTick(currentEvent->midiTime()));
        }

        event->setX(x);
        event->setY(y);
        event->setWidth(width);
        event->setHeight(height);

        if (!(event->track()->hidden())) {
            // Get event color - either by channel or by track
            QColor eventColor = cC; // Use channel color by default
            if (!_colorsByChannels) {
                // Use track color - the Appearance class now handles performance optimization
                eventColor = *event->track()->color();
            }
            event->draw(painter, eventColor);

#ifdef MIDIEDITOR_COLLAB_ENABLED
            // Phase 9.1e+: events that came in via a PR merge get an
            // orange overlay border so the user can spot at a glance
            // what was contributed by a peer in this session. The
            // tag is session-only — it goes away on file load/unload
            // (the permanent record lives in the Collaboration tab).
            if (CollabService::instance()->hasAnyEventAuthors() &&
                !CollabService::instance()->eventAuthor(event).isEmpty()) {
                QPen oldPen = painter->pen();
                QPen overlayPen(QColor(0xFF, 0x90, 0x20));  // brand orange
                overlayPen.setWidth(2);
                painter->setPen(overlayPen);
                painter->setBrush(Qt::NoBrush);
                painter->drawRoundedRect(x, y, width, height, 2, 2);
                painter->setPen(oldPen);
            }
#endif

            if (cachedSelection.contains(event)) {
                painter->setPen(Qt::gray);
                painter->drawLine(lineNameWidth, y, this->width(), y);
                painter->drawLine(lineNameWidth, y + height, this->width(), y + height);
                painter->setPen(_cachedForegroundColor);
            }
            objects->prepend(event);
            localObjectsSet.insert(event);
        }

        // append event to velocityObjects if its not a offEvent and if it
        // is in the x-Area
        MidiEvent *originalEvent = (onEvent || offEvent) ? currentEvent : event;
        if (!(originalEvent->track()->hidden())) {
            OffEvent *velocityOffEvent = dynamic_cast<OffEvent *>(originalEvent);
            if (!velocityOffEvent && originalEvent->midiTime() >= startTick && originalEvent->midiTime() <= endTick && !
                localVelocityObjectsSet.contains(originalEvent)) {
                originalEvent->setX(xPosOfMs(msOfTick(originalEvent->midiTime())));
                velocityObjects->prepend(originalEvent);
                localVelocityObjectsSet.insert(originalEvent);
            }
        }
    }
}

void MatrixWidget::paintTimelineMarkers(QPainter *painter) {
    if (!file) return;
    if (!_cachedShowPCMarkers && !_cachedShowCCMarkers && !_cachedShowTextMarkers) return;

    int rulerHeight = timeHeight - markerBarHeight;

    painter->save();
    painter->setClipping(true);
    painter->setClipRect(lineNameWidth, rulerHeight, width() - lineNameWidth, height() - rulerHeight);

    // Collect marker ticks with their colors
    QMap<int, QColor> markerTickColors;

    for (int ch = 0; ch < 17; ch++) {
        if (ch < 16 && !ChannelVisibilityManager::instance().isChannelVisible(ch, file)) continue;

        QMultiMap<int, MidiEvent *> *map = file->channelEvents(ch);
        if (!map) continue;

        auto itStart = map->lowerBound(startTick);
        auto itEnd = map->upperBound(endTick);

        for (auto it = itStart; it != itEnd; ++it) {
            MidiEvent *ev = it.value();
            if (!ev) continue;

            bool match = false;
            if (_cachedShowPCMarkers && dynamic_cast<ProgChangeEvent *>(ev)) match = true;
            if (!match && _cachedShowCCMarkers && dynamic_cast<ControlChangeEvent *>(ev)) match = true;
            if (!match && _cachedShowTextMarkers && dynamic_cast<TextEvent *>(ev)) match = true;
            if (!match) continue;

            QColor color;
            if (_cachedMarkerColorMode == Appearance::ColorByTrack) {
                color = ev->track() ? *Appearance::trackColor(ev->track()->number()) : _cachedForegroundColor;
            } else {
                color = *Appearance::channelColor(ev->channel());
            }
            markerTickColors.insert(it.key(), color);
        }
    }

    // Draw dashed vertical lines through the timeline and note area
    QPen dashPen;
    dashPen.setStyle(Qt::DashLine);
    dashPen.setWidth(1);

    for (auto it = markerTickColors.constBegin(); it != markerTickColors.constEnd(); ++it) {
        int x = xPosOfMs(msOfTick(it.key()));
        if (x < lineNameWidth || x > width()) continue;

        QColor lineColor = it.value();
        lineColor.setAlpha(100);
        dashPen.setColor(lineColor);
        painter->setPen(dashPen);
        painter->drawLine(x, rulerHeight, x, height());
    }

    painter->setClipping(false);
    painter->restore();
}

void MatrixWidget::paintMarkerBar(QPainter *painter) {
    if (!file || markerBarHeight <= 0) return;
    if (!_cachedShowPCMarkers && !_cachedShowCCMarkers && !_cachedShowTextMarkers) return;    int rulerHeight = timeHeight - markerBarHeight;

    painter->save();
    painter->setClipping(true);
    painter->setClipRect(lineNameWidth, rulerHeight, width() - lineNameWidth, markerBarHeight);

    // Collect marker events grouped by tick
    QMap<int, QList<QPair<QString, QColor>>> markersByTick;

    for (int ch = 0; ch < 17; ch++) {
        if (ch < 16 && !ChannelVisibilityManager::instance().isChannelVisible(ch, file)) continue;

        QMultiMap<int, MidiEvent *> *map = file->channelEvents(ch);
        if (!map) continue;

        auto itStart = map->lowerBound(startTick);
        auto itEnd = map->upperBound(endTick);

        for (auto it = itStart; it != itEnd; ++it) {
            MidiEvent *ev = it.value();
            if (!ev) continue;

            QString label;
            if (_cachedShowPCMarkers) {
                ProgChangeEvent *pc = dynamic_cast<ProgChangeEvent *>(ev);
                if (pc) {
                    label = QString("PC%1").arg(pc->program());
                }
            }
            if (label.isEmpty() && _cachedShowCCMarkers) {
                ControlChangeEvent *cc = dynamic_cast<ControlChangeEvent *>(ev);
                if (cc) {
                    label = QString("CC%1").arg(cc->control());
                }
            }
            if (label.isEmpty() && _cachedShowTextMarkers) {
                TextEvent *te = dynamic_cast<TextEvent *>(ev);
                if (te) {
                    QString txt = te->text();
                    if (txt.length() > 12) txt = txt.left(10) + "..";
                    label = txt.isEmpty() ? "M" : txt;
                }
            }
            if (label.isEmpty()) continue;

            QColor color;
            if (_cachedMarkerColorMode == Appearance::ColorByTrack) {
                color = ev->track() ? *Appearance::trackColor(ev->track()->number()) : _cachedForegroundColor;
            } else {
                color = *Appearance::channelColor(ev->channel());
            }
            markersByTick[it.key()].append(qMakePair(label, color));
        }
    }

    // Draw label badges in the marker bar
    QFont markerFont = painter->font();
    markerFont.setPointSize(7);
    QFontMetrics fm(markerFont);
    painter->setFont(markerFont);

    for (auto it = markersByTick.constBegin(); it != markersByTick.constEnd(); ++it) {
        int x = xPosOfMs(msOfTick(it.key()));
        if (x < lineNameWidth || x > width()) continue;

        const auto &entries = it.value();
        int labelX = x + 2;
        for (const auto &entry : entries) {
            QColor bgColor = entry.second;
            bgColor.setAlpha(210);
            int tw = fm.horizontalAdvance(entry.first);
            int pad = 2;
            QRect bgRect(labelX, rulerHeight + 1, tw + pad * 2, markerBarHeight - 2);

            painter->setPen(Qt::NoPen);
            painter->setBrush(bgColor);
            painter->drawRoundedRect(bgRect, 2, 2);

            painter->setPen(bgColor.lightness() > 128 ? Qt::black : Qt::white);
            painter->drawText(bgRect, Qt::AlignCenter, entry.first);

            labelX += tw + pad * 2 + 2;
            if (labelX > width() - 10) break;
        }
    }

    painter->setClipping(false);
    painter->restore();
}

// Phase 32.2: FFXIV voice-load overlay.
//
// Tints the note area with a translucent yellow/red bar over any tick range
// where the simultaneous voice count crosses the FFXIV soft / hard limits,
// and a thin red vertical hatch over note-rate hotspots (per-channel
// > 14 NoteOns / 250 ms).
//
// Cheap path: bails immediately when disabled, no analyser query.
// Hot path: O(samples in viewport) — voiceSamples is sparse (one entry per
// tick where the count actually changes), so a typical 4-bar viewport on a
// dense FFXIV arrangement is in the low hundreds at most.
void MatrixWidget::paintVoiceLoadOverlay(QPainter *painter) {
    if (!file || !_cachedShowVoiceLoad) return;

    FfxivVoiceAnalyzer *an = FfxivVoiceAnalyzer::instance();
    if (!an->isEnabled()) return;

    FfxivVoiceAnalyzer::Result res = an->resultFor(file);
    if (!res.valid) return;

    // Thresholds (mirror FFXIV game ceilings).
    constexpr int kSoftWarn = 13;  // yellow at 13..16
    const int kHard = FfxivVoiceAnalyzer::kVoiceCeiling; // red above

    QColor yellow(255, 200, 40, 55);
    QColor red(255, 60, 60, 90);

    int areaTop = static_cast<int>(ToolArea.top());
    int areaBottom = static_cast<int>(ToolArea.bottom());
    int areaH = areaBottom - areaTop;
    if (areaH <= 0) return;

    painter->save();
    painter->setClipping(true);
    painter->setClipRect(ToolArea);
    painter->setPen(Qt::NoPen);

    // Walk the sparse voice samples; each segment [s[i].tick, s[i+1].tick)
    // has constant voiceCount == s[i].voiceCount.
    const auto &samples = res.voiceSamples;
    int n = samples.size();
    int viewEnd = endTick;
    for (int i = 0; i + 1 < n; ++i) {
        int v = samples[i].voiceCount;
        if (v < kSoftWarn) continue;

        int t0 = samples[i].tick;
        int t1 = samples[i + 1].tick;
        if (t1 <= startTick) continue;
        if (t0 >= viewEnd) break;

        int x0 = xPosOfMs(msOfTick(qMax(t0, startTick)));
        int x1 = xPosOfMs(msOfTick(qMin(t1, viewEnd)));
        if (x1 <= x0) continue;
        if (x0 < lineNameWidth) x0 = lineNameWidth;
        if (x1 > width()) x1 = width();
        if (x1 <= x0) continue;

        painter->setBrush(v > kHard ? red : yellow);
        painter->drawRect(x0, areaTop, x1 - x0, areaH);
    }

    // Note-rate hotspots: thin red hatch per hotspot range.
    if (!res.rateHotspots.isEmpty()) {
        QPen hatchPen(QColor(200, 30, 30, 140));
        hatchPen.setStyle(Qt::DashLine);
        hatchPen.setWidth(1);
        painter->setPen(hatchPen);
        painter->setBrush(Qt::NoBrush);
        for (const auto &h : res.rateHotspots) {
            if (h.endTick <= startTick) continue;
            if (h.startTick >= viewEnd) continue;
            int x0 = xPosOfMs(msOfTick(qMax(h.startTick, startTick)));
            int x1 = xPosOfMs(msOfTick(qMin(h.endTick, viewEnd)));
            if (x0 < lineNameWidth) x0 = lineNameWidth;
            if (x1 > width()) x1 = width();
            // Sparse vertical lines every 6 px.
            for (int x = x0; x < x1; x += 6) {
                painter->drawLine(x, areaTop, x, areaBottom);
            }
        }
    }

    painter->setClipping(false);
    painter->restore();
}

void MatrixWidget::setShowVoiceLoadOverlay(bool on) {
    if (_cachedShowVoiceLoad == on) return;
    _cachedShowVoiceLoad = on;
    if (on && file) {
        FfxivVoiceAnalyzer::instance()->watchFile(file);
    }
    update();
}

void MatrixWidget::paintPianoKey(QPainter *painter, int number, int x, int y,
                                 int width, int height,
                                 const QSet<int> &selectedLines) {
    int borderRight = 10;
    width = width - borderRight;
    if (number >= 0 && number <= 127) {
        double scaleHeightBlack = 0.5;
        double scaleWidthBlack = 0.6;

        bool isBlack = false;
        bool blackOnTop = false;
        bool blackBeneath = false;
        QString name = "";

        switch (number % 12) {
            case 0: {
                // C
                blackOnTop = true;
                name = "";
                int i = number / 12;
                //if(i<4){
                //  name="C";{
                //      for(int j = 0; j<3-i; j++){
                //          name+="'";
                //      }
                //  }
                //} else {
                //  name = "c";
                //  for(int j = 0; j<i-4; j++){
                //      name+="'";
                //  }
                //}
                name = "C" + QString::number(i - 1);
                break;
            }
            // Cis
            case 1: {
                isBlack = true;
                break;
            }
            // D
            case 2: {
                blackOnTop = true;
                blackBeneath = true;
                break;
            }
            // Dis
            case 3: {
                isBlack = true;
                break;
            }
            // E
            case 4: {
                blackBeneath = true;
                break;
            }
            // F
            case 5: {
                blackOnTop = true;
                break;
            }
            // fis
            case 6: {
                isBlack = true;
                break;
            }
            // G
            case 7: {
                blackOnTop = true;
                blackBeneath = true;
                break;
            }
            // gis
            case 8: {
                isBlack = true;
                break;
            }
            // A
            case 9: {
                blackOnTop = true;
                blackBeneath = true;
                break;
            }
            // ais
            case 10: {
                isBlack = true;
                break;
            }
            // H
            case 11: {
                blackBeneath = true;
                break;
            }
        }

        if (127 - number == startLineY) {
            blackOnTop = false;
        }

        bool selected = mouseY >= y && mouseY <= y + height && mouseX > lineNameWidth && mouseOver;
        // The caller collected the selected lines once for this paint - a set
        // lookup here instead of a full rescan of the selection per key.
        if (!selected && selectedLines.contains(127 - number)) {
            selected = true;
        }

        QPolygon keyPolygon;

        bool inRect = false;
        if (isBlack) {
            painter->drawLine(x, y + height / 2, x + width, y + height / 2);
            y += (height - height * scaleHeightBlack) / 2;
            QRect playerRect;
            playerRect.setX(x);
            playerRect.setY(y);
            playerRect.setWidth(width * scaleWidthBlack);
            playerRect.setHeight(height * scaleHeightBlack + 0.5);
            QColor c = _cachedPianoBlackKeyColor;
            if (mouseInRect(playerRect)) {
                c = _cachedPianoBlackKeyHoverColor;
                inRect = true;
            }
            painter->fillRect(playerRect, c);

            keyPolygon.append(QPoint(x, y));
            keyPolygon.append(QPoint(x, y + height * scaleHeightBlack));
            keyPolygon.append(QPoint(x + width * scaleWidthBlack, y + height * scaleHeightBlack));
            keyPolygon.append(QPoint(x + width * scaleWidthBlack, y));
            pianoKeys.insert(number, playerRect);
        } else {
            if (!blackOnTop) {
                keyPolygon.append(QPoint(x, y));
                keyPolygon.append(QPoint(x + width, y));
            } else {
                keyPolygon.append(QPoint(x, y - height * scaleHeightBlack / 2));
                keyPolygon.append(QPoint(x + width * scaleWidthBlack, y - height * scaleHeightBlack / 2));
                keyPolygon.append(QPoint(x + width * scaleWidthBlack, y - height * scaleHeightBlack));
                keyPolygon.append(QPoint(x + width, y - height * scaleHeightBlack));
            }
            if (!blackBeneath) {
                painter->drawLine(x, y + height, x + width, y + height);
                keyPolygon.append(QPoint(x + width, y + height));
                keyPolygon.append(QPoint(x, y + height));
            } else {
                keyPolygon.append(QPoint(x + width, y + height + height * scaleHeightBlack));
                keyPolygon.append(QPoint(x + width * scaleWidthBlack, y + height + height * scaleHeightBlack));
                keyPolygon.append(QPoint(x + width * scaleWidthBlack, y + height + height * scaleHeightBlack / 2));
                keyPolygon.append(QPoint(x, y + height + height * scaleHeightBlack / 2));
            }
            inRect = mouseInRect(x, y, width, height);
            pianoKeys.insert(number, QRect(x, y, width, height));
        }

        if (isBlack) {
            if (inRect) {
                painter->setBrush(_cachedPianoBlackKeyHoverColor);
            } else if (selected) {
                painter->setBrush(_cachedPianoBlackKeySelectedColor);
            } else {
                painter->setBrush(_cachedPianoBlackKeyColor);
            }
        } else {
            if (inRect) {
                painter->setBrush(_cachedPianoWhiteKeyHoverColor);
            } else if (selected) {
                painter->setBrush(_cachedPianoWhiteKeySelectedColor);
            } else {
                painter->setBrush(_cachedPianoWhiteKeyColor);
            }
        }
        painter->setPen(_cachedDarkGrayColor);
        painter->drawPolygon(keyPolygon, Qt::OddEvenFill);

        if (name != "") {
            if (Appearance::theme() == Appearance::ThemeBrand) {
                // brand --bg (deep navy) on the bright white-blue keys -> readable
                painter->setPen(QColor(0x0B, 0x10, 0x20));
            } else {
                painter->setPen(_cachedShouldUseDarkMode ? QColor(200, 200, 200) : Qt::gray);
            }
            QFontMetrics fm(painter->font());
            int textlength = fm.horizontalAdvance(name);

            // Align text to pixel boundaries for sharper rendering
            int textX = x + width - textlength - 2;
            int textY = y + height - 1;

            painter->drawText(textX, textY, name);
            painter->setPen(_cachedForegroundColor);
        }
        if (inRect && enabled) {
            // mark the current Line
            painter->fillRect(x + width + borderRight, yPosOfLine(127 - number),
                              this->width() - x - width - borderRight, height, _cachedPianoKeyLineHighlightColor);
        }
    }
}

void MatrixWidget::setFile(MidiFile *f) {
    MidiFile *previous = file;
    // Leaving a document keeps its zoom and scroll position on it, so its tab
    // comes back where it was left instead of at the song start.
    if (previous && previous != f) {
        storeViewState(previous);
    }
    file = f;

    // Phase 28 (editor groups): setFile() is now called again every time the user
    // returns to a previously-viewed tab, so drop the previous file's
    // protocol->relayout/repaint links here - BEFORE the !file early-return, so
    // unbinding (setFile(nullptr)) also drops them. UniqueConnection below then
    // makes a repeated bind to the SAME file a no-op instead of stacking another
    // pair of connections (which would fire N redundant relayouts+repaints per edit).
    if (previous && previous != file && previous->protocol()) {
        disconnect(previous->protocol(), SIGNAL(actionFinished()), this, SLOT(registerRelayout()));
        disconnect(previous->protocol(), SIGNAL(actionFinished()), this, SLOT(update()));
    }

    // Defensive: unbinding (file == nullptr, e.g. tearing down a compare view)
    // must not dereference file->protocol() below. Just drop the binding.
    if (!file) {
        return;
    }

    connect(file->protocol(), SIGNAL(actionFinished()), this, SLOT(registerRelayout()), Qt::UniqueConnection);
    connect(file->protocol(), SIGNAL(actionFinished()), this, SLOT(update()), Qt::UniqueConnection);

    // Bound again to the document it already shows - Sync switched on, Play
    // with the other pane focused, an MCP switch_document to the current tab:
    // keep zoom and viewport. The reset below is for a DIFFERENT document;
    // running it here threw the left view back to the song start every time
    // Sync was switched on, so the place to play from had to be found again
    // (SYNC-JUMP-001, 2026-09-06). Sizes and the visible tick range are still
    // recomputed - the widget may have been resized meanwhile.
    if (previous == file) {
        calcSizes();
        startTick = file->tick(startTimeX);
        endTick = file->tick(endTimeX);
        return;
    }

    // A document this or the other view showed before (tab switch, tab moved
    // to the other editor group) returns at its own zoom and position.
    if (restoreViewState()) {
        return;
    }

    scaleX = 1;
    scaleY = 1;

    startTimeX = 0;
    // Provisional default; refined below once we know whether the file has
    // any notes and how tall the viewport currently is.
    startLineY = 40;

    calcSizes();

    // eventInWidget() below filters against the visible TICK range, which is
    // otherwise only assigned in paintEvent: before the first paint it holds
    // nothing meaningful, and on a tab switch it still holds the previously
    // shown document's range. Derive it for this file first.
    startTick = file->tick(startTimeX);
    endTick = file->tick(endTimeX);

    // scroll down to see events
    int maxNote = -1;
    for (int channel = 0; channel < 16; channel++) {
        QMultiMap<int, MidiEvent *> *map = file->channelEvents(channel);

        QMultiMap<int, MidiEvent *>::iterator it = map->lowerBound(0);
        while (it != map->end()) {
            NoteOnEvent *onev = dynamic_cast<NoteOnEvent *>(it.value());
            if (onev && eventInWidget(onev)) {
                if (onev->line() < maxNote || maxNote < 0) {
                    maxNote = onev->line();
                }
            }
            it++;
        }
    }

    if (maxNote - 5 > 0) {
        startLineY = maxNote - 5;
    } else {
        // Empty file: center the viewport on the C3..C6 range (lines 43..79
        // with line == 127 - midiNote, so midpoint == line 61) so the user
        // immediately sees the playable middle octaves and can start drawing
        // notes without scrolling.
        const int kC3C6Center = 61;
        int linesInView = endLineY - startLineY;
        if (linesInView <= 0) {
            // Fallback if calcSizes() couldn't compute a viewport yet.
            linesInView = 50;
        }
        startLineY = kC3C6Center - linesInView / 2;
        if (startLineY < 0) {
            startLineY = 0;
        }
    }

    calcSizes();
}

void MatrixWidget::calcSizes() {
    if (!file) {
        return;
    }
    int time = file->maxTime();
    int timeInWidget = ((width() - lineNameWidth) * 1000) / (PIXEL_PER_S * scaleX);

    // Timeline ruler is always 50px; marker row adds 16px when markers are visible
    int rulerHeight = 50;
    bool anyMarkers = _cachedShowPCMarkers || _cachedShowCCMarkers || _cachedShowTextMarkers;
    markerBarHeight = anyMarkers ? 16 : 0;
    timeHeight = rulerHeight + markerBarHeight;

    TimeLineArea = QRectF(lineNameWidth, 0, width() - lineNameWidth, rulerHeight);
    MarkerArea = QRectF(lineNameWidth, rulerHeight, width() - lineNameWidth, markerBarHeight);
    PianoArea = QRectF(0, timeHeight, lineNameWidth, height() - timeHeight);
    ToolArea = QRectF(lineNameWidth, timeHeight, width() - lineNameWidth,
                      height() - timeHeight);

    // Call scroll methods with suppression to prevent cascading repaints
    _suppressScrollRepaints = true;
    scrollXChanged(startTimeX);
    scrollYChanged(startLineY);
    _suppressScrollRepaints = false;

    // Trigger single repaint after all scroll updates
    registerRelayout();
    update();

    emit sizeChanged(time - timeInWidget, NUM_LINES - endLineY + startLineY, startTimeX, startLineY);
}

MidiFile *MatrixWidget::midiFile() {
    return file;
}

namespace {
// A dynamic property of the MidiFile: the view state lives and dies with the
// document and follows its tab into either editor group.
const char *const kViewStateProperty = "matrixViewState";
}

void MatrixWidget::rememberViewState() {
    storeViewState(file);
}

void MatrixWidget::applyStoredViewState() {
    if (file) {
        restoreViewState();
    }
}

QVariantMap MatrixWidget::storedViewState(MidiFile *f) {
    return f ? f->property(kViewStateProperty).toMap() : QVariantMap();
}

void MatrixWidget::setStoredViewState(MidiFile *f, const QVariantMap &state) {
    if (f) {
        f->setProperty(kViewStateProperty, state);
    }
}

void MatrixWidget::storeViewState(MidiFile *target) {
    // Before the window is shown (the session restore at startup switches
    // through every tab) the view has no real size yet: a state stored then
    // would pin that tiny viewport instead of the default the document gets
    // at the real size when its tab is first opened.
    if (!target || !window()->isVisible()) {
        return;
    }
    QVariantMap state;
    state.insert(QStringLiteral("scaleX"), scaleX);
    state.insert(QStringLiteral("scaleY"), scaleY);
    // The time AND the tick: a tempo edit made while the tab is in the
    // background (MidiPilot, MCP) must not move the music out of the view.
    state.insert(QStringLiteral("startMs"), startTimeX);
    state.insert(QStringLiteral("startTick"), target->tick(startTimeX));
    state.insert(QStringLiteral("startLine"), startLineY);
    target->setProperty(kViewStateProperty, state);
}

bool MatrixWidget::restoreViewState() {
    const QVariantMap state = file->property(kViewStateProperty).toMap();
    const double storedScaleX = state.value(QStringLiteral("scaleX")).toDouble();
    const double storedScaleY = state.value(QStringLiteral("scaleY")).toDouble();
    if (storedScaleX <= 0.0 || storedScaleY <= 0.0) {
        return false; // not shown before
    }
    scaleX = storedScaleX;
    scaleY = storedScaleY;
    // The exact time while the tempo map is unchanged (a tick converted back
    // to ms would round the view off by a pixel); after a tempo edit the tick.
    const int storedMs = state.value(QStringLiteral("startMs")).toInt();
    const int storedTick = state.value(QStringLiteral("startTick")).toInt();
    startTimeX = (file->tick(storedMs) == storedTick) ? storedMs : file->msOfTick(storedTick);
    startLineY = state.value(QStringLiteral("startLine")).toInt();
    // calcSizes() fits the position to this view's size and the song's current
    // length (both may have changed meanwhile) and hands it to the scrollbars.
    calcSizes();
    startTick = file->tick(startTimeX);
    endTick = file->tick(endTimeX);
    return true;
}

void MatrixWidget::mouseMoveEvent(QMouseEvent *event) {
    PaintWidget::mouseMoveEvent(event);

    if (!enabled) {
        return;
    }

    // Phase 9.9c §15.2 (Show Mode viewer): suppress tool-driven mouse
    // tracking while the editing pathway is locked. Painting + cursor
    // overlay still update via the PaintWidget base, so the viewer
    // sees their pointer move — they just can't drag-edit.
    if (_editingLocked) {
        return;
    }

    // Only feed the tool coordinates from the pane that is the active tool AND
    // document target (see toolTargetMatchesDocument).
    // Document playback blocks editing; a variant heard on its own does not
    // (MidiPlayer::playDetached): the user may go on working meanwhile.
    if (!MidiPlayer::playsDocument() && Tool::currentTool() && toolTargetMatchesDocument()) {
        Tool::currentTool()->move(qRound(event->position().x()), qRound(event->position().y()));
    }

    if (!MidiPlayer::playsDocument()) {
        update();
    }
}

bool MatrixWidget::event(QEvent *e) {
#ifdef MIDIEDITOR_COLLAB_ENABLED
    if (e->type() == QEvent::ToolTip && objects && CollabService::instance()->hasAnyEventAuthors()) {
        QHelpEvent *he = static_cast<QHelpEvent *>(e);
        const int hx = he->pos().x();
        const int hy = he->pos().y();
        // Iterate the rendered events and hit-test their bounding boxes.
        // objects is rendered topmost-first (prepend in paintEvent), so the
        // first hit wins.
        for (MidiEvent *ev : *objects) {
            if (!ev) continue;
            if (hx < ev->x() || hx > ev->x() + ev->width()) continue;
            if (hy < ev->y() || hy > ev->y() + ev->height()) continue;
            QString author = CollabService::instance()->eventAuthor(ev);
            if (!author.isEmpty()) {
                QToolTip::showText(he->globalPos(),
                    tr("From PR: %1").arg(author), this);
                return true;
            }
            break;  // hit-tested an event with no author tag — don't show anything
        }
        QToolTip::hideText();
    }
#endif
    return PaintWidget::event(e);
}

void MatrixWidget::resizeEvent(QResizeEvent *event) {
    Q_UNUSED(event);
    calcSizes();
}

// The time <-> pixel conversions multiply in 64 bit: zoomed out to a whole
// long song, milliseconds times pixels passes 2^31 (a 29-minute medley in a
// 2263 px wide editor stopped drawing at 15:49 - notes, measures, the lanes
// below). Every lane maps through these three, so they cover all of them.
int MatrixWidget::xPosOfMs(int ms) {
    int range = endTimeX - startTimeX;
    if (range == 0) return lineNameWidth;
    return lineNameWidth + int(qint64(ms - startTimeX) * (width() - lineNameWidth) / range);
}

int MatrixWidget::yPosOfLine(int line) {
    return timeHeight + (line - startLineY) * lineHeight();
}

double MatrixWidget::lineHeight() {
    if (endLineY - startLineY == 0)
        return 0;
    return (double) (height() - timeHeight) / (double) (endLineY - startLineY);
}

void MatrixWidget::enterEvent(QEnterEvent *event) {
    PaintWidget::enterEvent(event);
    if (Tool::currentTool()) {
        Tool::currentTool()->enter();
        if (enabled) {
            update();
        }
    }
}

void MatrixWidget::leaveEvent(QEvent *event) {
    PaintWidget::leaveEvent(event);
    if (Tool::currentTool()) {
        Tool::currentTool()->exit();
        if (enabled) {
            update();
        }
    }
}

bool MatrixWidget::toolTargetMatchesDocument() const {
    // Phase 28: a pane claims the static tool target on click, but the host may
    // REFUSE to make that pane's document active (onViewFocused returns early
    // while a live collab session runs). The tool would then resolve ticks and
    // lines through THIS viewport while writing to Tool::currentFile() - another
    // document, inside another document's Protocol, where the undo entry is
    // dropped. Input is only dispatched while both statics point here.
    return EditorTool::currentMatrixWidget() == this && file && Tool::currentFile() == file;
}

void MatrixWidget::claimAsActiveView() {
    // Phase 28: make this view the active tool/document target programmatically.
    // Used by the velocity lane (MiscWidget), which is bound to ONE pane: a click
    // there must focus that pane so selection edits land on the document the lane
    // displays, not on whichever split pane currently has focus. Mirrors the claim
    // done in focusInEvent/mousePressEvent; a no-op for a read-only compare view.
    if (_claimsToolTarget) {
        EditorTool::setMatrixWidget(this);
        emit focusReceived(this);
    }
}

void MatrixWidget::focusInEvent(QFocusEvent *event) {
    PaintWidget::focusInEvent(event);
    // Phase 28: when this view gains focus, it becomes the active tool target
    // (keyboard tools act on it) and asks the host to make its document active
    // so the sidebars / selection / transport follow. Single-view: a no-op.
    // A read-only compare view (_claimsToolTarget == false) is skipped.
    if (_claimsToolTarget) {
        EditorTool::setMatrixWidget(this);
        emit focusReceived(this);
    }
}

void MatrixWidget::mousePressEvent(QMouseEvent *event) {
    PaintWidget::mousePressEvent(event);
    // Phase 28: the view being interacted with is the active tool target, so
    // tools operate on it (not whichever view was constructed last). A no-op
    // with a single view; essential once views are shown side by side. A
    // read-only compare view (_claimsToolTarget == false) never claims it.
    // Also announce focus here (not only in focusInEvent): in OpenGL mode the
    // wrapper may keep keyboard focus, but the mouse press always reaches the
    // internal MatrixWidget, so this reliably switches the active document.
    if (_claimsToolTarget) {
        EditorTool::setMatrixWidget(this);
        emit focusReceived(this);
    }
    // Right-click without Ctrl opens context menu (handled by contextMenuEvent).
    // Only forward to tool on left-click or Ctrl+right-click.
    bool isRightClick = (event->buttons() & Qt::RightButton);
    bool ctrlHeld = (event->modifiers() & Qt::ControlModifier);

    // Track Ctrl+Right-click so contextMenuEvent can suppress the menu
    if (isRightClick && ctrlHeld) {
        _ctrlRightClickInProgress = true;
    }

    // Phase 9.9c §15.2 (Show Mode viewer): tool press is suppressed
    // while editing is locked. Piano-key preview (the else-if below)
    // still works because audio playback stays local per the design.
    // toolTargetMatchesDocument(): a pane whose document the host refused to
    // activate must not drive the tool - it would edit the OTHER document.
    if (!_editingLocked && toolTargetMatchesDocument() && !MidiPlayer::playsDocument() && Tool::currentTool()
        && mouseInRect(ToolArea) && (!isRightClick || ctrlHeld)) {
        // mouseMoveEvent feeds the tool only while this pane already IS the
        // target, so a press that follows a pointer crossing from another pane
        // (the claim above made this pane the target just now) must carry its
        // own coordinates - otherwise the tool would hit-test with the other
        // pane's last position.
        Tool::currentTool()->move(qRound(event->position().x()), qRound(event->position().y()));
        if (Tool::currentTool()->press(event->buttons() == Qt::LeftButton)) {
            if (enabled) {
                update();
            }
        }
    } else if (enabled && (!MidiPlayer::playsDocument()) && (mouseInRect(PianoArea))) {
        foreach(int key, pianoKeys.keys()) {
            bool inRect = mouseInRect(pianoKeys.value(key));
            if (inRect) {
                // play note
                playNote(key);
            }
        }
    }
}

void MatrixWidget::mouseReleaseEvent(QMouseEvent *event) {
    PaintWidget::mouseReleaseEvent(event);
    // Skip tool release for plain right-click (context menu) — only process if Ctrl held
    bool isRightRelease = (event->button() == Qt::RightButton);
    bool ctrlHeld = (event->modifiers() & Qt::ControlModifier);
    // Phase 9.9c §15.2 (Show Mode viewer): suppress tool release too.
    // The matching press was already suppressed, so the tool has no
    // pending state to release — but the conditional guards against a
    // press-while-unlocked → lock-flipped → release-while-locked race
    // (e.g. host yanks the hat mid-drag).
    if (!_editingLocked && toolTargetMatchesDocument() && !MidiPlayer::playsDocument() && Tool::currentTool()
        && mouseInRect(ToolArea) && (!isRightRelease || ctrlHeld)) {
        if (Tool::currentTool()->release()) {
            if (enabled) {
                update();
            }
        }
    } else if (Tool::currentTool() && !_editingLocked && toolTargetMatchesDocument()) {
        if (Tool::currentTool()->releaseOnly()) {
            if (enabled) {
                update();
            }
        }
    }
}

void MatrixWidget::takeKeyPressEvent(QKeyEvent *event) {
    if (Tool::currentTool()) {
        if (Tool::currentTool()->pressKey(event->key())) {
            update();
        }
    }

    pianoEmulator(event);
}

void MatrixWidget::takeKeyReleaseEvent(QKeyEvent *event) {
    if (Tool::currentTool()) {
        if (Tool::currentTool()->releaseKey(event->key())) {
            update();
        }
    }
}

void MatrixWidget::updateRenderingSettings() {
    // Update cached rendering settings from QSettings
    // This method should be called whenever rendering settings change in the settings dialog
    // to refresh the cached values and avoid expensive I/O during paint events
    _antialiasing = _settings->value("rendering/antialiasing", true).toBool();
    _smoothPixmapTransform = _settings->value("rendering/smooth_pixmap_transform", true).toBool();

    // Update cached appearance colors to avoid expensive theme checks
    updateCachedAppearanceColors();

    // Force a redraw to apply the new settings
    registerRelayout();
    update();
}

void MatrixWidget::updateCachedAppearanceColors() {
    // Cache all appearance colors and settings to avoid expensive calls during paint events
    // This should be called whenever the theme changes (light/dark mode, etc.)
    _cachedBackgroundColor = Appearance::backgroundColor();
    _cachedForegroundColor = Appearance::foregroundColor();
    _cachedBorderColor = Appearance::borderColor();
    _cachedShowRangeLines = Appearance::showRangeLines();
    _cachedStripStyle = Appearance::strip();
    _cachedStripHighlightColor = Appearance::stripHighlightColor();
    _cachedStripNormalColor = Appearance::stripNormalColor();
    _cachedRangeLineColor = Appearance::rangeLineColor();
    _cachedProgramEventHighlightColor = Appearance::programEventHighlightColor();
    _cachedProgramEventNormalColor = Appearance::programEventNormalColor();
    _cachedSystemWindowColor = Appearance::systemWindowColor();
    _cachedMeasureBarColor = Appearance::measureBarColor();
    _cachedMeasureLineColor = Appearance::measureLineColor();
    _cachedMeasureTextColor = Appearance::measureTextColor();
    _cachedTimelineGridColor = Appearance::timelineGridColor();
    _cachedDarkGrayColor = Appearance::darkGrayColor();
    _cachedGrayColor = Appearance::grayColor();
    _cachedErrorColor = Appearance::errorColor();
    _cachedPlaybackCursorColor = Appearance::playbackCursorColor();
    _cachedCursorTriangleColor = Appearance::cursorTriangleColor();
    _cachedRecordingIndicatorColor = Appearance::recordingIndicatorColor();

    // Cache piano key colors
    _cachedPianoBlackKeyColor = Appearance::pianoBlackKeyColor();
    _cachedPianoBlackKeyHoverColor = Appearance::pianoBlackKeyHoverColor();
    _cachedPianoBlackKeySelectedColor = Appearance::pianoBlackKeySelectedColor();
    _cachedPianoWhiteKeyColor = Appearance::pianoWhiteKeyColor();
    _cachedPianoWhiteKeyHoverColor = Appearance::pianoWhiteKeyHoverColor();
    _cachedPianoWhiteKeySelectedColor = Appearance::pianoWhiteKeySelectedColor();
    _cachedPianoKeyLineHighlightColor = Appearance::pianoKeyLineHighlightColor();

    // Cache theme state to avoid expensive shouldUseDarkMode() calls
    _cachedShouldUseDarkMode = Appearance::shouldUseDarkMode();

    // Cache timeline marker settings
    _cachedShowPCMarkers = Appearance::showProgramChangeMarkers();
    _cachedShowCCMarkers = Appearance::showControlChangeMarkers();
    _cachedShowTextMarkers = Appearance::showTextEventMarkers();
    _cachedMarkerColorMode = Appearance::markerColorMode();

    // Recalculate sizes in case marker bar visibility changed
    calcSizes();
}

void MatrixWidget::pianoEmulator(QKeyEvent *event) {
    if (!_isPianoEmulationEnabled) return;

    int key = event->key();

    const int C4_OFFSET = 48;

    // z, s, x, d, c, v -> C, C#, D, D#, E, F
    int keys[] = {
        90, 83, 88, 68, 67, 86, 71, 66, 72, 78, 74, 77, // C3 - H3
        81, 50, 87, 51, 69, 82, 53, 84, 54, 89, 55, 85, // C4 - H4
        73, 57, 79, 48, 80, 91, 61, 93 // C5 - G5
    };
    for (uint8_t idx = 0; idx < sizeof(keys) / sizeof(*keys); idx++) {
        if (key == keys[idx]) {
            MatrixWidget::playNote(idx + C4_OFFSET);
        }
    }

    int dupkeys[] = {
        44, 76, 46, 59, 47 // C4 - E4 (,l.;/)
    };
    for (uint8_t idx = 0; idx < sizeof(dupkeys) / sizeof(*dupkeys); idx++) {
        if (key == dupkeys[idx]) {
            MatrixWidget::playNote(idx + C4_OFFSET + 12);
        }
    }
}

void MatrixWidget::playNote(int note) {
    pianoEvent->setNote(note);
    pianoEvent->setChannel(MidiOutput::standardChannel(), false);
    MidiPlayer::play(pianoEvent);
}

QList<MidiEvent *> *MatrixWidget::activeEvents() {
    return objects;
}

QList<MidiEvent *> *MatrixWidget::velocityEvents() {
    return velocityObjects;
}

int MatrixWidget::msOfXPos(int x) {
    int pixelRange = width() - lineNameWidth;
    if (pixelRange == 0) return startTimeX;
    return startTimeX + int(qint64(x - lineNameWidth) * (endTimeX - startTimeX) / pixelRange);
}

int MatrixWidget::msOfTick(int tick) {
    return file->msOfTick(tick, currentTempoEvents, msOfFirstEventInList);
}

int MatrixWidget::timeMsOfWidth(int w) {
    int pixelRange = width() - lineNameWidth;
    if (pixelRange == 0) return 0;
    return int(qint64(w) * (endTimeX - startTimeX) / pixelRange);
}

bool MatrixWidget::eventInWidget(MidiEvent *event) {
    NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(event);
    OffEvent *off = dynamic_cast<OffEvent *>(event);
    if (on) {
        off = on->offEvent();
    } else if (off) {
        on = dynamic_cast<NoteOnEvent *>(off->onEvent());
    }
    if (on && off) {
        int offLine = off->line();
        int offTick = off->midiTime();
        bool offIn = offLine >= startLineY && offLine <= endLineY && offTick >= startTick && offTick <= endTick;

        int onLine = on->line();
        int onTick = on->midiTime();
        bool onIn = onLine >= startLineY && onLine <= endLineY && onTick >= startTick && onTick <= endTick;

        // Check if note line is visible (same line for both on and off events)
        bool lineVisible = (onLine >= startLineY && onLine <= endLineY);

        // Check all possible time overlap scenarios:
        // 1. Note starts before viewport and ends after viewport (spans completely)
        // 2. Note starts before viewport and ends inside viewport
        // 3. Note starts inside viewport and ends after viewport
        // 4. Note starts and ends inside viewport
        // All of these can be captured by: note starts before viewport ends AND note ends after viewport starts
        bool timeOverlaps = (onTick < endTick && offTick > startTick);

        // Show note if:
        // 1. Either start or end is fully visible (both time and line), OR
        // 2. Note line is visible AND note overlaps viewport in time
        bool shouldShow = offIn || onIn || (lineVisible && timeOverlaps);

        off->setShown(shouldShow);
        on->setShown(shouldShow);

        return shouldShow;
    } else {
        int line = event->line();
        int tick = event->midiTime();
        bool shown = line >= startLineY && line <= endLineY && tick >= startTick && tick <= endTick;
        event->setShown(shown);

        return shown;
    }
}

int MatrixWidget::lineAtY(int y) {
    return (y - timeHeight) / lineHeight() + startLineY;
}

void MatrixWidget::zoomStd() {
    scaleX = 1;
    scaleY = 1;
    calcSizes();
}

void MatrixWidget::zoomToFit() {
    if (!file) return;
    const int songMs = file->maxTime();
    if (songMs <= 0) return;

    // The pitch range of the notes that are shown (visible channels, tracks
    // not hidden); a line is 127 - note.
    int minLine = INT_MAX;
    int maxLine = -1;
    for (int ch = 0; ch < 16; ++ch) {
        // This view's own document (in split view the compare pane fits too).
        if (!ChannelVisibilityManager::instance().isChannelVisible(ch, file)) continue;
        const QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
        for (auto it = map->cbegin(); it != map->cend(); ++it) {
            auto *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || (on->track() && on->track()->hidden())) continue;
            minLine = qMin(minLine, on->line());
            maxLine = qMax(maxLine, on->line());
        }
    }
    if (maxLine < 0) {
        // No notes to frame: keep the vertical view, fit the time only.
        fitToFocus(0, songMs, startLineY, qMax(startLineY + 1, endLineY));
        return;
    }
    // Two lines of room above and below the outer notes.
    fitToFocus(0, songMs, qMax(0, minLine - 2), qMin(127, maxLine + 2) + 1);
}

void MatrixWidget::applyZoom(double newScaleX, double newScaleY) {
    // Phase 9.9f §15.2: a viewer applies the presenter's zoom level.
    // Guards: keep the factors strictly positive — a zero or negative
    // scale would divide-by-zero in scrollYChanged's linesInWidget.
    if (newScaleX <= 0.0 || newScaleY <= 0.0) return;
    if (qFuzzyCompare(newScaleX, scaleX) && qFuzzyCompare(newScaleY, scaleY))
        return;  // no-op when already at the requested zoom
    scaleX = newScaleX;
    scaleY = newScaleY;
    calcSizes();
}

void MatrixWidget::fitToFocus(int startMs, int endMs, int startLine, int endLine) {
    if (!file) return;
    if (endMs <= startMs || endLine <= startLine) return;  // invalid range

    // Padding around the focus rectangle so notes don't sit flush
    // against the matrix edges. 1.05 = ~2.5% per side — tight fit,
    // close to host's actual view. Reduced from 1.20 per a user
    // request 2026-05-21 ("ein bisschen reinzoomen lassen").
    constexpr double kPaddingMul = 1.05;
    int focusMs    = endMs - startMs;
    int focusLines = endLine - startLine;
    int paddedMs    = qMax(1, int(focusMs    * kPaddingMul));
    int paddedLines = qMax(1, int(focusLines * kPaddingMul));

    // Available pixels in the matrix area. Guards against being called
    // before the widget has been laid out (width()/height() near 0).
    int availPxX = width() - lineNameWidth;
    int availPxY = height() - timeHeight;
    if (availPxX <= 0 || availPxY <= 0) return;

    // Required scale factors derived from inverting MatrixWidget's
    // own geometry math:
    //   endTimeX - startTimeX = (availPxX * 1000) / (PIXEL_PER_S * scaleX)
    //   linesInWidget         = availPxY / (scaleY * PIXEL_PER_LINE)
    double requiredScaleX = double(availPxX) * 1000.0
                            / (double(PIXEL_PER_S) * double(paddedMs));
    double requiredScaleY = double(availPxY)
                            / (double(paddedLines) * double(PIXEL_PER_LINE));

    // Clamp to a sane window. Extreme zoom-in makes scrolling unusable; the
    // horizontal floor is the one zooming out may reach (1 pixel per second -
    // a ten-minute song still fits), vertically never more lines than exist.
    // The user can manually override afterwards; this is the auto-fit pick.
    requiredScaleX = qBound(0.01, requiredScaleX, 20.0);
    const double allLinesScaleY = double(availPxY) / (double(NUM_LINES) * double(PIXEL_PER_LINE));
    requiredScaleY = qBound(qMax(0.10, allLinesScaleY), requiredScaleY, 10.0);

    applyZoom(requiredScaleX, requiredScaleY);

    // After applyZoom + calcSizes, recompute the widget capacity at
    // the new scale and centre the focus rectangle.
    int newWidgetMs    = (availPxX * 1000) / (PIXEL_PER_S * scaleX);
    int newWidgetLines = int(availPxY / (scaleY * PIXEL_PER_LINE));

    int centerMs   = (startMs   + endMs)   / 2;
    int centerLine = (startLine + endLine) / 2;
    int newStartMs    = qMax(0, centerMs   - newWidgetMs    / 2);
    int newStartLine  = qMax(0, centerLine - newWidgetLines / 2);

    scrollXChanged(newStartMs);
    scrollYChanged(newStartLine);
    // Resync the scrollbars: applyZoom's calcSizes() reported the position
    // BEFORE the two scrolls above, and they move the view without emitting -
    // the next scrollbar interaction would jump back (as in zoomHorAnchored).
    if (file) {
        emit scrollChanged(startTimeX, file->maxTime() - (endTimeX - startTimeX),
                           startLineY, NUM_LINES - (endLineY - startLineY));
    }
}

void MatrixWidget::resetView() {
    if (!file) {
        return;
    }

    // Reset zoom to default
    scaleX = 1;
    scaleY = 1;

    // Reset horizontal scroll to beginning
    startTimeX = 0;

    // Reset vertical scroll to roughly center on Middle C (line 60)
    startLineY = 50;

    // Reset cursor and pause positions to beginning
    file->setCursorTick(0);
    file->setPauseTick(-1);

    // Recalculate sizes and update display
    calcSizes();

    // Force a complete repaint
    registerRelayout();
    update();
}

// Above 0.2 a zoom step is 0.1 as it always was; below, where 0.1 would
// halve or zero the scale, a step takes or gives a fifth, so the way out to a
// whole long song stays smooth (and back in lands on 0.2 again).
void MatrixWidget::zoomHorIn() {
    if (scaleX <= 3.0) { // Prevent excessive zoom in
        const double next = (scaleX < 0.2 - 1e-6) ? qMin(0.2, scaleX * 1.25) : scaleX + 0.1;
        zoomHorAnchored(next);
    }
}

void MatrixWidget::zoomHorOut() {
    const double floor = minScaleX();
    if (scaleX <= floor + 1e-6) return;
    const double next = (scaleX > 0.25) ? scaleX - 0.1 : scaleX / 1.25;
    zoomHorAnchored(qMax(floor, next));
}

double MatrixWidget::minScaleX() {
    double floor = 0.1;
    if (file) {
        const int availPx = width() - lineNameWidth;
        const int songMs = file->maxTime();
        if (availPx > 0 && songMs > 0) {
            // The whole song plus 5 % room fits the matrix at this scale.
            const double fit = double(availPx) * 1000.0 / (double(PIXEL_PER_S) * songMs * 1.05);
            floor = qMin(floor, fit);
        }
    }
    return qMax(0.01, floor);
}

void MatrixWidget::zoomHorAnchored(double newScaleX) {
    if (!file) {
        scaleX = newScaleX;
        calcSizes();
        return;
    }

    // Pick the anchor BEFORE rescaling: the cursor/marker if it is visible
    // (it keeps its relative screen position - zooming dives into the
    // marker), otherwise the viewport centre stays put.
    const int viewMs = endTimeX - startTimeX;
    int anchorMs = startTimeX + viewMs / 2;
    double anchorFrac = 0.5;
    if (viewMs > 0) {
        const int cursorMs = msOfTick(file->cursorTick());
        if (cursorMs >= startTimeX && cursorMs <= endTimeX) {
            anchorMs = cursorMs;
            anchorFrac = static_cast<double>(cursorMs - startTimeX) / viewMs;
        }
    }

    scaleX = newScaleX;
    calcSizes();

    const int newViewMs = endTimeX - startTimeX;
    if (newViewMs > 0) {
        int newStart = anchorMs - static_cast<int>(anchorFrac * newViewMs);
        if (newStart < 0) {
            newStart = 0;
        }
        scrollXChanged(newStart);
        // Resync the scrollbars: calcSizes() above reported the PRE-anchor
        // position and scrollXChanged() moves the view without emitting -
        // without this the bar holds the stale value and the next scrollbar
        // interaction jumps the viewport (same pattern as the wheel handler).
        emit scrollChanged(startTimeX, file->maxTime() - newViewMs, startLineY,
                           NUM_LINES - (endLineY - startLineY));
    }
}

void MatrixWidget::zoomVerIn() {
    if (scaleY <= 3.0) { // Prevent excessive zoom in
        scaleY += 0.1;
        calcSizes();
    }
}

void MatrixWidget::zoomVerOut() {
    if (scaleY >= 0.2) {
        scaleY -= 0.1;
        if (height() <= NUM_LINES * lineHeight() * scaleY / (scaleY + 0.1)) {
            calcSizes();
        } else {
            scaleY += 0.1;
        }
    }
}

void MatrixWidget::mouseDoubleClickEvent(QMouseEvent *event) {
    if (!file) return;
    if (mouseInRect(TimeLineArea)) {
        int tick = file->tick(msOfXPos(mouseX));
        file->setCursorTick(tick);
        update();
    }
}

void MatrixWidget::registerRelayout() {
    delete pixmap;
    pixmap = 0;
}

int MatrixWidget::minVisibleMidiTime() {
    return startTick;
}

int MatrixWidget::maxVisibleMidiTime() {
    return endTick;
}

void MatrixWidget::wheelEvent(QWheelEvent *event) {
    /*
     * Qt has some underdocumented behaviors for reporting wheel events, so the
     * following were determined empirically:
     *
     * 1.  Some platforms use pixelDelta and some use angleDelta; you need to
     *     handle both.
     *
     * 2.  The documentation for angleDelta is very convoluted, but it boils
     *     down to a scaling factor of 8 to convert to pixels.  Note that
     *     some mouse wheels scroll very coarsely, but this should result in an
     *     equivalent amount of movement as seen in other programs, even when
     *     that means scrolling by multiple lines at a time.
     *
     * 3.  When a modifier key is held, the X and Y may be swapped in how
     *     they're reported, but which modifiers these are differ by platform.
     *     If you want to reserve the modifiers for your own use, you have to
     *     counteract this explicitly.
     *
     * 4.  A single-dimensional scrolling device (mouse wheel) seems to be
     *     reported in the Y dimension of the pixelDelta or angleDelta, but is
     *     subject to the same X/Y swapping when modifiers are pressed.
     */

    Qt::KeyboardModifiers km = event->modifiers();
    QPoint pixelDelta = event->pixelDelta();
    int pixelDeltaX = pixelDelta.x();
    int pixelDeltaY = pixelDelta.y();

    if ((pixelDeltaX == 0) && (pixelDeltaY == 0)) {
        QPoint angleDelta = event->angleDelta();
        pixelDeltaX = angleDelta.x() / 8;
        pixelDeltaY = angleDelta.y() / 8;
    }

    int horScrollAmount = 0;
    int verScrollAmount = 0;

    if (km) {
        int pixelDeltaLinear = pixelDeltaY;
        if (pixelDeltaLinear == 0) pixelDeltaLinear = pixelDeltaX;

        if (km == Qt::ShiftModifier) {
            if (pixelDeltaLinear > 0) {
                zoomVerIn();
            } else if (pixelDeltaLinear < 0) {
                zoomVerOut();
            }
        } else if (km == Qt::ControlModifier) {
            if (pixelDeltaLinear > 0) {
                zoomHorIn();
            } else if (pixelDeltaLinear < 0) {
                zoomHorOut();
            }
        } else if (km == (Qt::ControlModifier | Qt::ShiftModifier)) {
            // Ctrl+Shift+wheel for scroll bar-like vertical scrolling (multiple lines at once)
            if (pixelDeltaLinear != 0) {
                // Use a larger scroll multiplier to match scroll bar behavior
                int scrollMultiplier = 5; // Scroll 5x more than normal wheel scrolling
                verScrollAmount = pixelDeltaLinear * scrollMultiplier;
            }
        } else if (km == Qt::AltModifier) {
            horScrollAmount = pixelDeltaLinear;
        }
    } else {
        horScrollAmount = pixelDeltaX;
        verScrollAmount = pixelDeltaY;
    }

    if (file) {
        int maxTimeInFile = file->maxTime();
        int widgetRange = endTimeX - startTimeX;

        if (horScrollAmount != 0) {
            // 64 bit: zoomed out to a whole long song widgetRange alone is
            // millions of milliseconds (see xPosOfMs).
            int scroll = int(-qint64(horScrollAmount) * widgetRange / 1000);

            int newStartTime = startTimeX + scroll;

            scrollXChanged(newStartTime);
            emit scrollChanged(startTimeX, maxTimeInFile - widgetRange, startLineY,
                               NUM_LINES - (endLineY - startLineY));
        }

        if (verScrollAmount != 0) {
            // Calculate normal scroll amount based on zoom level
            double scrollDelta = -verScrollAmount / (scaleY * PIXEL_PER_LINE);
            int linesToScroll = (int) round(scrollDelta);

            // Ensure we always move at least 1 line when zoomed in to avoid "dead" scrolls
            if (linesToScroll == 0 && verScrollAmount != 0) {
                linesToScroll = (verScrollAmount > 0) ? -1 : 1;
            }

            int newStartLineY = startLineY + linesToScroll;

            if (newStartLineY < 0) {
                newStartLineY = 0;
            }

            // endline too large handled in scrollYchanged()
            scrollYChanged(newStartLineY);
            emit scrollChanged(startTimeX, maxTimeInFile - widgetRange, startLineY,
                               NUM_LINES - (endLineY - startLineY));
        }
    }
}

void MatrixWidget::keyPressEvent(QKeyEvent *event) {
    takeKeyPressEvent(event);
}

void MatrixWidget::keyReleaseEvent(QKeyEvent *event) {
    takeKeyReleaseEvent(event);
}

void MatrixWidget::contextMenuEvent(QContextMenuEvent *event) {
    // Suppress context menu when Ctrl+Right-click was used (note placement mode)
    if (_ctrlRightClickInProgress) {
        _ctrlRightClickInProgress = false;
        event->accept();
        return;
    }

    // Phase 9.9c 15.2: the context menu is an edit pathway like the tools, so it
    // follows the same locks - a Show-Mode viewer or the read-only sync pane must
    // not reach delete / transpose / quantize / the whole-file tempo rewrites,
    // and a pane that is not the active tool+document target would run them
    // against the OTHER document (see toolTargetMatchesDocument). Accept, don't
    // ignore: an ignored event bounces back from the OpenGL wrapper (see below).
    // The menu below is populated from THIS pane's file (track/channel indexes
    // in action->data()) but every action runs on the host's active file, so
    // the two must be the same document - checked directly, not only via the
    // tool statics (an index of B's 12 tracks applied to A's 3 gave a null
    // MidiTrack that crashed the next repaint).
    MainWindow *hostWindow = qobject_cast<MainWindow *>(window());
    if (_editingLocked || !toolTargetMatchesDocument()
            || !hostWindow || hostWindow->getFile() != file) {
        event->accept();
        return;
    }

    // D2 rule (Phase 49): the tempo map lives in the TIMELINE, so the two
    // tools that rewrite it are reachable by right-clicking the measure ruler
    // - the spatial target - and not only through the Tools menu. This branch
    // sits before the selection guard below on purpose: the ruler menu is
    // about the whole file and must work with nothing selected.
    if (file && event->pos().y() < timeHeight) {
        if (MainWindow *host = qobject_cast<MainWindow *>(window())) {
            QMenu rulerMenu(this);
            QAction *convertAct = rulerMenu.addAction(
                tr("Convert Tempo, Preserve Duration..."));
            connect(convertAct, &QAction::triggered, host,
                    &MainWindow::convertTempoPreserveDuration);
            QAction *thinAct = rulerMenu.addAction(tr("Thin Tempo Map..."));
            connect(thinAct, &QAction::triggered, host,
                    &MainWindow::thinTempoMap);
            // The time axis is the spatial target of the whole-song view too.
            rulerMenu.addSeparator();
            QAction *fitAct = rulerMenu.addAction(tr("Zoom to Fit"));
            connect(fitAct, &QAction::triggered, host, &MainWindow::zoomToFit);
#ifdef MIDIEDITOR_GENERATOR_ENABLED
            // MidiCreator: continue the music from
            // the clicked position - the timeline is the spatial target.
            rulerMenu.addSeparator();
            const int clickedTick = file->tick(msOfXPos(event->pos().x()));
            QAction *creatorAct = rulerMenu.addAction(tr("Continue from Here with MidiCreator..."));
            connect(creatorAct, &QAction::triggered, host,
                    [host, clickedTick]() { host->showMidiCreatorAtTick(clickedTick); });
            // Not offered while the generator is refused (a live session).
            const bool generatorFree = host->generatorRefusal().isEmpty();
            creatorAct->setEnabled(generatorFree);
            // ... or described in words: MidiPilot's Creator mode - only with
            // an AI provider set up, like "Ask MidiPilot about the selection":
            // without one the entry would promise what it cannot do
            if (host->isMidiPilotUsable()) {
                QAction *pilotAct = rulerMenu.addAction(tr("Continue from Here with MidiPilot..."));
                connect(pilotAct, &QAction::triggered, host,
                        [host, clickedTick]() { host->continueWithMidiPilotAtTick(clickedTick); });
                pilotAct->setEnabled(generatorFree);
            }
            // The Creator's pick window only hides when it is closed: the
            // timeline it writes into brings it back.
            if (host->creatorPickWaiting(file)) {
                QAction *pickAct = rulerMenu.addAction(tr("Show Pick Window (MidiPilot Creator)"));
                connect(pickAct, &QAction::triggered, host, &MainWindow::showCreatorPickWindow);
            }
#endif
            rulerMenu.exec(event->globalPos());
        }
        event->accept();
        return;
    }

    // No menu to show (nothing selected, or no host window). Accept the event
    // rather than ignoring it: when this widget is rendered through
    // OpenGLMatrixWidget it is a hidden child of the GL wrapper, and an ignored
    // QContextMenuEvent would propagate back up to the wrapper, which forwards
    // it here again — an unbounded loop that overflows the stack. Accepting it
    // ends the propagation cleanly. (See OpenGLMatrixWidget::contextMenuEvent.)
    Selection *fileSel = Selection::forFile(file);
    if (!file || !fileSel || fileSel->selectedEvents().isEmpty()) {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        // A transcription's notes are the spatial target of its own commands: they work
        // with nothing selected (the whole song), without the Transcribe tab or MidiPilot.
        if (file && hostWindow->isTranscription(file)) {
            QMenu transcriptionMenu(this);
            if (hostWindow->hasUnsureTranscribedNotes(file)) {
                QAction *unsureAct = transcriptionMenu.addAction(tr("Select Unsure Notes"));
                connect(unsureAct, &QAction::triggered, hostWindow, &MainWindow::selectUnsureTranscribedNotes);
            }
            // Guarded: MCP requests run in the menu's event loop, and a
            // close_document can delete the document before an entry is chosen.
            const QPointer<MidiFile> document(file);
            QAction *checkAct = transcriptionMenu.addAction(tr("Check Against the Recording..."));
            connect(checkAct, &QAction::triggered, hostWindow, [hostWindow, document]() {
                if (document) hostWindow->checkAgainstRecording(document.data());
            });
            checkAct->setEnabled(hostWindow->generatorRefusal().isEmpty());
            transcriptionMenu.exec(event->globalPos());
        }
#endif
        event->accept();
        return;
    }

    MainWindow *mw = qobject_cast<MainWindow *>(window());
    if (!mw) {
        event->accept();
        return;
    }

    QMenu menu(this);

    // Quantize
    QAction *quantizeAct = menu.addAction(tr("Quantize Selection"));
    connect(quantizeAct, &QAction::triggered, mw, &MainWindow::quantizeSelection);

    // Phase 33 — convert tempo, preserve duration (selection scope)
    QAction *convertTempoAct = menu.addAction(tr("Convert Tempo, Preserve Duration..."));
    connect(convertTempoAct, &QAction::triggered, mw, &MainWindow::convertTempoForSelection);

    // v2.1.0 #1 — Auto-Fit scoped to exactly the selected notes, so single
    // regions/voices can be thinned without touching the rest.
    QAction *autoFitAct = menu.addAction(tr("Auto-Fit Voice Load (selection)..."));
    connect(autoFitAct, &QAction::triggered, mw, &MainWindow::autoFitVoiceLoadSelection);

    // v2.2 — ask the AI about what is selected: sends an analysis question
    // immediately (no ellipsis - the action acts, it does not open anything
    // to fill in), with the selected notes travelling along. Only offered
    // when an AI provider is actually configured: otherwise MidiPilot shows
    // its setup prompt with a disabled input, and the entry would promise
    // something it cannot deliver.
    if (mw->isMidiPilotUsable()) {
        QAction *askAiAct = menu.addAction(tr("Ask MidiPilot about the selection"));
        connect(askAiAct, &QAction::triggered, mw, &MainWindow::askMidiPilotAboutSelection);
    }
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // MidiCreator: the selection as the prompt.
    QAction *creatorAct = menu.addAction(tr("Continue Selection with MidiCreator..."));
    connect(creatorAct, &QAction::triggered, mw, &MainWindow::showMidiCreatorForSelection);
    // ... and new pitches for it from Orpheus on this PC (inpainting)
    QAction *repitchAct = menu.addAction(tr("Re-pitch Selection with Orpheus..."));
    connect(repitchAct, &QAction::triggered, mw, &MainWindow::showMidiCreatorRepitch);
    // Not offered while the generator is refused (a live session).
    const bool generatorFree = mw->generatorRefusal().isEmpty();
    creatorAct->setEnabled(generatorFree);
    // Re-pitching runs only with a model on this PC: a build without ONNX
    // Runtime shows the entry disabled, and its tool tip says why.
    const QString noLocalModels = mw->localModelRefusal();
    repitchAct->setEnabled(generatorFree && noLocalModels.isEmpty());
    if (!noLocalModels.isEmpty()) {
        repitchAct->setToolTip(noLocalModels);
        menu.setToolTipsVisible(true);
    }
    // ... or its bars written anew, described in words (MidiPilot's Creator
    // mode) - only with an AI provider set up, as "Ask MidiPilot" above
    if (mw->isMidiPilotUsable()) {
        QAction *regenerateAct = menu.addAction(tr("Regenerate These Bars with MidiPilot..."));
        connect(regenerateAct, &QAction::triggered, mw, &MainWindow::regenerateWithMidiPilot);
        regenerateAct->setEnabled(generatorFree);
    }
    if (mw->creatorPickWaiting(file)) {
        QAction *pickAct = menu.addAction(tr("Show Pick Window (MidiPilot Creator)"));
        connect(pickAct, &QAction::triggered, mw, &MainWindow::showCreatorPickWindow);
    }
    // A transcription: its unsure notes, and the check against the recording with the
    // selected notes' measures - and their track, when they are all on one - as the scope.
    if (mw->isTranscription(file)) {
        menu.addSeparator();
        if (mw->hasUnsureTranscribedNotes(file)) {
            QAction *unsureAct = menu.addAction(tr("Select Unsure Notes"));
            connect(unsureAct, &QAction::triggered, mw, &MainWindow::selectUnsureTranscribedNotes);
        }
        int firstTick = -1, lastTick = -1, trackIndex = -2;
        for (MidiEvent *ev : fileSel->selectedEvents()) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
            if (!on) continue;
            firstTick = firstTick < 0 ? on->midiTime() : qMin(firstTick, on->midiTime());
            lastTick = qMax(lastTick, on->midiTime());
            const int number = on->track() ? on->track()->number() : -1;
            trackIndex = trackIndex == -2 ? number : (trackIndex == number ? trackIndex : -1);
        }
        int fromMeasure = 0, toMeasure = 0;
        if (firstTick >= 0) {
            int s = 0, e = 0; // measure() needs real sinks for both
            fromMeasure = file->measure(firstTick, &s, &e);
            toMeasure = file->measure(lastTick, &s, &e);
        }
        // Guarded like the menu above: the document can be closed while the
        // menu is open.
        const QPointer<MidiFile> document(file);
        const int scopeTrack = trackIndex < 0 ? -1 : trackIndex;
        QAction *checkAct = menu.addAction(tr("Check Selection Against the Recording..."));
        connect(checkAct, &QAction::triggered, mw, [mw, document, fromMeasure, toMeasure, scopeTrack]() {
            if (document) mw->checkAgainstRecording(document.data(), fromMeasure, toMeasure, scopeTrack);
        });
        checkAct->setEnabled(generatorFree);
    }
#endif

    menu.addSeparator();

    // Copy / Delete
    QAction *copyAct = menu.addAction(tr("Copy"));
    connect(copyAct, &QAction::triggered, mw, &MainWindow::copy);

    QAction *deleteAct = menu.addAction(tr("Delete"));
    connect(deleteAct, &QAction::triggered, mw, &MainWindow::deleteSelectedEvents);

    menu.addSeparator();

    // Transpose
    QAction *transposeAct = menu.addAction(tr("Transpose..."));
    connect(transposeAct, &QAction::triggered, mw, &MainWindow::transposeNSemitones);

    QAction *octUpAct = menu.addAction(tr("Transpose Octave Up"));
    connect(octUpAct, &QAction::triggered, mw, &MainWindow::transposeSelectedNotesOctaveUp);

    QAction *octDownAct = menu.addAction(tr("Transpose Octave Down"));
    connect(octDownAct, &QAction::triggered, mw, &MainWindow::transposeSelectedNotesOctaveDown);

    menu.addSeparator();

    // The track and channel entries carry INDEXES of this document, and the
    // host applies them to its active document when one is chosen. MCP
    // requests run in the menu's event loop: a close_document or
    // switch_document can make another document the active one meanwhile,
    // where the index names another track or none (a null track crashed
    // the next repaint). Such an entry then does nothing.
    const QPointer<MidiFile> menuFile(file);
    auto stillMenuFile = [mw, menuFile]() { return menuFile && mw->getFile() == menuFile.data(); };
    // Move to Track submenu
    QMenu *trackMenu = menu.addMenu(tr("Move to Track"));
    // Eye icons indicate which tracks/channels are currently visible in the
    // editor, so the user can pick the right destination even when nothing has
    // been renamed yet (cosmetic helper for VIS-MENU-001). Run them through
    // Appearance::adjustIconForDarkMode() so the black glyphs invert on dark
    // themes and stay readable in the cascading menu.
    QIcon visibleIcon = Appearance::adjustIconForDarkMode(QStringLiteral(":/run_environment/graphics/tool/all_visible.png"));
    QIcon hiddenIcon  = Appearance::adjustIconForDarkMode(QStringLiteral(":/run_environment/graphics/tool/all_invisible.png"));
    int numTracks = file->numTracks();
    for (int i = 0; i < numTracks; i++) {
        MidiTrack *trk = file->track(i);
        QString label = QString::number(i) + ": " + TrackNames::shown(trk);
        QAction *a = trackMenu->addAction(label);
        a->setIcon(trk->hidden() ? hiddenIcon : visibleIcon);
        a->setData(i);
        connect(a, &QAction::triggered, this, [mw, a, stillMenuFile]() {
            if (stillMenuFile()) mw->moveSelectedEventsToTrack(a);
        });
    }

    // Move to Channel submenu
    QMenu *channelMenu = menu.addMenu(tr("Move to Channel"));
    for (int i = 0; i < 16; i++) {
        QString label = QString::number(i);
        if (file) {
            QString instr = MidiFile::instrumentName(file->channel(i)->progAtTick(0));
            if (!instr.isEmpty())
                label += ": " + instr;
        }
        // decided on the English name: a translation may write its brackets
        // differently (or none); the GM names that carry one do not change
        if (i == 9 && !(file && MidiFile::instrumentNameEnglish(file->channel(i)->progAtTick(0)).contains('(')))
            label = tr("%1 (Drums)", "a channel in a menu: the drum channel").arg(label);
        QAction *a = channelMenu->addAction(label);
        a->setIcon(file->channel(i)->visible() ? visibleIcon : hiddenIcon);
        a->setData(i);
        connect(a, &QAction::triggered, this, [mw, a, stillMenuFile]() {
            if (stillMenuFile()) mw->moveSelectedEventsToChannel(a);
        });
    }

    // Phase 36 -- Copy to Track / Copy to Channel cascades. Same target
    // lists as the Move-to menus above; the action duplicates the
    // selection 1:1 onto the chosen target and leaves the originals in
    // place. The new copies become the active selection.
    QMenu *copyTrackMenu = menu.addMenu(tr("Copy to Track"));
    for (int i = 0; i < numTracks; i++) {
        MidiTrack *trk = file->track(i);
        QString label = QString::number(i) + ": " + TrackNames::shown(trk);
        QAction *a = copyTrackMenu->addAction(label);
        a->setIcon(trk->hidden() ? hiddenIcon : visibleIcon);
        a->setData(i);
        connect(a, &QAction::triggered, this, [mw, a, stillMenuFile]() {
            if (stillMenuFile()) mw->copySelectedEventsToTrack(a);
        });
    }

    QMenu *copyChannelMenu = menu.addMenu(tr("Copy to Channel"));
    for (int i = 0; i < 16; i++) {
        QString label = QString::number(i);
        if (file) {
            QString instr = MidiFile::instrumentName(file->channel(i)->progAtTick(0));
            if (!instr.isEmpty())
                label += ": " + instr;
        }
        // decided on the English name: a translation may write its brackets
        // differently (or none); the GM names that carry one do not change
        if (i == 9 && !(file && MidiFile::instrumentNameEnglish(file->channel(i)->progAtTick(0)).contains('(')))
            label = tr("%1 (Drums)", "a channel in a menu: the drum channel").arg(label);
        QAction *a = copyChannelMenu->addAction(label);
        a->setIcon(file->channel(i)->visible() ? visibleIcon : hiddenIcon);
        a->setData(i);
        connect(a, &QAction::triggered, this, [mw, a, stillMenuFile]() {
            if (stillMenuFile()) mw->copySelectedEventsToChannel(a);
        });
    }

    menu.addSeparator();

    // Scale
    QAction *scaleAct = menu.addAction(tr("Scale Selection..."));
    connect(scaleAct, &QAction::triggered, mw, &MainWindow::scaleSelection);

#ifdef FLUIDSYNTH_SUPPORT
    menu.addSeparator();
    QAction *exportSelAct = menu.addAction(tr("Export Selection as Audio..."));
    connect(exportSelAct, &QAction::triggered, mw, &MainWindow::exportAudioSelection);
#endif

    menu.exec(event->globalPos());
}

void MatrixWidget::setColorsByChannel() {
    _colorsByChannels = true;
}

void MatrixWidget::setColorsByTracks() {
    _colorsByChannels = false;
}

bool MatrixWidget::colorsByChannel() {
    return _colorsByChannels;
}

bool MatrixWidget::getPianoEmulation() {
    return _isPianoEmulationEnabled;
}

void MatrixWidget::setPianoEmulation(bool mode) {
    _isPianoEmulationEnabled = mode;
}

void MatrixWidget::setDiv(int div) {
    _div = div;
    registerRelayout();
    update();
}

QList<QPair<int, int> > MatrixWidget::divs() {
    return currentDivs;
}

int MatrixWidget::div() {
    return _div;
}
