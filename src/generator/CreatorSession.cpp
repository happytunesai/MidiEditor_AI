#include "CreatorSession.h"

#include "GeneratedSplice.h"
#include "SongAssembly.h"
#include "SongBuilder.h"
#include "VariantPickDialog.h"
#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../protocol/ProtocolEntry.h"
#include "../protocol/ProtocolStep.h"
#include "../tool/Selection.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QMap>
#include <QSettings>
#include <QTimer>

#include <algorithm>
#include <cmath>

namespace {

QJsonObject failure(const QString &error) {
    return QJsonObject{{"success", false}, {"error", error}};
}

/** Notes about to leave the document must not stay in its selection. */
void dropFromSelection(MidiFile *file, const QList<MidiEvent *> &removed) {
    Selection *selection = file ? Selection::forFile(file) : nullptr;
    if (!selection) return;
    QList<MidiEvent *> kept = selection->selectedEvents();
    const qsizetype before = kept.size();
    for (MidiEvent *event : removed) kept.removeAll(event);
    if (kept.size() != before) selection->setSelection(kept);
}

/** The pitch classes of the key in force at \a tick (major and relative minor
 *  share them); empty without a key signature. */
QSet<int> scaleAt(MidiFile *file, int tick) {
    KeySignatureEvent *key = nullptr;
    QMultiMap<int, MidiEvent *> *meta = file->channel(16)->eventMap();
    for (auto it = meta->constBegin(); it != meta->constEnd() && it.key() <= tick; ++it) {
        if (auto *k = dynamic_cast<KeySignatureEvent *>(it.value())) key = k;
    }
    if (!key) return {};
    const int tonic = ((key->tonality() * 7) % 12 + 12) % 12; // C=0, G=7, F=5 ...
    QSet<int> scale;
    for (int step : {0, 2, 4, 5, 7, 9, 11}) scale.insert((tonic + step) % 12);
    return scale;
}

/** The tempo in force at \a tick, in beats per minute (120 without one). */
int documentBpm(MidiFile *file, int tick) {
    int bpm = 120;
    QMultiMap<int, MidiEvent *> *map = file->channel(17)->eventMap();
    for (auto it = map->constBegin(); it != map->constEnd() && it.key() <= tick; ++it) {
        if (auto *t = dynamic_cast<TempoChangeEvent *>(it.value())) bpm = t->beatsPerQuarter();
    }
    return qBound(40, bpm, 240);
}

/** "3/4" etc. at \a tick, when the model knows it; else "auto". */
QString documentMeter(MidiFile *file, int tick) {
    TimeSignatureEvent *meter = nullptr;
    QMultiMap<int, MidiEvent *> *map = file->channel(18)->eventMap();
    for (auto it = map->constBegin(); it != map->constEnd() && it.key() <= tick; ++it) {
        if (auto *t = dynamic_cast<TimeSignatureEvent *>(it.value())) meter = t;
    }
    if (!meter) return QStringLiteral("4/4");
    const QString text = QStringLiteral("%1/%2").arg(meter->num()).arg(1 << qBound(0, meter->denom(), 6));
    static const QStringList known = {"4/4", "2/4", "3/4", "6/4", "7/4", "2/2", "3/2", "4/2",
                                      "3/8", "5/8", "6/8", "7/8", "9/8", "12/8"};
    return known.contains(text) ? text : QStringLiteral("auto");
}

/** The key at \a tick in the model's spelling ("Am", "E\u266d"); "auto" without one. */
QString documentKey(MidiFile *file, int tick) {
    KeySignatureEvent *key = nullptr;
    QMultiMap<int, MidiEvent *> *meta = file->channel(16)->eventMap();
    for (auto it = meta->constBegin(); it != meta->constEnd() && it.key() <= tick; ++it) {
        if (auto *k = dynamic_cast<KeySignatureEvent *>(it.value())) key = k;
    }
    if (!key) return QStringLiteral("auto");
    static const char *major[] = {"B", "Gb", "Db", "Ab", "Eb", "Bb", "F", "C", "G", "D", "A", "E", "B", "F#", "Db"};
    static const char *minor[] = {"G#m", "Ebm", "Bbm", "Fm", "Cm", "Gm", "Dm", "Am", "Em", "Bm", "F#m", "C#m", "G#m",
                                  "D#m", "Bbm"};
    const int index = qBound(-7, key->tonality(), 7) + 7;
    return MidiComposerBackend::normalizeKey(QString::fromLatin1(key->minor() ? minor[index] : major[index]));
}

} // namespace

