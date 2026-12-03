#include "VariantPreview.h"

#include "GeneratorService.h"

#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiOutput.h"
#include "../midi/MidiPlayer.h"
#include "../midi/PlayerThread.h"
#include "../midi/SidAudioPlayer.h"

#include <QCoreApplication>

#include <cmath>

VariantPreview *VariantPreview::instance() {
    static QPointer<VariantPreview> s;
    if (!s) {
        s = new VariantPreview(QCoreApplication::instance());
    }
    return s;
}

VariantPreview::VariantPreview(QObject *parent) : QObject(parent) {}

VariantPreview::~VariantPreview() {
    releaseConnections();
    if (_own) {
        // the application ends while a variant plays on its own
        if (MidiPlayer::playingFile() == _own) {
            MidiPlayer::stop();
        }
        GeneratorService::freeVariant(_own);
        _own = nullptr;
    }
}

bool VariantPreview::isPlaying() const {
    return _playing;
}

int VariantPreview::leadInStart(int start, int bars, int ticksPerBar) {
    if (bars < 0) {
        return 0;
    }
    return qMax(0, start - bars * qMax(1, ticksPerBar));
}

void VariantPreview::stopEverything(MainWindow *mainWindow) {
    stop();
    if (mainWindow && (MidiPlayer::isPlaying() || SidAudioPlayer::instance()->isPlaying())) {
        mainWindow->stop();
    }
}

void VariantPreview::releaseConnections() {
    // MidiPlayer makes a new player thread per playback only on Windows: elsewhere one
    // thread lives for the whole session, and every connection left behind would get a
    // queued call on each of its 15 ms ticks, in every later playback
    if (_timeConnection) {
        disconnect(_timeConnection);
    }
    if (_stopConnection) {
        disconnect(_stopConnection);
    }
    _timeConnection = QMetaObject::Connection();
    _stopConnection = QMetaObject::Connection();
}

void VariantPreview::restoreDocument() {
    if (!_document) {
        return;
    }
    // listening moved them to the lead-in: what follows (a Creator write without bars
    // given, the user's next Play) goes by where they were before
    MidiFile *document = _document;
    _document = nullptr;
    document->setCursorTick(_savedCursor);
    document->setPauseTick(_savedPause);
}

void VariantPreview::releaseOwn(bool stopPlayer) {
    if (!_own) {
        return;
    }
    if (stopPlayer) {
        MidiPlayer::stop(); // waits for the player thread: the file and its events can go
        MidiPlayer::panic();
    }
    // with its events: the file was loaded for this playback alone (a playback started
    // since stopped its thread first)
    GeneratorService::freeVariant(_own);
    _own = nullptr;
    // the variant's programs stayed on the output: a note clicked in the document would
    // sound with them - unless another playback sends its own now
    if (_mainWindow && !MidiPlayer::isPlaying()) {
        _mainWindow->resendChannelPrograms();
    }
}

