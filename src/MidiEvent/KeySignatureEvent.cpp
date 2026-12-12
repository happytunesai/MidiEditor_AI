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

#include "KeySignatureEvent.h"

#include <QCoreApplication>

namespace {
// Every key name, so that each is one whole text of the catalog (the case
// of the root says major or minor, as in englishName()). C sharp / C flat
// major and a sharp / a flat minor are the outer keys the event list names.
//: a key: the root, then major or minor (a lower-case root is a minor key)
const char *const kKeyNames[] = {
    QT_TRANSLATE_NOOP("KeySignatureEvent", "C major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "G major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "D major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "A major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "E major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "B major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "F sharp major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "F major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "B flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "E flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "A flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "D flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "G flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "C sharp major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "C flat major"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "a minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "e minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "b minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "f sharp minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "c sharp minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "g sharp minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "d sharp minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "d minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "g minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "c minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "f minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "b flat minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "e flat minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "a sharp minor"),
    QT_TRANSLATE_NOOP("KeySignatureEvent", "a flat minor"),
};
} // namespace

KeySignatureEvent::KeySignatureEvent(int channel, int tonality, bool minor, MidiTrack *track)
    : MidiEvent(channel, track) {
    _tonality = tonality;
    _minor = minor;
}

KeySignatureEvent::KeySignatureEvent(KeySignatureEvent &other)
    : MidiEvent(other) {
    _tonality = other._tonality;
    _minor = other._minor;
}

int KeySignatureEvent::line() {
    return KEY_SIGNATURE_EVENT_LINE;
}

QString KeySignatureEvent::toMessage() {
    return "";
}

QByteArray KeySignatureEvent::save() {
    QByteArray array = QByteArray();
    array.append(char(0xFF));
    array.append(char(0x59));
    array.append(char(0x02));
    array.append(char(tonality()));
    if (_minor) {
        array.append(char(0x01));
    } else {
        array.append(char(0x00));
    }
    return array;
}

ProtocolEntry *KeySignatureEvent::copy() {
    return new KeySignatureEvent(*this);
}

void KeySignatureEvent::reloadState(ProtocolEntry *entry) {
    KeySignatureEvent *other = dynamic_cast<KeySignatureEvent *>(entry);
    if (!other) {
        return;
    }
    MidiEvent::reloadState(entry);
    _tonality = other->_tonality;
    _minor = other->_minor;
}

QString KeySignatureEvent::typeString() {
    return "Key Signature Event";
}

int KeySignatureEvent::tonality() {
    return _tonality;
}

bool KeySignatureEvent::minor() {
    return _minor;
}

void KeySignatureEvent::setTonality(int t) {
    ProtocolEntry *toCopy = copy();
    _tonality = t;
    protocol(toCopy, this);
}

void KeySignatureEvent::setMinor(bool minor) {
    ProtocolEntry *toCopy = copy();
    _minor = minor;
    protocol(toCopy, this);
}

QString KeySignatureEvent::displayName(int tonality, bool minor) {
    return shownKeyName(englishName(tonality, minor));
}

QString KeySignatureEvent::shownKeyName(const QString &englishKeyName) {
    for (const char *name : kKeyNames) {
        if (englishKeyName == QLatin1String(name)) {
            return QCoreApplication::translate("KeySignatureEvent", name);
        }
    }
    return englishKeyName; // (a tonality outside the table)
}

QString KeySignatureEvent::englishName(int tonality, bool minor) {
    QString text = "";

    if (!minor) {
        switch (tonality) {
            case 0: {
                text = "C";
                break;
            }
            case 1: {
                text = "G";
                break;
            }
            case 2: {
                text = "D";
                break;
            }
            case 3: {
                text = "A";
                break;
            }
            case 4: {
                text = "E";
                break;
            }
            case 5: {
                text = "B";
                break;
            }
            case 6: {
                text = "F sharp";
                break;
            }
            case -1: {
                text = "F";
                break;
            }
            case -2: {
                text = "B flat";
                break;
            }
            case -3: {
                text = "E flat";
                break;
            }
            case -4: {
                text = "A flat";
                break;
            }
            case -5: {
                text = "D flat";
                break;
            }
            case -6: {
                text = "G flat";
                break;
            }
        }
        text += " major";
    } else {
        switch (tonality) {
            case 0: {
                text = "a";
                break;
            }
            case 1: {
                text = "e";
                break;
            }
            case 2: {
                text = "b";
                break;
            }
            case 3: {
                text = "f sharp";
                break;
            }
            case 4: {
                text = "c sharp";
                break;
            }
            case 5: {
                text = "g sharp";
                break;
            }
            case 6: {
                text = "d sharp";
                break;
            }
            case -1: {
                text = "d";
                break;
            }
            case -2: {
                text = "g";
                break;
            }
            case -3: {
                text = "c";
                break;
            }
            case -4: {
                text = "f";
                break;
            }
            case -5: {
                text = "b flat";
                break;
            }
            case -6: {
                text = "e flat";
                break;
            }
        }
        text += " minor";
    }
    return text;
}