CreatorSession *CreatorSession::instance() {
    static QPointer<CreatorSession> s;
    if (!s) {
        s = new CreatorSession(QCoreApplication::instance());
    }
    return s;
}

CreatorSession::CreatorSession(QObject *parent) : QObject(parent) {
    // the MIDI model's progress shows in the pick window while it writes
    connect(GeneratorService::instance(), &GeneratorService::jobStatus, this, [this](int id, const QString &text) {
        if (_active && id == _jobId && _dialog) _dialog->setStatusText(text);
    });
}

bool CreatorSession::isBusy() const {
    return _active;
}

bool CreatorSession::isWaitingForPick() const {
    return _active && _waiting;
}

int CreatorSession::previewedVariant() const {
    return _previewVariant;
}

int CreatorSession::placedNotes(int variant) const {
    return _placedNotes.value(variant, -1);
}

int CreatorSession::firstBar() const {
    if (!_document) return 0;
    int s = 0, e = 0;
    return _document->measure(_request.startTick, &s, &e);
}

int CreatorSession::lastBar() const {
    if (!_document) return 0;
    int s = 0, e = 0;
    return _document->measure(qMax(_request.startTick, _request.endTick - 1), &s, &e);
}

QString CreatorSession::channelText() const {
    QStringList names;
    QList<int> channels(_channels.begin(), _channels.end());
    std::sort(channels.begin(), channels.end());
    for (int ch : channels) {
        MidiTrack *t = _tracks.value(ch, nullptr);
        const QString name = t ? t->name() : QString();
        names << (name.isEmpty() ? tr("channel %1").arg(ch) : name);
    }
    return names.join(QStringLiteral(", "));
}

