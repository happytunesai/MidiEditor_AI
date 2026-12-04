#include "TranscribeCheckDialog.h"

#include "TranscribeService.h"
#include "TranscribeTools.h"

#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace {

// documentLaterFrom of a comparison (TranscribeCheck) is a code that the AI
// reads as well: decided on as a code, shown through a label of its own -
// never translated where it is made (Phase 54, D5).
QString offsetSourceLabel(const QString &from) {
    if (from == QLatin1String("argument")) {
        //: where the shift of the document came from: given in the dialog (or by the AI)
        return TranscribeCheckDialog::tr("argument");
    }
    if (from == QLatin1String("the file's marker")) {
        //: where the shift of the document came from: a marker stored in the MIDI file
        return TranscribeCheckDialog::tr("the file's marker");
    }
    if (from == QLatin1String("estimated from the notes")) {
        //: where the shift of the document came from
        return TranscribeCheckDialog::tr("estimated from the notes");
    }
    return from;
}

} // namespace

TranscribeCheckDialog::TranscribeCheckDialog(MainWindow *mainWindow, QWidget *parent)
    : QDialog(parent), _mainWindow(mainWindow) {
    setWindowTitle(tr("Check Against the Recording"));
    // not modal: the notes it names are looked at in the editor while it is open
    setModal(false);
    setAttribute(Qt::WA_DeleteOnClose);
    buildUi();
    updateUi();
}

TranscribeCheckDialog::~TranscribeCheckDialog() {
    // the listening ends with the window (the service does not wait for its worker)
    for (const QMetaObject::Connection &c : _progressConnections) QObject::disconnect(c);
    if (_cancel) _cancel();
}

