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

#include "EventWidget.h"

#include <QBoxLayout>
#include <QComboBox>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QTextEdit>

#include "../MidiEvent/MidiEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../protocol/UndoNames.h"

#include "../MidiEvent/ChannelPressureEvent.h"
#include "../MidiEvent/ControlChangeEvent.h"
#include "../MidiEvent/KeyPressureEvent.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/PitchBendEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/SysExEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/UnknownEvent.h"

#include "DataEditor.h"
#include "TrackChoice.h"
#include "../midi/TrackNames.h"

namespace {
// The shown name of a track in the track field and in its list (one function
// for both, so they always look alike; the list selects by number).
QString trackLabel(MidiTrack *track) {
    return EventWidget::tr("Track %1: %2").arg(QString::number(track->number()), TrackNames::shown(track));
}
} // namespace

QSize EventWidgetDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const {
    EventWidget::EditorField field = static_cast<EventWidget::EditorField>(index.data(Qt::UserRole).toInt());
    if (field == EventWidget::MidiEventData) {
        int min = 80;
        QSize normal = QStyledItemDelegate::sizeHint(option, index);
        if (normal.height() < min) {
            return QSize(0, min);
        }
        return normal;
    } else {
        return QStyledItemDelegate::sizeHint(option, index);
    }
}

QWidget *EventWidgetDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const {
    EventWidget::EditorField field = static_cast<EventWidget::EditorField>(index.data(Qt::UserRole).toInt());

    switch (field) {
        case EventWidget::MidiEventTick: {
            return new QSpinBox(parent);
        }
        case EventWidget::MidiEventTrack: {
            return new QComboBox(parent);
        }
        case EventWidget::MidiEventNote: {
            return new QSpinBox(parent);
        }
        case EventWidget::NoteEventOffTick: {
            return new QSpinBox(parent);
        }
        case EventWidget::NoteEventVelocity: {
            return new QSpinBox(parent);
        }
        case EventWidget::NoteEventDuration: {
            return new QSpinBox(parent);
        }
        case EventWidget::MidiEventChannel: {
            return new QSpinBox(parent);
        }
        case EventWidget::MidiEventValue: {
            return new QSpinBox(parent);
        }
        case EventWidget::ControlChangeControl: {
            return new QComboBox(parent);
        }
        case EventWidget::ProgramChangeProgram: {
            return new QComboBox(parent);
        }
        case EventWidget::KeySignatureKey: {
            return new QComboBox(parent);
        }
        case EventWidget::TimeSignatureNum: {
            return new QSpinBox(parent);
        }
        case EventWidget::TimeSignatureDenom: {
            return new QComboBox(parent);
        }
        case EventWidget::TextType: {
            return new QComboBox(parent);
        }
        case EventWidget::TextText: {
            return new QTextEdit(parent);
        }
        case EventWidget::UnknownType: {
            return new QLineEdit(parent);
        }
        case EventWidget::MidiEventData: {
            return new DataEditor(parent);
        }
    }
    return QStyledItemDelegate::createEditor(parent, option, index);
}

void EventWidgetDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const {
    EventWidget::EditorField field = static_cast<EventWidget::EditorField>(index.data(Qt::UserRole).toInt());

    switch (field) {
        case EventWidget::MidiEventTick: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(INT_MAX);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::MidiEventTrack: {
            // Select by track number (item data), never by comparing the
            // shown texts (Phase 54, REV-I18N I18N-013).
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            QList<QPair<int, QString>> tracks;
            foreach(MidiTrack* track, *(eventWidget->file()->tracks())) {
                tracks.append(qMakePair(track->number(), trackLabel(track)));
            }
            QList<int> selectedTracks;
            foreach(MidiEvent* event, eventWidget->events()) {
                selectedTracks.append(event->track() ? event->track()->number() : -1);
            }
            TrackChoice::fill(box, tracks, TrackChoice::commonTrack(selectedTracks));
            break;
        }
        case EventWidget::MidiEventNote: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(127);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::NoteEventOffTick: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(INT_MAX);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::NoteEventVelocity: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(127);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::NoteEventDuration: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(INT_MAX);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::MidiEventChannel: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            spin->setMaximum(15);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::MidiEventValue: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(0);
            EventWidget::EventType type = eventWidget->type();
            switch (type) {
                case EventWidget::PitchBendEventType: {
                    spin->setMaximum(16383);
                    break;
                }
                case EventWidget::TempoChangeEventType: {
                    spin->setMaximum(1000);
                    break;
                }
                default: {
                    spin->setMaximum(127);
                    break;
                }
            }

            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::ControlChangeControl: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int current = 0;
            for (int i = 0; i < 128; i++) {
                QString name = MidiFile::controlChangeName(i);
                QString text;
                // decided on the English name, shown in the interface language
                if (MidiFile::controlChangeNameEnglish(i) == QLatin1String("undefined")) {
                    text = QString::number(i) + ": ";
                } else {
                    text = QString::number(i) + ": " + name;
                }
                box->addItem(text);
                if (!text.compare(index.data().toString())) {
                    current = i;
                }
            }
            box->setCurrentIndex(current);
            break;
        }
        case EventWidget::ProgramChangeProgram: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int current = 0;
            for (int i = 0; i < 128; i++) {
                QString text = QString::number(i) + ": " + MidiFile::instrumentName(i);
                box->addItem(text);
                if (!text.compare(index.data().toString())) {
                    current = i;
                }
            }
            box->setCurrentIndex(current);
            break;
        }
        case EventWidget::KeySignatureKey: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int current = 0;
            int i = 0;
            foreach(QString key, eventWidget->keyStrings()) {
                box->addItem(key);
                if (!key.compare(index.data().toString())) {
                    current = i;
                }
                i++;
            }
            box->setCurrentIndex(current);
            break;
        }
        case EventWidget::TimeSignatureNum: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            spin->setMinimum(1);
            spin->setMaximum(99);
            if (index.data().canConvert<int>()) {
                spin->setValue(index.data().toInt());
            }
            break;
        }
        case EventWidget::TimeSignatureDenom: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int current = 0;
            for (int p = 0; p < 5; p++) {
                box->addItem(QString::number((int) qPow(2, p)));
                if ((index.data().toInt()) == ((int) qPow(2, p))) {
                    current = p;
                }
            }
            box->setCurrentIndex(current);
            break;
        }
        case EventWidget::TextType: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int current = 0;
            for (int p = 1; p < 8; p++) {
                box->addItem(TextEvent::textTypeString(p));
                if (!index.data().toString().compare(TextEvent::textTypeString(p))) {
                    current = p - 1;
                }
            }
            box->setCurrentIndex(current);
            break;
        }
        case EventWidget::TextText: {
            QTextEdit *edit = dynamic_cast<QTextEdit *>(editor);
            if (index.data().canConvert<QString>()) {
                edit->setPlainText(index.data().toString());
            }
            break;
        }
        case EventWidget::UnknownType: {
            QLineEdit *edit = dynamic_cast<QLineEdit *>(editor);
            edit->setInputMask("HH");
            if (index.data().canConvert<QString>()) {
                edit->setText(index.data().toString().right(2));
            }
            break;
        }
        case EventWidget::MidiEventData: {
            DataEditor *edit = dynamic_cast<DataEditor *>(editor);
            if (index.data(Qt::UserRole + 2).canConvert<QByteArray>()) {
                edit->setData(index.data(Qt::UserRole + 2).toByteArray());
            }
            break;
        }
    }
}

void EventWidgetDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const {
    EventWidget::EditorField field = static_cast<EventWidget::EditorField>(index.data(Qt::UserRole).toInt());

    // set values
    // UserRole + 1 holds the field's English label: every field has a whole
    // undo name of its own, English for peers and the shared history file.
    eventWidget->file()->protocol()->startNewAction(UndoNames::editedField(index.data(Qt::UserRole + 1).toString()));
    switch (field) {
        case EventWidget::MidiEventTick: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    if (spin->value() >= noteOn->offEvent()->midiTime()) {
                        noteOn->offEvent()->setMidiTime(spin->value() + 10);
                    }
                }
                event->setMidiTime(spin->value());
            }

            break;
        }
        case EventWidget::MidiEventTrack: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            MidiTrack *track = eventWidget->file()->track(box->currentIndex());
            foreach(MidiEvent* event, eventWidget->events()) {
                MidiTrack *oldTrack = event->track();
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    noteOn->offEvent()->setTrack(track);
                }
                event->setTrack(track);

                TextEvent *text = dynamic_cast<TextEvent *>(event);
                if (text) {
                    if (text->type() == TextEvent::TRACKNAME) {
                        oldTrack->setNameEvent(0);
                        text->track()->setNameEvent(text);
                    }
                }
            }
            break;
        }
        case EventWidget::MidiEventNote: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    noteOn->setNote(spin->value());
                }
                KeyPressureEvent *key = dynamic_cast<KeyPressureEvent *>(event);
                if (key) {
                    key->setNote(spin->value());
                }
            }
            break;
        }
        case EventWidget::NoteEventOffTick: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    noteOn->offEvent()->setMidiTime(spin->value());
                }
            }
            break;
        }
        case EventWidget::NoteEventVelocity: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    noteOn->setVelocity(spin->value());
                }
            }
            break;
        }
        case EventWidget::NoteEventDuration: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                NoteOnEvent *noteOn = dynamic_cast<NoteOnEvent *>(event);
                if (noteOn) {
                    noteOn->offEvent()->setMidiTime(noteOn->midiTime() + spin->value());
                }
            }
            break;
        }
        case EventWidget::MidiEventChannel: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* ev, eventWidget->events()) {
                ev->moveToChannel(spin->value());
            }
            break;
        }
        case EventWidget::MidiEventValue: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                ChannelPressureEvent *ch = dynamic_cast<ChannelPressureEvent *>(event);
                if (ch) {
                    ch->setValue(spin->value());
                }
                ControlChangeEvent *ctrl = dynamic_cast<ControlChangeEvent *>(event);
                if (ctrl) {
                    ctrl->setValue(spin->value());
                }
                KeyPressureEvent *key = dynamic_cast<KeyPressureEvent *>(event);
                if (key) {
                    key->setValue(spin->value());
                }
                PitchBendEvent *pitch = dynamic_cast<PitchBendEvent *>(event);
                if (pitch) {
                    pitch->setValue(spin->value());
                }
                TempoChangeEvent *tempo = dynamic_cast<TempoChangeEvent *>(event);
                if (tempo) {
                    tempo->setBeats(spin->value());
                }
            }
            break;
        }
        case EventWidget::ControlChangeControl: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                ControlChangeEvent *c = dynamic_cast<ControlChangeEvent *>(event);
                if (c) {
                    c->setControl(box->currentIndex());
                }
            }
            break;
        }
        case EventWidget::ProgramChangeProgram: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                ProgChangeEvent *c = dynamic_cast<ProgChangeEvent *>(event);
                if (c) {
                    c->setProgram(box->currentIndex());
                }
            }
            break;
        }
        case EventWidget::KeySignatureKey: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            int tonality;
            bool minor;
            eventWidget->getKey(box->currentIndex(), &tonality, &minor);

            foreach(MidiEvent* event, eventWidget->events()) {
                KeySignatureEvent *c = dynamic_cast<KeySignatureEvent *>(event);
                if (c) {
                    c->setTonality(tonality);
                    c->setMinor(minor);
                }
            }
            break;
        }
        case EventWidget::TimeSignatureNum: {
            QSpinBox *spin = dynamic_cast<QSpinBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                TimeSignatureEvent *ev = dynamic_cast<TimeSignatureEvent *>(event);
                if (ev) {
                    ev->setNumerator(spin->value());
                }
            }
            break;
        }
        case EventWidget::TimeSignatureDenom: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                TimeSignatureEvent *c = dynamic_cast<TimeSignatureEvent *>(event);
                if (c) {
                    c->setDenominator(box->currentIndex());
                }
            }
            break;
        }
        case EventWidget::TextType: {
            QComboBox *box = dynamic_cast<QComboBox *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                TextEvent *c = dynamic_cast<TextEvent *>(event);
                if (c) {
                    int oldType = c->type();
                    int newType = box->currentIndex() + 1;
                    c->setType(newType);
                    if ((oldType == TextEvent::TRACKNAME) && (oldType != newType)) {
                        event->track()->setNameEvent(0);
                    }
                    if ((newType == TextEvent::TRACKNAME) && (oldType != newType)) {
                        event->track()->setNameEvent(c);
                    }
                    TextEvent::setTypeForNewEvents(newType);
                }
            }
            break;
        }
        case EventWidget::TextText: {
            QTextEdit *ed = dynamic_cast<QTextEdit *>(editor);
            foreach(MidiEvent* event, eventWidget->events()) {
                TextEvent *c = dynamic_cast<TextEvent *>(event);
                if (c) {
                    c->setText(ed->toPlainText());
                }
            }
            break;
        }
        case EventWidget::UnknownType: {
            QLineEdit *edit = dynamic_cast<QLineEdit *>(editor);
            bool ok;
            int type = edit->text().toInt(&ok, 16);
            QMap<int, QString> registeredTypes = MidiEvent::knownMetaTypes();

            if (registeredTypes.keys().contains(type)) {
                QMessageBox::warning(eventWidget, tr("Error"),
                                     //: %1 is the event type's name as the MIDI file names it (English, e.g. "Text Event")
                                     tr("The entered type refers to known Meta Event (%1)").arg(registeredTypes.value(type)));
                eventWidget->file()->protocol()->endAction();
                return;
            }

            foreach(MidiEvent* event, eventWidget->events()) {
                UnknownEvent *c = dynamic_cast<UnknownEvent *>(event);
                if (c) {
                    c->setType(type);
                }
            }
            break;
        }
        case EventWidget::MidiEventData: {
            DataEditor *edit = dynamic_cast<DataEditor *>(editor);
            QByteArray data = edit->data();
            if (eventWidget->type() == EventWidget::SystemExclusiveEventType) {
                if (data.contains((unsigned char) 0xF7)) {
                    QMessageBox::warning(eventWidget, tr("Error"), QString(tr("The data must not contain byte 0xF7 (End of SysEx)")));
                    eventWidget->file()->protocol()->endAction();
                    return;
                }
            }
            foreach(MidiEvent* event, eventWidget->events()) {
                UnknownEvent *c = dynamic_cast<UnknownEvent *>(event);
                if (c) {
                    c->setData(data);
                }
                SysExEvent *s = dynamic_cast<SysExEvent *>(event);
                if (s) {
                    s->setData(data);
                }
            }

            break;
        }
    }
    eventWidget->file()->protocol()->endAction();

    // refresh model
    if (field != EventWidget::MidiEventData) {
        model->setData(index, eventWidget->fieldContent(field));
    } else {
        DataEditor *edit = dynamic_cast<DataEditor *>(editor);
        QByteArray data = edit->data();
        model->setData(index, data, Qt::UserRole + 2);
        model->setData(index, EventWidget::dataToString(data));
    }
}