bool CreatorSession::start(const Request &request, MainWindow *mainWindow, Done done, QString *error) {
    if (_active) {
        *error = tr("MidiPilot's Creator already works on bars (a generation or a pick) - finish that first.");
        return false;
    }
    MidiFile *doc = request.document;
    if (!doc || request.endTick <= request.startTick) {
        *error = tr("No document or no bars to write.");
        return false;
    }
    GeneratorService *service = GeneratorService::instance();
    if (service->isBusy()) {
        *error = tr("A generation is running - wait for it first.");
        return false;
    }
    const QString blocked = service->blockedReason();
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    int barStart = 0, barEnd = 0;
    doc->measure(request.startTick, &barStart, &barEnd);
    const int ticksPerBar = qMax(1, barEnd - barStart);
    QString model = request.model.trimmed();
    if (model.isEmpty()) {
        model = AppPaths::settings()->value(QStringLiteral("Generator/model")).toString();
    }
    const bool orpheus = OrpheusBackend::isOrpheusModel(model);

    // the bars before the range: what the model continues (Orpheus reads more of it)
    GeneratorService::PromptSpec spec;
    spec.source = GeneratorService::PromptSpec::Source::Range;
    spec.endTick = request.startTick;
    spec.startTick = qMax(0, request.startTick - (orpheus ? 16 : 8) * ticksPerBar);
    spec.maxEvents = GeneratorService::promptBudget(model);
    // written channels silent there (a new track): announced, so the model may play them
    for (int ch : request.channels) {
        if (SongAssembly::notesStartingIn(doc, spec.startTick, spec.endTick, {ch}) == 0) spec.seedChannels << ch;
    }
    std::sort(spec.seedChannels.begin(), spec.seedChannels.end());
    MidiSnippet::Result prompt = GeneratorService::buildPrompt(doc, spec);
    if (prompt.ok && orpheus
            && std::all_of(prompt.channels.cbegin(), prompt.channels.cend(), [](int ch) { return ch == 9; })) {
        // Orpheus needs a pitched note to go on from: midi-composer continues drums alone
        model = SongBuilder::composeModelFor(model);
        spec.startTick = qMax(0, request.startTick - 8 * ticksPerBar);
        spec.maxEvents = GeneratorService::promptBudget(model);
        prompt = GeneratorService::buildPrompt(doc, spec);
    }
    int s = 0, e = 0;
    const int bar = doc->measure(request.startTick, &s, &e);
    // nothing audible before the range (the start of a piece): composed instead
    const bool compose = !prompt.ok;
    QSet<int> channels = request.channels;
    if (channels.isEmpty()) {
        if (!compose) {
            channels = QSet<int>(prompt.channels.begin(), prompt.channels.end());
        } else {
            for (int ch = 0; ch < 16; ++ch) { // what plays in the range, written anew
                if (SongAssembly::notesStartingIn(doc, request.startTick, request.endTick, {ch}) > 0) channels << ch;
            }
        }
    }
    if (channels.isEmpty()) {
        *error = tr("Nothing plays before or in bar %1 - name the channels to write (a new track: "
                    "add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.")
                     .arg(bar);
        return false;
    }
    const QHash<int, MidiTrack *> tracks = SongAssembly::tracksByChannel(doc, spec.startTick, request.endTick);
    QStringList missing;
    for (int ch : QList<int>(channels.begin(), channels.end())) {
        if (!tracks.contains(ch)) {
            channels.remove(ch);
            missing << QString::number(ch);
        }
    }
    if (channels.isEmpty()) {
        *error = tr("No track of the document plays the channel(s) %1 - nothing could be written there.")
                     .arg(missing.join(QStringLiteral(", ")));
        return false;
    }

    const double quartersPerBar = double(ticksPerBar) / double(qMax(1, doc->ticksPerQuarter()));
    const int bars = qMax(1, int(std::lround(double(request.endTick - request.startTick) / ticksPerBar)));
    MidiComposerBackend::Request r;
    r.model = model;
    r.temperature = qBound(0.1, request.temperature, 1.2);
    r.topP = SongPlan::effectiveTopP(0.5);
    r.topK = SongPlan::effectiveTopK(0.5);
    r.seed = -1;
    SongAssembly::BandLayout layout;
    int voices = 0;
    if (compose) {
        // the written channels' instruments, in the document's tempo, meter and key
        r.mode = MidiComposerBackend::Mode::Compose;
        if (orpheus) r.model = SongBuilder::composeModelFor(model); // Orpheus only continues
        QList<int> sorted(channels.begin(), channels.end());
        std::sort(sorted.begin(), sorted.end());
        for (int ch : sorted) {
            if (ch == 9) {
                layout.drums = true;
                continue;
            }
            const int program = qMax(0, doc->channel(ch)->progAtTick(request.startTick));
            layout.programs << program;
            layout.channels << ch;
            if (!r.instrumentPrograms.contains(program)) r.instrumentPrograms << program;
        }
        r.drumKit = layout.drums ? QStringLiteral("Standard") : QStringLiteral("None");
        r.bpm = documentBpm(doc, request.startTick);
        r.timeSignature = documentMeter(doc, request.startTick);
        r.keySignature = documentKey(doc, request.startTick);
        voices = int(layout.channels.size()) + (layout.drums ? 2 : 0);
    } else {
        // the model writes every channel of the prompt: the length follows all of them
        r.mode = MidiComposerBackend::Mode::Continue;
        voices = int(prompt.channels.size()) + (prompt.channels.contains(9) ? 1 : 0);
    }
    r.generateEvents = qBound(128, int(std::lround(double(bars + 1) * quartersPerBar * qMax(1, voices) * 2.5)), 1024);

    _request = request;
    _done = std::move(done);
    _mainWindow = mainWindow;
    _document = doc;
    _prompt = compose ? MidiSnippet::Result() : prompt;
    _compose = compose;
    _layout = layout;
    _entryTicks.clear();
    _generatorRequest = r;
    _channels = channels;
    _tracks = tracks;
    _ticksPerBar = ticksPerBar;
    _musicAfter = SongAssembly::notesStartingIn(doc, request.endTick, qMax(request.endTick, doc->endTick())) > 0;
    _originals.clear();
    for (int ch : _channels) {
        QMultiMap<int, MidiEvent *> *map = doc->channel(ch)->eventMap();
        for (auto it = map->lowerBound(request.startTick); it != map->end() && it.key() < request.endTick; ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !on->offEvent()) continue;
            NoteCopy c;
            c.channel = ch;
            c.track = on->track();
            c.tick = on->midiTime();
            c.endTick = on->offEvent()->midiTime();
            c.note = on->note();
            c.velocity = on->velocity();
            _originals << c;
        }
    }
    _previewVariant = -1;
    _previewSteps.clear();
    _placedNotes.clear();
    _waiting = false;
    _active = true;
    ++_run;
    if (!generate(error)) {
        _active = false;
        _done = nullptr;
        return false;
    }
    showDialog(true, tr("The MIDI model writes bars %1-%2 (%3)...").arg(firstBar()).arg(lastBar()).arg(channelText()));
    return true;
}