void TranscribeCheckDialog::buildUi() {
    auto *root = new QVBoxLayout(this);

    _documentLabel = new QLabel(this);
    _documentLabel->setWordWrap(true);
    root->addWidget(_documentLabel);

    auto *form = new QFormLayout();
    auto *recordingRow = new QHBoxLayout();
    _recording = new QLineEdit(this);
    _recording->setToolTip(tr("The recording the document is checked against. Empty: the one transcribed or "
                              "checked last."));
    auto *browse = new QPushButton(tr("Browse..."), this);
    connect(browse, &QPushButton::clicked, this, &TranscribeCheckDialog::browse);
    recordingRow->addWidget(_recording, 1);
    recordingRow->addWidget(browse);
    form->addRow(tr("Recording:"), recordingRow);

    _readings = new QSpinBox(this);
    _readings->setRange(1, TranscribeService::kMaxReadings);
    _readings->setValue(3);
    _readings->setToolTip(tr("How often the model reads the recording, cut at other places each time. Readings that "
                             "exist from this session are used again; each new one takes as long as a "
                             "transcription. One reading misses about half of the notes."));
    connect(_readings, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { updateUi(); });
    form->addRow(tr("Readings:"), _readings);

    auto *scopeRow = new QHBoxLayout();
    _from = new QSpinBox(this);
    _from->setRange(0, 100000);
    //: the "from" measure field at its lowest value: from the start of the song ("Measures start to end")
    _from->setSpecialValueText(tr("start"));
    _to = new QSpinBox(this);
    _to->setRange(0, 100000);
    //: the "to" measure field at its lowest value: up to the end of the song ("Measures start to end")
    _to->setSpecialValueText(tr("end"));
    scopeRow->addWidget(new QLabel(tr("Measures"), this));
    scopeRow->addWidget(_from);
    //: between the two measure fields: "Measures 3 to 8"
    scopeRow->addWidget(new QLabel(tr("to"), this));
    scopeRow->addWidget(_to);
    scopeRow->addStretch(1);
    form->addRow(tr("Scope:"), scopeRow);
    _track = new QComboBox(this);
    form->addRow(tr("Track:"), _track);

    _tolerance = new QSpinBox(this);
    _tolerance->setRange(20, 400);
    _tolerance->setValue(80);
    _tolerance->setSuffix(tr(" ms"));
    _tolerance->setToolTip(tr("How far a note's start may be from where a reading heard it. A transcription snapped "
                              "to the grid here gets the extra room by itself."));
    form->addRow(tr("Tolerance:"), _tolerance);
    _anyOctave = new QCheckBox(tr("A note counts in any octave (for arrangements that moved parts)"), this);
    form->addRow(QString(), _anyOctave);

    auto *shiftRow = new QHBoxLayout();
    _shiftKnown = new QCheckBox(tr("The document is later than the recording by"), this);
    _shiftKnown->setToolTip(tr("Off: the shift a transcription made here notes in its file, or else the one that "
                               "fits the notes best."));
    _shift = new QDoubleSpinBox(this);
    _shift->setRange(-600.0, 600.0);
    _shift->setDecimals(3);
    _shift->setSingleStep(0.01);
    _shift->setSuffix(tr(" s"));
    connect(_shiftKnown, &QCheckBox::toggled, this, [this]() { updateUi(); });
    shiftRow->addWidget(_shiftKnown);
    shiftRow->addWidget(_shift);
    shiftRow->addStretch(1);
    form->addRow(QString(), shiftRow);
    root->addLayout(form);

    auto *edits = new QGroupBox(tr("Clean up (one undo step)"), this);
    auto *editForm = new QFormLayout(edits);
    auto *removeRow = new QHBoxLayout();
    _remove = new QCheckBox(tr("Remove the notes in scope that fewer readings have than"), edits);
    _removeBelow = new QSpinBox(edits);
    _removeBelow->setRange(1, TranscribeService::kMaxReadings);
    _removeBelow->setValue(1);
    _removeBelow->setToolTip(tr("1 = the notes no reading has"));
    removeRow->addWidget(_remove);
    removeRow->addWidget(_removeBelow);
    removeRow->addStretch(1);
    editForm->addRow(removeRow);
    auto *addRow = new QHBoxLayout();
    _add = new QCheckBox(tr("Add the missing notes in scope that at least this many readings heard:"), edits);
    _addFrom = new QSpinBox(edits);
    _addFrom->setRange(1, TranscribeService::kMaxReadings);
    _addFrom->setValue(2);
    addRow->addWidget(_add);
    addRow->addWidget(_addFrom);
    addRow->addStretch(1);
    editForm->addRow(addRow);
    connect(_remove, &QCheckBox::toggled, this, [this]() { updateUi(); });
    connect(_add, &QCheckBox::toggled, this, [this]() { updateUi(); });
    root->addWidget(edits);

    auto *buttons = new QHBoxLayout();
    _check = new QPushButton(tr("Check"), this);
    _check->setDefault(true);
    connect(_check, &QPushButton::clicked, this, &TranscribeCheckDialog::start);
    _stop = new QPushButton(tr("Cancel Listening"), this);
    connect(_stop, &QPushButton::clicked, this, [this]() {
        if (_cancel) {
            _cancel();
            _cancel = nullptr;
        }
        for (const QMetaObject::Connection &c : _progressConnections) QObject::disconnect(c);
        _progressConnections.clear();
        _progress->setValue(0);
        setStatus(tr("Listening to the recording was cancelled."));
        updateUi();
    });
    auto *close = new QPushButton(tr("Close"), this);
    connect(close, &QPushButton::clicked, this, &TranscribeCheckDialog::reject);
    buttons->addWidget(_check, 1);
    buttons->addWidget(_stop);
    buttons->addWidget(close);
    root->addLayout(buttons);

    _progress = new QProgressBar(this);
    _progress->setRange(0, 100);
    _progress->setTextVisible(false);
    _progress->setMaximumHeight(8);
    root->addWidget(_progress);
    _status = new QLabel(this);
    _status->setWordWrap(true);
    _status->setTextFormat(Qt::RichText);   // setStatus() passes escaped text
    root->addWidget(_status);
    _report = new QTextBrowser(this);
    _report->setOpenLinks(false);
    _report->setMinimumHeight(220);
    root->addWidget(_report, 1);
    resize(560, 640);
}