EventWidget::EventWidget(QWidget *parent)
    : QTableWidget(0, 2, parent) {
    _file = 0;

    QHeaderView *headerView = new QHeaderView(Qt::Horizontal, this);
    setHorizontalHeader(headerView);
    headerView->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    headerView->setSectionResizeMode(1, QHeaderView::Stretch);

    QStringList headers;
    headers.append(tr("Property"));
    headers.append(tr("Value"));
    setHorizontalHeaderLabels(headers);

    verticalHeader()->setVisible(false);

    setEditTriggers(QAbstractItemView::DoubleClicked
                    | QAbstractItemView::SelectedClicked);
    setSelectionBehavior(QAbstractItemView::SelectRows);

    setItemDelegate(new EventWidgetDelegate(this));
}

void EventWidget::setFile(MidiFile *file) {
    _file = file;
    _events.clear();
    emit selectionChanged(_events.count() > 0);
    reload();
}

MidiFile *EventWidget::file() {
    return _file;
}

void EventWidget::setEvents(QList<MidiEvent *> events) {
    _events = events;
    emit selectionChanged(_events.count() > 0);
}

QList<MidiEvent *> EventWidget::events() {
    return _events;
}

void EventWidget::removeEvent(MidiEvent *event) {
    _events.removeAll(event);
    emit selectionChanged(_events.count() > 0);
}