bool CreatorSession::generate(QString *error) {
    const int run = _run;
    const int jobId = GeneratorService::instance()->start(
        _generatorRequest, _prompt, _document, _request.actor.isEmpty() ? tr("MidiPilot (Creator)") : _request.actor,
        [this, run](const GeneratorService::Job &job) {
            if (run == _run) onGenerated(job);
        },
        error);
    _jobId = jobId;
    return jobId != 0;
}

void CreatorSession::onGenerated(const GeneratorService::Job &job) {
    _jobId = 0;
    if (!_active) {
        return;
    }
    if (!job.error.isEmpty() || job.variants.isEmpty()) {
        finish(failure(job.error.isEmpty() ? tr("The model returned no variants.") : job.error));
        return;
    }
    if (!_document) {
        finish(failure(tr("The document was closed.")));
        return;
    }
    _job = job;
    // the score: fills the range, the written channels play, in key, fits around it
    const QSet<int> scale = scaleAt(_document, _request.startTick);
    QVector<double> around = SongAssembly::pitchClassProfile(
        _document, qMax(0, _request.startTick - 8 * _ticksPerBar), _request.startTick);
    // what stays in the range (e.g. the vocal line a new part goes with): its
    // harmony counts most - the model does not hear it while it writes
    const QVector<double> staying =
        SongAssembly::pitchClassProfile(_document, _request.startTick, _request.endTick, _channels);
    if (_musicAfter) {
        // the bars after count too: the end has to lead into them
        const QVector<double> after =
            SongAssembly::pitchClassProfile(_document, _request.endTick, _request.endTick + 4 * _ticksPerBar);
        if (around.size() == 12 && after.size() == 12) {
            for (int i = 0; i < 12; ++i) around[i] += after[i];
        } else if (after.size() == 12) {
            around = after;
        }
    }
    if (staying.size() == 12) {
        QVector<double> weighted = staying;
        for (int i = 0; i < 12; ++i) weighted[i] = 2.0 * staying[i] + (around.size() == 12 ? around[i] : 0.0);
        around = weighted;
    }
    const double quartersPerBar = double(_ticksPerBar) / double(qMax(1, _document->ticksPerQuarter()));
    const int bars = qMax(1, int(std::lround(double(_request.endTick - _request.startTick) / _ticksPerBar)));
    _scores.clear();
    _entryTicks.clear();
    for (int i = 0; i < job.variants.size(); ++i) {
        const GeneratedSplice::Analysis a =
            GeneratedSplice::analyze(job.variants.at(i), _compose ? nullptr : &job.prompt);
        SongPlan::ScoreInput in;
        in.ticksPerBar = int(std::lround(double(a.ticksPerQuarter) * quartersPerBar));
        in.sectionBars = bars;
        in.scale = scale;
        in.songProfile = around;
        if (_compose) {
            // skip a count-in: the range begins where the music does
            in.sectionStartTick = SongPlan::entryTick(a, in.ticksPerBar);
            in.wantedPrograms = _layout.programs;
            in.wantDrums = _layout.drums;
        } else {
            QList<int> promptOnsets;
            for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
            in.gridPerQuarter = MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
            in.sectionStartTick = int(std::lround(double(_request.startTick - job.prompt.startTick)
                                                  * double(a.ticksPerQuarter)
                                                  / double(qMax(1, job.prompt.ticksPerQuarter))));
            in.wantedChannels = QList<int>(_channels.begin(), _channels.end());
            in.wantDrums = _channels.contains(9);
        }
        _entryTicks << (_compose ? in.sectionStartTick : 0);
        _scores << SongPlan::scoreVariant(a, in);
    }
    _waiting = true;
    _placedNotes.clear();
    _previewVariant = -1;
    _previewSteps.clear();
    showDialog(false);
}