bool VariantPreview::playDocument(MainWindow *mainWindow, MidiFile *document, int fromTick, int toTick,
                                  QString *error) {
    if (!mainWindow || !document) {
        *error = tr("Nothing to play.");
        return false;
    }
    const int index = mainWindow->documentListIndexOf(document);
    if (index < 0) {
        *error = tr("The song's tab was closed.");
        return false;
    }
    // asked before anything stops: without an output the editor's Play would open its
    // setup dialog on every step through the variants
    if (!MidiOutput::isConnected()) {
        *error = tr("No MIDI output - choose one in the Settings (MIDI I/O).");
        return false;
    }
    stopEverything(mainWindow);
    // in front already: activating it again would rebind every panel for nothing
    if (mainWindow->getFile() != document && !mainWindow->activateDocumentByListIndex(index)) {
        *error = tr("The song's tab could not be brought to the front.");
        return false;
    }
    _savedCursor = document->cursorTick();
    _savedPause = document->pauseTick();
    document->setPauseTick(-1);
    document->setCursorTick(qMax(0, fromTick));
    mainWindow->play(); // the editor's own playback: the piano roll follows
    // The editor's Play plays something else in two setups: the original tune with the
    // SID emulation armed, and the left document with the comparison's sync lock.
    QString notThis;
    if (SidAudioPlayer::instance()->isPlaying()) {
        notThis = tr("The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen "
                     "to the variants.");
    } else if (MidiPlayer::isPlaying() && MidiPlayer::playingFile() != document) {
        notThis = tr("The comparison's sync lock plays the left document: unlock it, or show the song on the left.");
    } else if (!MidiPlayer::isPlaying()) {
        notThis = tr("Playback did not start - is a MIDI output chosen (Settings > MIDI I/O)?");
    }
    if (!notThis.isEmpty()) {
        if (MidiPlayer::isPlaying() || SidAudioPlayer::instance()->isPlaying()) {
            mainWindow->stop();
        }
        document->setCursorTick(_savedCursor);
        document->setPauseTick(_savedPause);
        *error = notThis;
        return false;
    }
    _mainWindow = mainWindow;
    _document = document;
    _stopMs = document->msOfTick(toTick);
    _playing = true;
    const int run = ++_run;
    _timeConnection = connect(MidiPlayer::playerThread(), &PlayerThread::timeMsChanged, this, [this, run](int ms) {
        if (run == _run && _playing && _stopMs >= 0 && ms >= _stopMs) {
            stop();
        }
    });
    watch(run);
    emit playingChanged(true);
    return true;
}

bool VariantPreview::playBytes(MainWindow *mainWindow, const QByteArray &smf, double fromQuarters,
                               QString *error) {
    // asked before anything stops: a preview that cannot sound ends nothing else
    if (!MidiOutput::isConnected()) {
        *error = tr("No MIDI output - choose one in the Settings (MIDI I/O).");
        return false;
    }
    stopEverything(mainWindow);
    UiText loadError;
    MidiFile *file = GeneratorService::loadVariant(smf, &loadError);
    if (!file) {
        *error = loadError.isEmpty() ? tr("The variant could not be read.") : loadError.display();
        return false;
    }
    file->setPauseTick(-1);
    file->setCursorTick(qMax(0, int(std::lround(fromQuarters * file->ticksPerQuarter()))));
    _own = file;
    _mainWindow = mainWindow;
    _document = nullptr;
    _stopMs = -1;
    _playing = true;
    const int run = ++_run;
    // detached: no tab shows this file, so the piano roll stays editable meanwhile
    MidiPlayer::playDetached(file);
    watch(run);
    emit playingChanged(true);
    return true;
}

void VariantPreview::watch(int run) {
    // playerStopped comes from the player thread, queued: one of an earlier run
    // may arrive after this one started - the run number tells them apart
    _stopConnection = connect(MidiPlayer::playerThread(), &PlayerThread::playerStopped, this, [this, run]() { ended(run); });
    // The thread was started before this connection existed: a run that ended
    // at once (nothing left to play) sent its playerStopped to nobody. Asked
    // once the event loop turns - by then such a thread has finished.
    QMetaObject::invokeMethod(this, [this, run]() {
        if (run == _run && _playing && !MidiPlayer::playerThread()->isRunning()) {
            ended(run);
        }
    }, Qt::QueuedConnection);
}

void VariantPreview::ended(int run) {
    if (run != _run || !_playing) {
        return;
    }
    // At its end, or stopped with the transport's Stop - or replaced by a playback
    // somebody started since (its thread stopped ours): that one is left alone.
    releaseConnections();
    releaseOwn(_own && MidiPlayer::playingFile() == _own);
    restoreDocument();
    _playing = false;
    ++_run;
    emit playingChanged(false);
}

void VariantPreview::stop() {
    if (!_playing) {
        return;
    }
    _playing = false;
    ++_run;
    releaseConnections();
    if (_own) {
        releaseOwn(MidiPlayer::playingFile() == _own);
    } else if (_mainWindow && _document && MidiPlayer::playingFile() == _document.data()) {
        // only the run this preview started: a playback somebody started since goes on
        _mainWindow->stop();
    }
    restoreDocument();
    emit playingChanged(false);
}