void EventWidget::reload() {
    clear();

    QStringList headers;
    headers.append(tr("Property"));
    headers.append(tr("Value"));
    setHorizontalHeaderLabels(headers);

    if (_events.isEmpty()) {
        setRowCount(0);
        return;
    }

    // compute type to display
    _currentType = computeType();
    // English labels (getFields()): shown translated, kept in English for the
    // undo step name.
    QList<QPair<QString, EditorField> > fields = getFields();
    setRowCount(fields.size() + 1);

    int row = 0;

    // display type
    QTableWidgetItem *typeLabel = new QTableWidgetItem(tr("Type"));
    typeLabel->setFlags(Qt::ItemIsEnabled);
    QTableWidgetItem *type = new QTableWidgetItem(eventType());
    type->setFlags(Qt::ItemIsEnabled);
    setItem(row, 0, typeLabel);
    setItem(row++, 1, type);

    typedef QPair<QString, EditorField> FieldPair;
    foreach(FieldPair pair, fields) {
        QTableWidgetItem *label = new QTableWidgetItem(tr(pair.first.toLatin1().constData()));
        label->setFlags(Qt::ItemIsEnabled);
        //label->setTextAlignment(Qt::Align);
        setItem(row, 0, label);

        QTableWidgetItem *value = new QTableWidgetItem;
        value->setData(0, fieldContent(pair.second));
        value->setData(Qt::UserRole, QVariant(pair.second));
        value->setData(Qt::UserRole + 1, QVariant(pair.first));
        if (pair.second == MidiEventData) {
            value->setData(Qt::UserRole + 2, value->data(0));
            value->setData(0, dataToString(value->data(Qt::UserRole + 2).toByteArray()));
        }
        setItem(row++, 1, value);
    }

    resizeRowsToContents();
}

EventWidget::EventType EventWidget::computeType() {
    EventType type = MidiEventType;
    bool inited = false;
    foreach(MidiEvent* event, _events) {
        if (dynamic_cast<ChannelPressureEvent *>(event)) {
            if (!inited) {
                type = ChannelPressureEventType;
            } else if (type != ChannelPressureEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<ControlChangeEvent *>(event)) {
            if (!inited) {
                type = ControlChangeEventType;
            } else if (type != ControlChangeEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<KeyPressureEvent *>(event)) {
            if (!inited) {
                type = KeyPressureEventType;
            } else if (type != KeyPressureEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<KeySignatureEvent *>(event)) {
            if (!inited) {
                type = KeySignatureEventType;
            } else if (type != KeySignatureEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<NoteOnEvent *>(event)) {
            if (!inited) {
                type = NoteEventType;
            } else if (type != NoteEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<PitchBendEvent *>(event)) {
            if (!inited) {
                type = PitchBendEventType;
            } else if (type != PitchBendEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<ProgChangeEvent *>(event)) {
            if (!inited) {
                type = ProgramChangeEventType;
            } else if (type != ProgramChangeEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<SysExEvent *>(event)) {
            if (!inited) {
                type = SystemExclusiveEventType;
            } else if (type != SystemExclusiveEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<TempoChangeEvent *>(event)) {
            if (!inited) {
                type = TempoChangeEventType;
            } else if (type != TempoChangeEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<TextEvent *>(event)) {
            if (!inited) {
                type = TextEventType;
            } else if (type != TextEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<TimeSignatureEvent *>(event)) {
            if (!inited) {
                type = TimeSignatureEventType;
            } else if (type != TimeSignatureEventType) {
                return MidiEventType;
            }
        } else if (dynamic_cast<UnknownEvent *>(event)) {
            if (!inited) {
                type = UnknownEventType;
            } else if (type != UnknownEventType) {
                return MidiEventType;
            }
        }
        inited = true;
    }
    return type;
}

QString EventWidget::eventType() {
    switch (_currentType) {
        case MidiEventType: {
            return tr("Midi Event");
        }
        case ChannelPressureEventType: {
            return tr("Channel Pressure Event");
        }
        case ControlChangeEventType: {
            return tr("Control Change Event");
        }
        case KeyPressureEventType: {
            return tr("Key Pressure Event");
        }
        case KeySignatureEventType: {
            return tr("Key Signature Event");
        }
        case NoteEventType: {
            return tr("Note On/Off Event");
        }
        case PitchBendEventType: {
            return tr("Pitch Bend Event");
        }
        case ProgramChangeEventType: {
            return tr("Program Change Event");
        }
        case SystemExclusiveEventType: {
            return tr("Sysex Event");
        }
        case TempoChangeEventType: {
            return tr("Tempo Change Event");
        }
        case TextEventType: {
            return tr("Text Event");
        }
        case TimeSignatureEventType: {
            return tr("Time Signature Event");
        }
        case UnknownEventType: {
            return tr("Unknown Event");
        }
    }

    return tr("Midi Event");
}

QList<QPair<QString, EventWidget::EditorField> > EventWidget::getFields() {
    QList<QPair<QString, EditorField> > fields;
    fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("On Tick")), MidiEventTick));

    switch (_currentType) {
        case ChannelPressureEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Value")), MidiEventValue));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }
        case ControlChangeEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Control")), ControlChangeControl));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Value")), MidiEventValue));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }
        case KeyPressureEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Note")), MidiEventNote));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Value")), MidiEventValue));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }
        case KeySignatureEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Key")), KeySignatureKey));
            break;
        }
        case NoteEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Off Tick")), NoteEventOffTick));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Duration")), NoteEventDuration));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Note")), MidiEventNote));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Velocity")), NoteEventVelocity));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }

        case PitchBendEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Value")), MidiEventValue));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }
        case ProgramChangeEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Program")), ProgramChangeProgram));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Channel")), MidiEventChannel));
            break;
        }
        case SystemExclusiveEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Data")), MidiEventData));
            break;
        }
        case TempoChangeEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Tempo")), MidiEventValue));
            break;
        }
        case TextEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Type")), TextType));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Text")), TextText));
            break;
        }
        case TimeSignatureEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Numerator")), TimeSignatureNum));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Denominator")), TimeSignatureDenom));
            break;
        }
        case UnknownEventType: {
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Type")), UnknownType));
            fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Data")), MidiEventData));
            break;
        }
    }
    fields.append(QPair<QString, EditorField>(QString::fromLatin1(QT_TR_NOOP("Track")), MidiEventTrack));
    return fields;
}