VariantPicker::Offer CreatorSession::pickOffer() const {
    Offer o;
    if (!isWaitingForPick() || !_document) {
        return o;
    }
    o.document = _document;
    o.startTick = _request.startTick;
    o.endTick = _request.endTick;
    o.ticksPerBar = _ticksPerBar;
    o.musicAfter = _musicAfter;
    const QString what = _request.description.trimmed().isEmpty() ? tr("new bars") : _request.description.trimmed();
    o.title = tr("<b>MidiPilot Creator: %1</b> - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep "
                 "none.")
                  .arg(what.toHtmlEscaped()).arg(firstBar()).arg(lastBar()).arg(channelText().toHtmlEscaped(),
                       _compose ? tr(", composed new (nothing plays before)") : QString());
    const int count = int(qMin(_job.variants.size(), _scores.size()));
    QList<int> order = SongPlan::candidates(_scores.mid(0, count), count);
    QList<int> rest;
    for (int i = 0; i < count; ++i) {
        if (!order.contains(i)) rest << i;
    }
    std::stable_sort(rest.begin(), rest.end(), [this](int a, int b) { return _scores.at(a).total > _scores.at(b).total; });
    order += rest;
    for (int i : order) {
        Variant v;
        v.index = i;
        v.score = _scores.at(i).total;
        v.coverage = _scores.at(i).coverage;
        v.reason = _scores.at(i).reason;
        o.variants << v;
    }
    o.scoreBest = order.value(0, 0);
    o.useTip = tr("Keeps the selected variant in the document - MidiPilot hears which one.");
    o.discardText = tr("Keep None");
    o.discardTip = tr("Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept "
                      "(closing the window does the same).");
    return o;
}

void CreatorSession::showDialog(bool waiting, const QString &text) {
    if (!_mainWindow) {
        return;
    }
    if (!_dialog) {
        _dialog = new VariantPickDialog(_mainWindow, this, _mainWindow);
        _dialog->setWindowTitle(tr("Pick a Variant - MidiPilot Creator"));
        // closing the window while variants wait: none is kept
        connect(_dialog, &QDialog::rejected, this, [this]() {
            QString error;
            if (isWaitingForPick()) discard(&error);
        });
    }
    if (waiting) {
        _dialog->waitForNext(text);
        _dialog->show();
        _dialog->raise();
    } else {
        _dialog->showOffer();
    }
}

bool CreatorSession::previewOnTop() const {
    if (!_document || _previewSteps.isEmpty()) {
        return false;
    }
    Protocol *protocol = _document->protocol();
    const int n = int(_previewSteps.size());
    const int top = protocol->stepsBack();
    if (top < n) {
        return false;
    }
    for (int i = 0; i < n; ++i) {
        // the label too: a freed step's address may come back for a new one
        ProtocolStep *step = protocol->undoStep(top - n + i);
        if (step != _previewSteps.at(i).first || step->description() != _previewSteps.at(i).second) {
            return false;
        }
    }
    return true;
}