void TranscribeCheckDialog::setTarget(MidiFile *document, int fromMeasure, int toMeasure, int trackIndex) {
    if (isRunning()) return;
    if (_document) disconnect(_document.data(), &QObject::destroyed, this, nullptr);
    _document = document;
    // Its tab closed while the window is open: said at once, and Check goes off. (Queued:
    // the document is still being torn down when it says so.)
    if (document)
        connect(document, &QObject::destroyed, this, [this]() {
            if (!isRunning()) setStatus(tr("The document was closed."), true);
            updateUi();
        }, Qt::QueuedConnection);
    _from->setValue(qMax(0, fromMeasure));
    _to->setValue(qMax(0, toMeasure));
    fillTracks(trackIndex);
    // the recording heard last, or the one the last transcription was made from
    if (_recording->text().trimmed().isEmpty()) {
        TranscribeService *service = TranscribeService::instance();
        QString path = service->evidence().audioPath;
        if (path.isEmpty()) path = service->lastResult().request.audioPath;
        _recording->setText(path);
    }
    _report->clear();
    setStatus(QString());
    updateUi();
}

void TranscribeCheckDialog::fillTracks(int trackIndex) {
    _track->clear();
    _track->addItem(tr("Every track"), -1);
    if (!_document) return;
    for (MidiTrack *track : *_document->tracks()) {
        if (!track) continue;
        const QString name = track->name().isEmpty() ? tr("(unnamed)") : track->name();
        _track->addItem(tr("%1: %2").arg(track->number()).arg(name), track->number());
    }
    const int at = _track->findData(trackIndex);
    _track->setCurrentIndex(at >= 0 ? at : 0);
}

void TranscribeCheckDialog::browse() {
    const QString start = _recording->text().trimmed().isEmpty() ? QString()
                                                                  : QFileInfo(_recording->text().trimmed()).absolutePath();
    const QString path = QFileDialog::getOpenFileName(this, tr("Recording to Check Against"), start,
                                                      TranscribeService::fileFilter());
    if (!path.isEmpty()) _recording->setText(path);
}

void TranscribeCheckDialog::updateUi() {
    const bool running = isRunning();
    const bool alive = !_document.isNull();
    QString name;
    if (alive && _mainWindow) name = MainWindow::documentTitleDisplay(_mainWindow->documentShownTitle(_document));
    _documentLabel->setText(alive ? tr("Document: <b>%1</b>").arg(name.toHtmlEscaped())
                                  : tr("<b>The document was closed.</b>"));
    const int readings = _readings->value();
    _removeBelow->setMaximum(readings);
    _addFrom->setMaximum(readings);
    _removeBelow->setEnabled(_remove->isChecked() && !running);
    _addFrom->setEnabled(_add->isChecked() && !running);
    _shift->setEnabled(_shiftKnown->isChecked() && !running);
    _check->setText(_remove->isChecked() || _add->isChecked() ? tr("Check and Clean Up") : tr("Check"));
    _check->setEnabled(alive && !running);
    _stop->setEnabled(running);
    for (QWidget *w : QList<QWidget *>{_recording, _readings, _from, _to, _track, _tolerance, _anyOctave, _shiftKnown,
                                       _remove, _add})
        w->setEnabled(!running);
}

void TranscribeCheckDialog::setStatus(const QString &text, bool error) {
    const QString html = text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(html) : html);
}