QVariant EventWidget::fieldContent(EditorField field) {
    switch (field) {
        case MidiEventTick: {
            int tick = -1;
            foreach(MidiEvent* event, _events) {
                if (tick == -1) {
                    tick = event->midiTime();
                } else if (tick != event->midiTime()) {
                    return QVariant("");
                }
            }
            return QVariant(tick);
        }
        case MidiEventTrack: {
            MidiTrack *track = 0;
            foreach(MidiEvent* event, _events) {
                if (!track) {
                    track = event->track();
                } else if (track != event->track()) {
                    return QVariant("");
                }
            }
            if (!track) {
                return QVariant("");
            }
            return QVariant(trackLabel(track));
        }
        case MidiEventNote: {
            int note = -1;
            foreach(MidiEvent* event, _events) {
                NoteOnEvent *onEvent = dynamic_cast<NoteOnEvent *>(event);
                if (onEvent) {
                    if (note == -1) {
                        note = onEvent->note();
                    } else if (note != onEvent->note()) {
                        return QVariant("");
                    }
                }
                KeyPressureEvent *key = dynamic_cast<KeyPressureEvent *>(event);
                if (key) {
                    if (note == -1) {
                        note = key->note();
                    } else if (note != key->note()) {
                        return QVariant("");
                    }
                }
            }
            if (note < 0) {
                return QVariant("");
            }
            return QVariant(note);
        }
        case NoteEventOffTick: {
            int off = -1;
            foreach(MidiEvent* event, _events) {
                NoteOnEvent *onEvent = dynamic_cast<NoteOnEvent *>(event);
                if (!onEvent) {
                    continue;
                }
                if (off == -1) {
                    off = onEvent->offEvent()->midiTime();
                } else if (off != onEvent->offEvent()->midiTime()) {
                    return QVariant("");
                }
            }
            if (off < 0) {
                return QVariant("");
            }
            return QVariant(off);
        }
        case NoteEventVelocity: {
            int velocity = -1;
            foreach(MidiEvent* event, _events) {
                NoteOnEvent *onEvent = dynamic_cast<NoteOnEvent *>(event);
                if (!onEvent) {
                    continue;
                }
                if (velocity == -1) {
                    velocity = onEvent->velocity();
                } else if (velocity != onEvent->velocity()) {
                    return QVariant("");
                }
            }
            if (velocity < 0) {
                return QVariant("");
            }
            return QVariant(velocity);
        }
        case NoteEventDuration: {
            int duration = -1;
            foreach(MidiEvent* event, _events) {
                NoteOnEvent *onEvent = dynamic_cast<NoteOnEvent *>(event);
                if (!onEvent) {
                    continue;
                }
                if (duration == -1) {
                    duration = onEvent->offEvent()->midiTime() - onEvent->midiTime();
                } else if (duration != onEvent->offEvent()->midiTime() - onEvent->midiTime()) {
                    return QVariant("");
                }
            }
            if (duration < 0) {
                return QVariant("");
            }
            return QVariant(duration);
        }
        case MidiEventChannel: {
            int channel = -1;
            foreach(MidiEvent* event, _events) {
                if (channel == -1) {
                    channel = event->channel();
                } else if (channel != event->channel()) {
                    return QVariant("");
                }
            }
            if (channel < 0) {
                return QVariant("");
            }
            return QVariant(channel);
        }

        case MidiEventValue: {
            int value = -1;
            foreach(MidiEvent* event, _events) {
                {
                    ChannelPressureEvent *ev = dynamic_cast<ChannelPressureEvent *>(event);
                    if (ev) {
                        if (value == -1) {
                            value = ev->value();
                        } else if (value != ev->value()) {
                            return QVariant("");
                        }
                    }
                }
                {
                    ControlChangeEvent *ev = dynamic_cast<ControlChangeEvent *>(event);
                    if (ev) {
                        if (value == -1) {
                            value = ev->value();
                        } else if (value != ev->value()) {
                            return QVariant("");
                        }
                    }
                }
                {
                    KeyPressureEvent *ev = dynamic_cast<KeyPressureEvent *>(event);
                    if (ev) {
                        if (value == -1) {
                            value = ev->value();
                        } else if (value != ev->value()) {
                            return QVariant("");
                        }
                    }
                }
                {
                    PitchBendEvent *ev = dynamic_cast<PitchBendEvent *>(event);
                    if (ev) {
                        if (value == -1) {
                            value = ev->value();
                        } else if (value != ev->value()) {
                            return QVariant("");
                        }
                    }
                }
                {
                    TempoChangeEvent *ev = dynamic_cast<TempoChangeEvent *>(event);
                    if (ev) {
                        if (value == -1) {
                            value = ev->beatsPerQuarter();
                        } else if (value != ev->beatsPerQuarter()) {
                            return QVariant("");
                        }
                    }
                }
            }
            if (value < 0) {
                return QVariant("");
            }
            return QVariant(value);
        }
        case ControlChangeControl: {
            int control = -1;
            foreach(MidiEvent* event, _events) {
                ControlChangeEvent *ev = dynamic_cast<ControlChangeEvent *>(event);
                if (ev) {
                    if (control == -1) {
                        control = ev->control();
                    } else if (control != ev->control()) {
                        return QVariant("");
                    }
                }
            }
            if (control < 0) {
                return QVariant("");
            }
            QString name = MidiFile::controlChangeName(control);
            if (MidiFile::controlChangeNameEnglish(control) == QLatin1String("undefined")) {
                return QVariant(QString::number(control) + ": ");
            }
            return QVariant(QString::number(control) + ": " + name);
        }
        case ProgramChangeProgram: {
            int program = -1;
            foreach(MidiEvent* event, _events) {
                ProgChangeEvent *ev = dynamic_cast<ProgChangeEvent *>(event);
                if (ev) {
                    if (program == -1) {
                        program = ev->program();
                    } else if (program != ev->program()) {
                        return QVariant("");
                    }
                }
            }
            if (program < 0) {
                return QVariant("");
            }
            return QVariant(QString::number(program) + ": " + MidiFile::instrumentName(program));
        }
        case KeySignatureKey: {
            int key = -1;
            foreach(MidiEvent* event, _events) {
                KeySignatureEvent *ev = dynamic_cast<KeySignatureEvent *>(event);
                if (ev) {
                    if (key == -1) {
                        key = keyIndex(ev->tonality(), ev->minor());
                    } else if (key != keyIndex(ev->tonality(), ev->minor())) {
                        return QVariant("");
                    }
                }
            }
            if (key < 0) {
                return QVariant("");
            }
            // A file may carry any sf byte and keyIndex() is unbounded, so bound the
            // index - indexing the key list directly ran off its end for large sf.
            QStringList keys = keyStrings();
            if (key >= keys.size()) {
                return QVariant("");
            }
            return QVariant(keys.at(key));
        }
        case TimeSignatureNum: {
            int n = -1;
            foreach(MidiEvent* event, _events) {
                TimeSignatureEvent *ev = dynamic_cast<TimeSignatureEvent *>(event);
                if (ev) {
                    if (n == -1) {
                        n = ev->num();
                    } else if (n != ev->num()) {
                        return QVariant("");
                    }
                }
            }
            if (n < 0) {
                return QVariant("");
            }
            return QVariant(n);
        }
        case TimeSignatureDenom: {
            int n = -1;
            foreach(MidiEvent* event, _events) {
                TimeSignatureEvent *ev = dynamic_cast<TimeSignatureEvent *>(event);
                if (ev) {
                    if (n == -1) {
                        n = ev->denom();
                    } else if (n != ev->denom()) {
                        return QVariant("");
                    }
                }
            }
            if (n < 0) {
                return QVariant("");
            }
            return QVariant((int) qPow(2, n));
        }
        case TextType: {
            int n = -1;
            foreach(MidiEvent* event, _events) {
                TextEvent *ev = dynamic_cast<TextEvent *>(event);
                if (ev) {
                    if (n == -1) {
                        n = ev->type();
                    } else if (n != ev->type()) {
                        return QVariant("");
                    }
                }
            }
            if (n < 0) {
                return QVariant("");
            }
            return QVariant(TextEvent::textTypeString(n));
        }
        case TextText: {
            bool inited = false;
            QString n = "";
            foreach(MidiEvent* event, _events) {
                TextEvent *ev = dynamic_cast<TextEvent *>(event);
                if (ev) {
                    if (!inited) {
                        n = ev->text();
                    } else if (n.compare(ev->text())) {
                        return QVariant("");
                    }
                }
                inited = true;
            }
            if (!inited) {
                return QVariant("");
            }
            return QVariant(n);
        }
        case UnknownType: {
            int n = -1;
            foreach(MidiEvent* event, _events) {
                UnknownEvent *ev = dynamic_cast<UnknownEvent *>(event);
                if (ev) {
                    if (n == -1) {
                        n = ev->type();
                    } else if (n != ev->type()) {
                        return QVariant("");
                    }
                }
            }
            if (n < 0) {
                return QVariant("");
            }
            QString s = QString::asprintf("%02X", n);
            s = "0x" + s;
            return QVariant(s);
        }
        case MidiEventData: {
            QByteArray data;
            bool inited = false;
            foreach(MidiEvent* event, _events) {
                UnknownEvent *ev = dynamic_cast<UnknownEvent *>(event);
                if (ev) {
                    if (!inited) {
                        data = ev->data();
                    } else if (data != ev->data()) {
                        return QVariant("");
                    }
                }
                SysExEvent *sys = dynamic_cast<SysExEvent *>(event);
                if (sys) {
                    if (!inited) {
                        data = sys->data();
                    } else if (data != sys->data()) {
                        return QVariant("");
                    }
                }
                inited = true;
            }
            if (!inited) {
                return QVariant("");
            }
            return QVariant(data);
        }
    }
    return QVariant("");
}