void CreatorSession::restoreOriginals() {
    MidiFile *doc = _document;
    QMap<int, QList<NoteOnEvent *>> remove;
    QList<MidiEvent *> all;
    for (int ch : _channels) {
        QMultiMap<int, MidiEvent *> *map = doc->channel(ch)->eventMap();
        for (auto it = map->lowerBound(_request.startTick); it != map->end() && it.key() < _request.endTick; ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (on && on->offEvent()) {
                remove[ch] << on;
                all << on;
            }
        }
    }
    doc->protocol()->startNewAction(tr("MidiPilot Creator: bars %1-%2 back as before").arg(firstBar()).arg(lastBar()));
    dropFromSelection(doc, all);
    for (int ch : _channels) {
        MidiChannel *channel = doc->channel(ch);
        ProtocolEntry *snapshot = channel->copy();
        for (NoteOnEvent *on : remove.value(ch)) {
            channel->removeEvent(on, false); // its note-off goes with it
        }
        for (const NoteCopy &c : _originals) {
            if (c.channel != ch || !c.track || !doc->tracks()->contains(c.track)) continue;
            channel->insertNote(c.note, c.tick, c.endTick, c.velocity, c.track, false);
        }
        channel->protocol(snapshot, channel);
    }
    doc->protocol()->endAction();
}

void CreatorSession::takeBackPreview() {
    if (_previewSteps.isEmpty() || !_document) {
        _previewSteps.clear();
        _previewVariant = -1;
        return;
    }
    VariantPreview::instance()->stop(); // no edit under a playing preview
    if (previewOnTop()) {
        for (int i = 0; i < _previewSteps.size(); ++i) {
            _document->protocol()->undo(true);
        }
    } else {
        // edited since (a selection counts): the range from the copy of its old notes
        restoreOriginals();
    }
    _previewSteps.clear();
    _previewVariant = -1;
}

int CreatorSession::placeVariant(int variant, QString *error) {
    MidiFile *doc = _document;
    MidiFile *generated = GeneratorService::loadVariant(_job.variants.at(variant), error);
    if (!generated) {
        return -1;
    }
    GeneratedSplice::Plan plan;
    if (!_compose) {
        plan = GeneratedSplice::plan(generated, _prompt, QStringLiteral("v%1").arg(variant + 1));
        if (!plan.ok) {
            delete generated;
            *error = plan.error;
            return -1;
        }
    }
    QHash<int, MidiTrack *> tracks; // a track deleted meanwhile takes nothing
    for (auto it = _tracks.constBegin(); it != _tracks.constEnd(); ++it) {
        if (doc->tracks()->contains(it.value())) tracks.insert(it.key(), it.value());
    }
    const QString actor = _request.actor.isEmpty() ? QStringLiteral("MidiPilot") : _request.actor;
    const QString base = tr("%1 Creator: bars %2-%3").arg(actor).arg(firstBar()).arg(lastBar());
    QPointer<MidiFile> file = doc;
    SongAssembly::removeNotes(doc, _request.startTick, _request.endTick, tr("%1 cleared").arg(base),
                              [file](const QList<MidiEvent *> &removed) { dropFromSelection(file, removed); },
                              _channels);
    const QString label = tr("%1 (v%2)").arg(base).arg(variant + 1);
    const int notes = _compose
        ? SongAssembly::placeComposed(doc, generated, _layout, tracks, _request.startTick, _request.endTick, label,
                                      _entryTicks.value(variant, 0), _channels)
        : SongAssembly::placeContinuation(doc, plan, _prompt, tracks, _request.startTick, _request.endTick, label, 0,
                                          _channels);
    delete generated;
    return notes;
}

int CreatorSession::previewVariant(int variant, QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No variants wait for a pick.");
        return -1;
    }
    if (variant < 0 || variant >= _job.variants.size()) {
        *error = tr("There is no variant %1.").arg(variant + 1);
        return -1;
    }
    if (!_document) {
        *error = tr("The document was closed.");
        finish(failure(*error));
        return -1;
    }
    if (variant == _previewVariant) {
        return _placedNotes.value(variant, 0);
    }
    takeBackPreview();
    Protocol *protocol = _document->protocol();
    const int before = protocol->stepsBack();
    const int notes = placeVariant(variant, error);
    for (int i = before; i < protocol->stepsBack(); ++i) {
        ProtocolStep *step = protocol->undoStep(i);
        _previewSteps.append(qMakePair(step, step->description()));
    }
    if (notes < 0) {
        takeBackPreview(); // the old notes may already be out: they come back
        return -1;
    }
    _placedNotes.insert(variant, notes);
    _previewVariant = variant;
    if (notes == 0) {
        takeBackPreview(); // nothing of it for the written channels: the old notes come back
    }
    return notes;
}