void TranscribeCheckDialog::start() {
    if (isRunning()) return;
    if (!_document) {
        setStatus(tr("The document was closed."), true);
        updateUi();
        return;
    }
    TranscribeTools::Comparison comparison;
    comparison.audioPath = _recording->text().trimmed();
    if (!comparison.audioPath.isEmpty() && !QFileInfo(comparison.audioPath).isFile()) {
        setStatus(tr("The file \"%1\" does not exist.").arg(comparison.audioPath), true);
        return;
    }
    comparison.readings = _readings->value();
    TranscribeCheck::Options &o = comparison.options;
    o.fromMeasure = _from->value();
    o.toMeasure = _to->value();
    if (o.toMeasure > 0 && o.toMeasure < o.fromMeasure) {
        setStatus(tr("The scope ends before it starts."), true);
        return;
    }
    o.trackIndex = _track->currentData().toInt();
    o.toleranceSeconds = _tolerance->value() / 1000.0;
    o.anyOctave = _anyOctave->isChecked();
    if (_shiftKnown->isChecked()) {
        o.hasOffset = true;
        o.offsetSeconds = _shift->value();
    }
    o.listNotes = 30;
    // never more than there are readings: one would remove every note, the other add none
    if (_remove->isChecked()) o.removeHeardByFewerThan = qMin(_removeBelow->value(), comparison.readings);
    if (_add->isChecked()) o.addHeardByAtLeast = qMin(_addFrom->value(), comparison.readings);

    // the service's progress while the readings are made (nothing comes when they exist)
    TranscribeService *service = TranscribeService::instance();
    _progressConnections << connect(service, &TranscribeService::statusChanged, this,
                                    [this](const UiText &text) { setStatus(text.display()); });
    _progressConnections << connect(service, &TranscribeService::progressChanged, this,
                                    [this](int percent) { _progress->setValue(percent); });
    setStatus(tr("Checking..."));
    _report->clear();
    const QPointer<TranscribeCheckDialog> self(this);
    // (the undo history names the tab: translated there, English for the AI)
    _cancel = TranscribeTools::startComparison(comparison, _document, UiText::translate("TranscribeCheckDialog", "Transcribe"),
                                               [self](const QJsonObject &result, const UiText &shown) {
                                                   if (self) self->finish(result, shown);
                                               });
    updateUi();
}

void TranscribeCheckDialog::finish(const QJsonObject &result, const UiText &shown) {
    _cancel = nullptr;
    for (const QMetaObject::Connection &c : _progressConnections) QObject::disconnect(c);
    _progressConnections.clear();
    _progress->setValue(result.value(QStringLiteral("success")).toBool() ? 100 : 0);
    if (!result.value(QStringLiteral("success")).toBool()) {
        // (the answer's "error" is English, for a tool: the person reads its own text)
        setStatus(shown.isEmpty() ? result.value(QStringLiteral("error")).toString() : shown.display(), true);
    } else {
        const bool edited = result.value(QStringLiteral("removed")).toInt() + result.value(QStringLiteral("added")).toInt() > 0;
        setStatus(edited ? tr("Done - the clean-up is one undo step (Edit > Undo). The numbers describe the document "
                              "before it.")
                         : tr("Done."));
        _report->setHtml(reportHtml(result, shown, _document && _document->path().isEmpty()));
        // the edit-boxes asked for one clean-up: a second click should not repeat it unasked
        if (edited) {
            _remove->setChecked(false);
            _add->setChecked(false);
        }
    }
    updateUi();
}

void TranscribeCheckDialog::reject() {
    if (_cancel) {
        _cancel();
        _cancel = nullptr;
    }
    QDialog::reject();
}