// SMF allows sf = -7..+7, but KeySignatureEvent::displayName() only names -6..+6 and
// would return a rootless " major"/" minor" for the outer two - name them here so
// every entry of the key list stays unique and selectable.
static QString keySignatureName(int tonality, bool minor) {
    if (tonality == 7) {
        return KeySignatureEvent::shownKeyName(minor ? QStringLiteral("a sharp minor") : QStringLiteral("C sharp major"));
    }
    if (tonality == -7) {
        return KeySignatureEvent::shownKeyName(minor ? QStringLiteral("a flat minor") : QStringLiteral("C flat major"));
    }
    return KeySignatureEvent::displayName(tonality, minor);
}

QStringList EventWidget::keyStrings() {
    // 15 major entries (tonality -7..7), then 15 minor ones. The list used to stop at
    // +-6, so the legal outer keys had no entry at all and keyIndex() ran past its end.
    QStringList list;
    for (int i = -7; i <= 7; i++) {
        list.append(keySignatureName(i, false));
    }
    for (int i = -7; i <= 7; i++) {
        list.append(keySignatureName(i, true));
    }
    return list;
}

int EventWidget::keyIndex(int tonality, bool minor) {
    int center = 7;
    if (minor) {
        center = 22;
    }
    return center + tonality;
}

void EventWidget::getKey(int index, int *tonality, bool *minor) {
    // The first minor entry is index 15, so the boundary is >= - a strict > decoded
    // it as a major key and silently rewrote the chosen key signature.
    if (index >= 15) {
        *minor = true;
        index -= 15;
    } else {
        *minor = false;
    }
    *tonality = index - 7;
}

QString EventWidget::dataToString(QByteArray data) {
    QString s;
    foreach(unsigned char b, data) {
        QString t = QString::asprintf("%02X", b);
        s = s + "0x" + t + "\n";
    }
    return s.trimmed();
}

void EventWidget::reportSelectionChangedByTool() {
    emit selectionChangedByTool(_events.count() > 0);
}