bool CreatorSession::choose(int variant, QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No variants wait for a pick.");
        return false;
    }
    if (variant < 0 || variant >= _job.variants.size()) {
        *error = tr("There is no variant %1.").arg(variant + 1);
        return false;
    }
    if (!_document) {
        *error = tr("The document was closed.");
        finish(failure(*error));
        return false;
    }
    VariantPreview::instance()->stop();
    if (variant != _previewVariant) {
        // (the one in the document stays as it is there, edits included)
        if (previewVariant(variant, error) <= 0) {
            if (error->isEmpty()) *error = tr("v%1 has nothing for the written channels - pick another one.").arg(variant + 1);
            return false;
        }
    }
    const int notes = _placedNotes.value(variant, 0);
    const int steps = qMax(1, int(_previewSteps.size()));
    _previewSteps.clear();
    _previewVariant = -1;
    _waiting = false;
    if (_dialog) _dialog->hide();
    QJsonArray channels;
    for (int ch : _channels) channels.append(ch);
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("kept")] = QStringLiteral("v%1").arg(variant + 1);
    r[QStringLiteral("variantsOffered")] = int(_job.variants.size());
    r[QStringLiteral("notes")] = notes;
    r[QStringLiteral("firstBar")] = firstBar();
    r[QStringLiteral("lastBar")] = lastBar();
    r[QStringLiteral("channels")] = channels;
    r[QStringLiteral("tracks")] = channelText();
    r[QStringLiteral("score")] = _scores.value(variant).total;
    r[QStringLiteral("scoreSays")] = _scores.value(variant).reason;
    r[QStringLiteral("how")] = _compose ? QStringLiteral("composed (nothing played before the bars)")
                                        : QStringLiteral("continued the bars before");
    r[QStringLiteral("note")] = tr("The user listened to the variants and kept v%1 for bars %2-%3. %4 undo step(s) "
                                   "take it back. The model did not hear the other notes in those bars while it "
                                   "wrote; the variants were ordered by how well they fit them.")
                                    .arg(variant + 1).arg(firstBar()).arg(lastBar()).arg(steps);
    finish(r);
    return true;
}

bool CreatorSession::discard(QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No variants wait for a pick.");
        return false;
    }
    takeBackPreview();
    _waiting = false;
    if (_dialog) _dialog->hide();
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("kept")] = QJsonValue();
    r[QStringLiteral("variantsOffered")] = int(_job.variants.size());
    r[QStringLiteral("firstBar")] = firstBar();
    r[QStringLiteral("lastBar")] = lastBar();
    r[QStringLiteral("note")] = tr("The user listened to the variants and kept none - bars %1-%2 are as they were. "
                                   "Ask what should be different (other bars, other channels, calmer or wilder) "
                                   "before writing again.")
                                    .arg(firstBar()).arg(lastBar());
    finish(r);
    return true;
}

bool CreatorSession::generateAgain(QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No variants wait for a pick.");
        return false;
    }
    if (GeneratorService::instance()->isBusy()) {
        *error = tr("A generation is running - wait for it first.");
        return false;
    }
    takeBackPreview();
    _waiting = false;
    if (!generate(error)) {
        _waiting = true; // the old variants stay on offer
        return false;
    }
    showDialog(true, tr("The MIDI model writes new variants for bars %1-%2...").arg(firstBar()).arg(lastBar()));
    return true;
}

void CreatorSession::cancel() {
    if (!_active) {
        return;
    }
    ++_run; // a late job callback is dropped
    GeneratorService *service = GeneratorService::instance();
    if (_jobId && service->runningJobId() == _jobId) {
        service->cancel();
    }
    _jobId = 0;
    takeBackPreview();
    _waiting = false;
    _active = false;
    _done = nullptr;
    if (_dialog) _dialog->hide();
}

void CreatorSession::finish(const QJsonObject &result) {
    _active = false;
    _waiting = false;
    if (_dialog) _dialog->hide();
    Done done = std::move(_done);
    _done = nullptr;
    if (done) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
    }
}
