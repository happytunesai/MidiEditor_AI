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
    if (_own) {
        // the application ends while a variant plays on its own
        MidiPlayer::stop();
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
    stopEverything(mainWindow);
    if (!mainWindow->activateDocumentByListIndex(index)) {
        *error = tr("The song's tab could not be brought to the front.");
        return false;
    }
    document->setPauseTick(-1);
    document->setCursorTick(qMax(0, fromTick));
    mainWindow->play(); // the editor's own playback: the piano roll follows
    if (!MidiPlayer::isPlaying()) {
        *error = tr("Playback did not start - is a MIDI output chosen (Settings > MIDI I/O)?");
        return false;
    }
    _mainWindow = mainWindow;
    _stopMs = document->msOfTick(toTick);
    _playing = true;
    const int run = ++_run;
    connect(MidiPlayer::playerThread(), &PlayerThread::timeMsChanged, this, [this, run](int ms) {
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
    stopEverything(mainWindow);
    if (!MidiOutput::isConnected()) {
        *error = tr("No MIDI output - choose one in the Settings (MIDI I/O).");
        return false;
    }
    QString loadError;
    MidiFile *file = GeneratorService::loadVariant(smf, &loadError);
    if (!file) {
        *error = loadError.isEmpty() ? tr("The variant could not be read.") : loadError;
        return false;
    }
    file->setPauseTick(-1);
    file->setCursorTick(qMax(0, int(std::lround(fromQuarters * file->ticksPerQuarter()))));
    _own = file;
    _mainWindow = mainWindow;
    _stopMs = -1;
    _playing = true;
    const int run = ++_run;
    MidiPlayer::play(file);
    watch(run);
    emit playingChanged(true);
    return true;
}

void VariantPreview::watch(int run) {
    // playerStopped comes from the player thread, queued: one of an earlier run
    // may arrive after this one started - the run number tells them apart
    connect(MidiPlayer::playerThread(), &PlayerThread::playerStopped, this, [this, run]() { ended(run); });
}

void VariantPreview::ended(int run) {
    if (run != _run || !_playing) {
        return;
    }
    // at its end, or stopped with the transport's Stop
    if (_own) {
        MidiPlayer::stop();
        MidiPlayer::panic();
        // with its events: the file was loaded for this playback alone
        GeneratorService::freeVariant(_own);
        _own = nullptr;
    }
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
    if (_own) {
        MidiPlayer::stop(); // waits for the player thread: the file and its events can go
        MidiPlayer::panic();
        GeneratorService::freeVariant(_own);
        _own = nullptr;
    } else if (_mainWindow && MidiPlayer::isPlaying()) {
        _mainWindow->stop();
    }
    emit playingChanged(false);
}
