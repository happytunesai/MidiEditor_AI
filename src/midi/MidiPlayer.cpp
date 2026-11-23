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

#include "MidiPlayer.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "MidiFile.h"
#include "MidiOutput.h"
#include "PlayerThread.h"
#include "SingleNotePlayer.h"
#include <QMutexLocker>

#include "Metronome.h"

PlayerThread *MidiPlayer::filePlayer = new PlayerThread();
bool MidiPlayer::playing = false;
SingleNotePlayer *MidiPlayer::singleNotePlayer = new SingleNotePlayer();
double MidiPlayer::_speed = 1;
MidiFile *MidiPlayer::_file = nullptr;
bool MidiPlayer::_detached = false;

void MidiPlayer::play(MidiFile *file) {
    if (isPlaying()) {
        stop();
    }

#ifdef __WINDOWS_MM__
    delete filePlayer;
    filePlayer = new PlayerThread();

    connect(MidiPlayer::playerThread(),
            SIGNAL(measureChanged(int, int)), Metronome::instance(), SLOT(measureUpdate(int, int)), Qt::DirectConnection);
    connect(MidiPlayer::playerThread(),
            SIGNAL(measureUpdate(int, int)), Metronome::instance(), SLOT(measureUpdate(int, int)), Qt::DirectConnection);
    connect(MidiPlayer::playerThread(),
            SIGNAL(meterChanged(int, int)), Metronome::instance(), SLOT(meterChanged(int, int)), Qt::DirectConnection);
    connect(MidiPlayer::playerThread(),
            SIGNAL(playerStopped()), Metronome::instance(), SLOT(playbackStopped()), Qt::DirectConnection);
    connect(MidiPlayer::playerThread(),
            SIGNAL(playerStarted()), Metronome::instance(), SLOT(playbackStarted()), Qt::DirectConnection);
#endif

    int tickFrom = file->cursorTick();
    if (file->pauseTick() >= 0) {
        tickFrom = file->pauseTick();
    }
    file->preparePlayerData(tickFrom);
    filePlayer->setFile(file);
    filePlayer->start(QThread::TimeCriticalPriority);
    playing = true;
    _file = file;
    _detached = false;
}

void MidiPlayer::playDetached(MidiFile *file) {
    play(file);
    _detached = true;
}

bool MidiPlayer::playsDocument() {
    return playing && !_detached;
}

MidiFile *MidiPlayer::playingFile() {
    return playing ? _file : nullptr;
}

void MidiPlayer::play(NoteOnEvent *event) {
    singleNotePlayer->play(event);
}

void MidiPlayer::stop() {
    playing = false;
    _file = nullptr;
    _detached = false;
    filePlayer->stop();
    // Wait for the player thread to actually finish before returning.
    // This prevents use-after-free when the caller deletes the MidiFile.
    if (filePlayer->isRunning()) {
        filePlayer->wait();
    }
}

bool MidiPlayer::isPlaying() {
    return playing;
}

int MidiPlayer::timeMs() {
    return filePlayer->timeMs();
}

PlayerThread *MidiPlayer::playerThread() {
    return filePlayer;
}

void MidiPlayer::panic() {
    // set all cannels note off / sounds off
    for (int i = 0; i < 16; i++) {
        // value (third number) should be 0, but doesnt work
        QByteArray array;
        array.append(0xB0 | i);
        array.append(char(123));
        array.append(char(127));

        MidiOutput::sendCommand(array);

        array.clear();
        array.append(0xB0 | i);
        array.append(char(120));
        array.append(char(0));
        MidiOutput::sendCommand(array);
    }
    if (MidiOutput::isAlternativePlayer) {
        QMutexLocker locker(&MidiOutput::playedNotesMutex);
        foreach(int channel, MidiOutput::playedNotes.keys()) {
            foreach(int note, MidiOutput::playedNotes.value(channel)) {
                QByteArray array;
                array.append(0x80 | channel);
                array.append(char(note));
                array.append(char(0));
                MidiOutput::sendCommand(array);
            }
        }
    }
}

double MidiPlayer::speedScale() {
    return _speed;
}

void MidiPlayer::setSpeedScale(double d) {
    _speed = d;
}