QString TranscribeCheckDialog::reportHtml(const QJsonObject &r, const UiText &notEdited, bool untitled) {
    const auto esc = [](const QString &s) { return s.toHtmlEscaped(); };
    const QJsonObject doc = r.value(QStringLiteral("document")).toObject();
    const QJsonObject missing = r.value(QStringLiteral("missing")).toObject();
    const int readings = r.value(QStringLiteral("readings")).toInt();
    QString html;
    // one call: a "%3" in a file name would take the next value of a chained arg()
    const QString checkedName = esc(untitled ? tr("(untitled)")  // (the answer's word is English, I18N-104)
                                             : r.value(QStringLiteral("documentName")).toString());
    const QString recording = esc(r.value(QStringLiteral("recording")).toString());
    html += r.value(QStringLiteral("readingsReused")).toBool()
        ? tr("<p><b>%1</b> checked against <b>%2</b> - %n reading(s), used again.</p>", nullptr, int(readings))
              .arg(checkedName, recording)
        : tr("<p><b>%1</b> checked against <b>%2</b> - %n reading(s).</p>", nullptr, int(readings))
              .arg(checkedName, recording);

    // the edits first: they are what changed
    if (r.contains(QStringLiteral("removed")) || r.contains(QStringLiteral("added"))) {
        QStringList done;
        if (r.contains(QStringLiteral("removed"))) done << tr("%n note(s) removed", nullptr, r.value(QStringLiteral("removed")).toInt());
        if (r.contains(QStringLiteral("added"))) done << tr("%n note(s) added", nullptr, r.value(QStringLiteral("added")).toInt());
        html += QStringLiteral("<p><b>%1</b></p>").arg(done.join(QStringLiteral(", ")));
        if (r.value(QStringLiteral("notAddedNoTrackForTheirInstrument")).toInt() > 0)
            html += tr("<p>%n missing note(s) were not added: no track plays their instrument.</p>", nullptr,
                       r.value(QStringLiteral("notAddedNoTrackForTheirInstrument")).toInt());
        if (r.value(QStringLiteral("notAddedSamePitchStartsThere")).toInt() > 0)
            html += tr("<p>%n missing note(s) were not added: a note of that pitch already starts there.</p>", nullptr,
                       r.value(QStringLiteral("notAddedSamePitchStartsThere")).toInt());
        if (r.value(QStringLiteral("heldNotesEndedAtAnAddedOne")).toInt() > 0)
            html += tr("<p>%n held note(s) now end where an added note of the same pitch starts.</p>", nullptr,
                       r.value(QStringLiteral("heldNotesEndedAtAnAddedOne")).toInt());
    }
    // why nothing was changed, in the person's words (the answer's names the tool's parameters)
    if (r.contains(QStringLiteral("notEdited")))
        html += QStringLiteral("<p><b>%1</b></p>")
                    .arg(esc(notEdited.isEmpty() ? r.value(QStringLiteral("notEdited")).toString() : notEdited.display()));

    html += QStringLiteral("<p>");
    html += tr("Notes in scope: %1 - heard by every reading: %2 - by none: %3")
                .arg(doc.value(QStringLiteral("notes")).toInt())
                .arg(doc.value(QStringLiteral("heardByAllReadings")).toInt())
                .arg(doc.value(QStringLiteral("heardByNoReading")).toInt());
    if (doc.value(QStringLiteral("notJudged")).toInt() > 0) {
        QStringList ids;
        for (const QJsonValue &v : r.value(QStringLiteral("readingsLimitedTo")).toArray()) ids << v.toString();
        html += QStringLiteral("<br>")
                + tr("%n note(s) not judged: some readings were limited to %1 and could not write their instrument.",
                     nullptr, doc.value(QStringLiteral("notJudged")).toInt())
                      .arg(esc(ids.join(QStringLiteral(", "))));
    }
    html += QStringLiteral("<br>") + tr("Missing (heard, not written): %1").arg(missing.value(QStringLiteral("notes")).toInt());
    const QString from = r.value(QStringLiteral("documentLaterFrom")).toString(); // a code, see offsetSourceLabel()
    if (from == QLatin1String("unclear")) {
        html += QStringLiteral("<br>") + tr("The document's shift against the recording is unclear: no shift was used. "
                                            "Give it above if you know it.");
    } else if (r.value(QStringLiteral("documentLaterBySeconds")).toDouble() != 0.0) {
        html += QStringLiteral("<br>") + tr("The document is %1 s later than the recording (%2).")
                                             .arg(r.value(QStringLiteral("documentLaterBySeconds")).toDouble())
                                             .arg(esc(offsetSourceLabel(from)));
    }
    if (r.contains(QStringLiteral("snappedTranscription")))
        html += QStringLiteral("<br>") + tr("A snapped transcription: notes on the grid are compared with extra room.");
    html += QStringLiteral("</p>");

    const QJsonArray tracks = r.value(QStringLiteral("tracks")).toArray();
    if (!tracks.isEmpty()) {
        html += tr("<p><b>Per track</b> (notes / heard by none / heard by all)<br>");
        for (const QJsonValue &v : tracks) {
            const QJsonObject t = v.toObject();
            html += tr("%1 %2: %3 / %4 / %5")
                        .arg(QString::number(t.value(QStringLiteral("trackIndex")).toInt()),
                             esc(t.value(QStringLiteral("name")).toString()),
                             QString::number(t.value(QStringLiteral("notes")).toInt()),
                             QString::number(t.value(QStringLiteral("heardByNoReading")).toInt()),
                             QString::number(t.value(QStringLiteral("heardByAllReadings")).toInt()))
                    + QStringLiteral("<br>");
        }
        html += QStringLiteral("</p>");
    }
    const QJsonArray worst = r.value(QStringLiteral("measuresThatFitWorst")).toArray();
    if (!worst.isEmpty()) {
        QStringList list;
        for (const QJsonValue &v : worst) {
            const QJsonObject m = v.toObject();
            list << tr("%1 (%2 unheard, %3 missing)")
                        .arg(m.value(QStringLiteral("measure")).toInt())
                        .arg(m.value(QStringLiteral("heardByNoReading")).toInt())
                        .arg(m.value(QStringLiteral("missing")).toInt());
        }
        html += tr("<p><b>Measures that fit worst:</b> %1</p>").arg(list.join(QStringLiteral(", ")));
    }
    const auto noteName = [&esc](const QJsonObject &n) {
        return esc(n.contains(QStringLiteral("note")) ? n.value(QStringLiteral("note")).toString()
                                                      : tr("drum %1").arg(n.value(QStringLiteral("pitch")).toInt()));
    };
    // the notes of a list, put together the way the language does it
    const auto joined = [](const QStringList &notes) {
        QString all;
        for (const QString &note : notes)
            all = all.isEmpty() ? note : tr("%1; %2", "notes in a list: the ones so far, the next one").arg(all, note);
        return all;
    };
    const QJsonArray unheard = r.value(QStringLiteral("notesNoReadingHas")).toArray();
    if (!unheard.isEmpty()) {
        QStringList list;
        for (const QJsonValue &v : unheard) {
            const QJsonObject n = v.toObject();
            list << tr("measure %1, %2 (track %3)")
                        .arg(n.value(QStringLiteral("measure")).toInt())
                        .arg(noteName(n))
                        .arg(n.value(QStringLiteral("trackIndex")).toInt());
        }
        const int more = r.value(QStringLiteral("notesNoReadingHasNotListed")).toInt();
        html += more > 0 ? tr("<p><b>Notes no reading has</b> (first ones): %1 - and %n more</p>", nullptr, more)
                               .arg(joined(list))
                         : tr("<p><b>Notes no reading has</b> (first ones): %1</p>").arg(joined(list));
    }
    const QJsonArray lacking = r.value(QStringLiteral("notesMissing")).toArray();
    if (!lacking.isEmpty()) {
        QStringList list;
        for (const QJsonValue &v : lacking) {
            const QJsonObject n = v.toObject();
            // an instrument without a name: by its program, in the person's words (I18N-105)
            const QString instrument = n.contains(QStringLiteral("program"))
                ? tr("program %1").arg(n.value(QStringLiteral("program")).toInt())
                : n.value(QStringLiteral("instrument")).toString();
            list << tr("measure %1, %2 (%3, heard by %4)")
                        .arg(n.value(QStringLiteral("measure")).toInt())
                        .arg(noteName(n))
                        .arg(esc(instrument))
                        .arg(n.value(QStringLiteral("heardBy")).toInt());
        }
        const int more = r.value(QStringLiteral("notesMissingNotListed")).toInt();
        html += more > 0 ? tr("<p><b>Missing notes</b> (most readings first): %1 - and %n more</p>", nullptr, more)
                               .arg(joined(list))
                         : tr("<p><b>Missing notes</b> (most readings first): %1</p>").arg(joined(list));
    }
    if (readings == 1)
        html += tr("<p>One reading only misses about half of what is played: \"no reading has it\" means little.</p>");
    html += tr("<p>A note no reading has is probably not in the recording - but a reading misses notes too: keep one "
               "that the harmony, the rhythm or a repeat of the passage asks for.</p>");
    return html;
}
