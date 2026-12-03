#include "CreatorSession.h"

#include "GeneratedSplice.h"
#include "GeneratorLog.h"
#include "ModelChoice.h"
#include "SongAssembly.h"
#include "SongBuilder.h"
#include "VariantPickDialog.h"
#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../UiTextJoin.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiPlayer.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QMap>
#include <QSettings>
#include <QStatusBar>
#include <QTimer>

#include <algorithm>
#include <cmath>

namespace {

// The most bars write_passage asks for (GeneratorTools::passageRange).
constexpr int kMostBars = 32;
// How far before the prompt window a rest may reach back to the music the
// model continues; a longer silence starts something new (composed).
constexpr int kLookBackBars = 32;

QJsonObject failure(const QString &error) {
    return QJsonObject{{"success", false}, {"error", error}};
}

// A message the pick window shows too: the answer to MidiPilot is English (Phase 54).
QJsonObject failure(const UiText &error) {
    return failure(error.english());
}

QList<int> sortedChannels(const QSet<int> &channels) {
    QList<int> list(channels.begin(), channels.end());
    std::sort(list.begin(), list.end());
    return list;
}

/** The bar grid the range was measured on: resolution, length and every
 *  meter change. Measures inserted or deleted while the model writes move the
 *  music under the range - and change the length. */
QList<int> barGrid(MidiFile *file) {
    QList<int> grid;
    grid << file->ticksPerQuarter() << file->endTick();
    const QMultiMap<int, MidiEvent *> *map = file->channel(18)->eventMap();
    for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
        if (auto *meter = dynamic_cast<TimeSignatureEvent *>(it.value())) {
            grid << it.key() << meter->num() << meter->denom();
        }
    }
    return grid;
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

/** The start of the last note before \a tick on any of the 16 channels
 *  (muted ones included); -1 when none starts before it. */
int lastNoteBefore(MidiFile *file, int tick) {
    int last = -1;
    for (int ch = 0; ch < 16; ++ch) {
        const QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
        auto it = map->lowerBound(tick);
        while (it != map->constBegin()) {
            --it;
            if (it.key() <= last) break;
            if (dynamic_cast<NoteOnEvent *>(it.value())) {
                last = it.key();
                break;
            }
        }
    }
    return last;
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
    connect(GeneratorService::instance(), &GeneratorService::jobStatus, this, [this](int id, const UiText &text) {
        if (_active && id == _jobId && _dialog) _dialog->setStatusText(text.display());
    });
    _placement.setBeforeEdit([this]() { stopPlayback(); });
}

bool CreatorSession::isBusy() const {
    return _active;
}

MidiFile *CreatorSession::document() const {
    return _active ? _document.data() : nullptr;
}

bool CreatorSession::isWaitingForPick() const {
    return _active && _waiting && _document;
}

int CreatorSession::previewedVariant() const {
    // only while it really is there: undone by hand, it is placed again before
    // it is played or kept
    return _placement.isInDocument() ? _placement.variant() : -1;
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

UiText CreatorSession::channelText() const {
    UiText names;
    QList<int> channels(_channels.begin(), _channels.end());
    std::sort(channels.begin(), channels.end());
    for (int ch : channels) {
        MidiTrack *t = _tracks.value(ch, nullptr);
        // a track removed meanwhile is not named (it is no longer the song's)
        const bool there = t && _document && _document->tracks()->contains(t);
        const QString name = there ? t->name() : QString();
        const UiText named = name.isEmpty() ? UiText::translate("CreatorSession", "channel %1").arg(ch)
                                            : UiText::verbatim(name);
        names = names.isEmpty() ? named
                                : UiTextJoin::adjoined(UiTextJoin::adjoined(names, UiText::verbatim(QStringLiteral(", "))),
                                                       named);
    }
    return names;
}

int CreatorSession::rangeBars() const {
    return qMax(1, int(std::lround(double(_request.endTick - _request.startTick) / double(qMax(1, _ticksPerBar)))));
}

double CreatorSession::barQuarters() const {
    return _document ? double(_ticksPerBar) / double(qMax(1, _document->ticksPerQuarter())) : 4.0;
}

QVector<double> CreatorSession::fitProfile(int from, int to) const {
    if (!_document) {
        return {};
    }
    QVector<double> around = SongAssembly::pitchClassProfile(_document, qMax(0, from - 8 * _ticksPerBar), from);
    // what stays in the range (e.g. the vocal line a new part goes with): its
    // harmony counts most - the model does not hear it while it writes
    const QVector<double> staying = SongAssembly::pitchClassProfile(_document, from, to, _channels);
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
    // each normalised before the weighting: a long pad that stays must not
    // drown out the bars around, nor a dense part around the notes that stay
    around = SongPlan::blendProfiles(staying, around);
    return around;
}

int CreatorSession::emptyBars() const {
    return _document ? SongAssembly::emptyBarsAtEnd(_document, _request.startTick, _request.endTick, _ticksPerBar,
                                                    _channels)
                     : 0;
}

bool CreatorSession::start(const Request &request, MainWindow *mainWindow, Done done, UiText *error) {
    if (_active) {
        *error = UiText::translate("CreatorSession", "MidiPilot's Creator already works on bars (a generation or a pick) - finish that first.");
        return false;
    }
    MidiFile *doc = request.document;
    if (!doc || request.endTick <= request.startTick) {
        *error = UiText::translate("CreatorSession", "No document or no bars to write.");
        return false;
    }
    GeneratorService *service = GeneratorService::instance();
    if (service->isBusy()) {
        *error = UiText::translate("CreatorSession", "A generation is running - wait for it first.");
        return false;
    }
    // the model the request names, else the one the MidiCreator tab shows
    QString model = ModelChoice::resolve(ModelChoice::Purpose::Generate, request.model);
    // a live session, a song build between its sections, a transcription on
    // this PC for a model on this PC (the run's own start asks again)
    const UiText blocked = service->refusalFor(model, this);
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    int barStart = 0, barEnd = 0;
    doc->measure(request.startTick, &barStart, &barEnd);
    const int ticksPerBar = qMax(1, barEnd - barStart);
    // Every bar count of the session (the range's bars, its empty end, the
    // runs that fill it) is in bars of one length: a meter change inside the
    // range is refused instead of being written with the wrong bar lines.
    for (int tick = barEnd; tick < request.endTick;) {
        int from = 0, to = 0;
        doc->measure(tick, &from, &to);
        if (to - from != ticksPerBar) {
            int s = 0, e = 0;
            *error = UiText::translate("CreatorSession", "The meter changes inside these bars (at bar %1) - write the bars before and after the change "
                        "separately.").arg(doc->measure(tick, &s, &e));
            return false;
        }
        if (to <= tick) {
            break;
        }
        tick = to;
    }
    const bool orpheus = OrpheusBackend::isOrpheusModel(model);

    // the bars before the range: what the model continues (Orpheus reads more of it)
    GeneratorService::PromptSpec spec;
    spec.source = GeneratorService::PromptSpec::Source::Range;
    spec.endTick = request.startTick;
    // The song as it is written, not as it sounds right now: a channel the
    // user muted or a solo left on while listening is still part of the music
    // that is continued - and a muted written channel must reach the model.
    spec.skipMuted = false;
    // where the music the window reads ends: the range's start, or - after a
    // rest longer than the window - the bar of the last note before it
    int musicEnd = request.startTick;
    auto windowStart = [&](int bars) { return qMax(0, musicEnd - bars * ticksPerBar); };
    spec.startTick = windowStart(orpheus ? 16 : 8);
    spec.maxEvents = GeneratorService::promptBudget(model);
    // written channels silent there (a new track): announced, so the model may play them
    auto announceSilent = [&]() {
        spec.seedChannels.clear();
        for (int ch : request.channels) {
            if (SongAssembly::notesStartingIn(doc, spec.startTick, spec.endTick, {ch}) == 0) spec.seedChannels << ch;
        }
        std::sort(spec.seedChannels.begin(), spec.seedChannels.end());
    };
    announceSilent();
    MidiSnippet::Result prompt = request.startTick > 0 ? GeneratorService::buildPrompt(doc, spec)
                                                       : MidiSnippet::Result();
    if (!prompt.ok && prompt.nothingAudible) {
        // A rest longer than the window (a break before the chorus): the music
        // before the rest is what goes on, not something unrelated composed in
        // its place. The window reaches back to it, the rest stays in it.
        const int last = lastNoteBefore(doc, spec.startTick);
        if (last >= 0 && spec.startTick - last <= kLookBackBars * ticksPerBar) {
            int barFrom = 0, barTo = 0;
            doc->measure(last, &barFrom, &barTo);
            musicEnd = barTo;
            spec.startTick = windowStart(orpheus ? 16 : 8);
            announceSilent();
            prompt = GeneratorService::buildPrompt(doc, spec);
        }
    }
    // (the notes decide: drums with a new track announced are still drums only)
    if (prompt.ok && orpheus && MidiSnippet::drumsOnly(prompt)) {
        // Orpheus needs a pitched note to go on from: midi-composer continues
        // drums alone - on this PC when Orpheus runs here; these bars of the
        // document go to no Space the user did not choose
        const ModelChoice::Companion companion = ModelChoice::companionFor(model);
        if (!companion.ok()) {
            *error = companion.refusal;
            return false;
        }
        model = companion.model;
        spec.startTick = windowStart(8);
        spec.maxEvents = GeneratorService::promptBudget(model);
        announceSilent();
        prompt = GeneratorService::buildPrompt(doc, spec);
    }
    int s = 0, e = 0;
    const int bar = doc->measure(request.startTick, &s, &e);
    // Nothing sounds before the range (the start of a piece, or a long
    // silence): composed instead. Any other reason the bars before cannot be
    // the prompt (too dense for the model, ...) is an error: composing would
    // replace the bars with music that does not follow what came before.
    const bool compose = request.startTick <= 0 || (!prompt.ok && prompt.nothingAudible);
    if (!compose && !prompt.ok) {
        *error = UiText::translate("CreatorSession", "The bars before bar %1 cannot be the model's prompt: %2").arg(bar).arg(prompt.error);
        return false;
    }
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
        *error = UiText::translate("CreatorSession", "Nothing plays before or in bar %1 - name the channels to write (a new track: "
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
        *error = UiText::translate("CreatorSession", "No track of the document plays the channel(s) %1 - nothing could be written there.",
                                   nullptr, int(missing.size()))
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
    QList<int> sharedProgram;
    int voices = 0;
    if (compose) {
        // the written channels' instruments, in the document's tempo, meter and key
        r.mode = MidiComposerBackend::Mode::Compose;
        if (orpheus) {
            // Orpheus only continues: new material comes from midi-composer
            const ModelChoice::Companion companion = ModelChoice::companionFor(model);
            if (!companion.ok()) {
                *error = companion.refusal;
                return false;
            }
            r.model = companion.model;
        }
        QList<int> sorted(channels.begin(), channels.end());
        std::sort(sorted.begin(), sorted.end());
        for (int ch : sorted) {
            if (ch == 9) {
                layout.drums = true;
                continue;
            }
            const int program = qMax(0, doc->channel(ch)->progAtTick(request.startTick));
            if (r.instrumentPrograms.contains(program)) {
                // The model writes one part per instrument (a Space takes each
                // name once): a second channel of one program would only be
                // cleared and stay silent. It keeps its notes, and the answer
                // says so.
                sharedProgram << ch;
                continue;
            }
            layout.programs << program;
            layout.channels << ch;
            r.instrumentPrograms << program;
        }
        for (int ch : sharedProgram) {
            channels.remove(ch);
        }
        r.drumKit = layout.drums ? QStringLiteral("Standard") : QStringLiteral("None");
        r.bpm = documentBpm(doc, request.startTick);
        r.timeSignature = documentMeter(doc, request.startTick);
        r.keySignature = documentKey(doc, request.startTick);
        voices = int(layout.channels.size()) + (layout.drums ? 2 : 0);
    } else {
        // the model writes every channel of the prompt: the length follows all of them
        r.mode = MidiComposerBackend::Mode::Continue;
        voices = SongPlan::continuedVoices(prompt.channels);
    }
    // What one run of this model writes on this device (at the density its
    // runs have shown). A longer range is written in parts: the kept variant,
    // then up to two more runs that continue it to the end (fillOrFinish()).
    // Only a range those cannot reach is refused, with the number of bars
    // that fit - and with the filling switched off, one longer than one run.
    const GeneratorService::RunBudget budget = GeneratorService::runBudget(r.model, compose ? -1 : prompt.eventCount);
    const double learned = GeneratorService::learnedDensity(r.model);
    const int runBars = SongPlan::barsFor(budget.generateEvents, quartersPerBar, voices,
                                          SongPlan::writtenDensity(learned));
    const bool fill = SongBuilder::fillSectionsEnabled();
    const int most = fill ? qMin(kMostBars, runBars * (1 + SongPlan::kMaxFillRuns)) : runBars;
    if (bars > most) {
        const UiText voicesText = UiText::translate("CreatorSession", "%n voice(s)", "the voices the model writes for", voices);
        const UiText why = compose
            ? UiText::translate("CreatorSession", "the model writes about %n bar(s) per run for %1", nullptr, runBars).arg(voicesText)
            : UiText::translate("CreatorSession", "the model continues every instrument that plays before the bars (%1), not only the "
                 "written channels, and writes about %n bar(s) of that per run", nullptr, runBars).arg(voicesText);
        const UiText askFor = UiText::translate("CreatorSession", "at most %n bar(s)", "Ask for %1, then for the next bars from there.",
                                                fill ? most : runBars);
        *error = fill
            ? UiText::translate("CreatorSession", "%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, "
                 "then for the next bars from there.", nullptr, bars)
                  .arg(why)
                  .arg(UiText::translate("CreatorSession", "%n run(s)", "a range is written in at most %1",
                                         1 + SongPlan::kMaxFillRuns))
                  .arg(askFor)
            : UiText::translate("CreatorSession", "%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from "
                 "there.", nullptr, bars).arg(why).arg(askFor);
        return false;
    }
    r.generateEvents = SongPlan::eventsFor(bars, quartersPerBar, voices, budget.generateEvents,
                                           SongPlan::budgetDensity(learned));
    // On this PC every variant stops once it has passed the range's end, so
    // the run gets all one run of the model writes: no range runs out of
    // events early, and none writes music that is cut away. A Space run
    // cannot stop early: it keeps the estimate.
    if (budget.canStopEarly) {
        r.stopAfterQuarters = SongBuilder::stopQuarters(request.endTick - request.startTick, doc->ticksPerQuarter(),
                                                        quartersPerBar);
        if (!compose) {
            r.promptEndQuarters = SongBuilder::promptEndQuarters(prompt);
        }
        if (r.stopAfterQuarters > 0.0) {
            // twice the estimate, not all the run could write: the stop ends it at the
            // end anyway, and Orpheus reserves its cache for every token allowed
            // (on an 8 GB graphics card the whole sequence would not fit)
            r.generateEvents = qMin(budget.generateEvents, 2 * r.generateEvents);
        }
    }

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
    // (the range's old notes are read when a variant is placed, not here: what
    // the user edits while the model writes is what "Keep None" leaves)
    _barGrid = barGrid(doc);
    _placement.keep(); // nothing of an earlier session
    _placedNotes.clear();
    _runBars = runBars;
    _runVoices = voices;
    _filling = false;
    _keptStep.clear();
    _kept = QJsonObject();
    _keptVariant = -1;
    _sharedProgram = sharedProgram;
    _leftOut.clear();
    _regenerating = false;
    _previousJob = GeneratorService::Job();
    _previousScores.clear();
    _previousEntryTicks.clear();
    _offerNote.clear();
    _waiting = false;
    _active = true;
    ++_run;
    if (!generate(error)) {
        _active = false;
        _done = nullptr;
        return false;
    }
    qCInfo(generatorLog).noquote() << "creator session" << _run << "starts:" << (compose ? "compose" : "continue")
                                   << bars << "bar(s) on" << _channels.size() << "channel(s) with"
                                   << (r.model.isEmpty() ? QStringLiteral("(server default)") : r.model);
    if (!_active) {
        // the run ended already and the asker has its answer on the way: no
        // window that would wait for variants that never come
        return true;
    }
    // closed meanwhile (by whoever): the session ends at once instead of
    // waiting for a pick that cannot be made
    disconnect(_documentWatch);
    _documentWatch = connect(doc, &QObject::destroyed, this, [this]() { onDocumentGone(); });
    // with the model and where it runs: what the tab shows is what writes
    showDialog(true, UiText::translate("CreatorSession", "The MIDI model writes bars %1-%2 (%3) - %4...")
                         .arg(firstBar()).arg(lastBar())
                         .arg(channelText()).arg(service->describeModel(_generatorRequest.model)));
    return true;
}

bool CreatorSession::generate(UiText *error) {
    const int run = _run;
    // (its own jobs: the session places their variants itself)
    const int jobId = GeneratorService::instance()->start(
        _generatorRequest, _prompt, _document, _request.actor.isEmpty() ? QStringLiteral("MidiPilot (Creator)") : _request.actor,
        [this, run](const GeneratorService::Job &job) {
            if (run == _run) onGenerated(job);
        },
        error, this);
    _jobId = jobId;
    return jobId != 0;
}

void CreatorSession::onGenerated(const GeneratorService::Job &job) {
    _jobId = 0;
    if (!_active) {
        return;
    }
    const bool regenerated = _regenerating;
    _regenerating = false;
    if (!job.error.isEmpty() || job.variants.isEmpty()) {
        // A live session that began meanwhile cancelled the run: the pick ends
        // with it (the session refuses every pick), the asker hears why.
        const UiText live = GeneratorService::instance()->liveSessionRefusal();
        const UiText error = !live.isEmpty() ? live
                             : job.error.isEmpty() ? UiText::translate("CreatorSession", "The model returned no variants.")
                                                   : job.error;
        qCWarning(generatorLog).noquote() << "creator session" << _run << "- no variants:" << error.english().left(300);
        if (regenerated && _document && !_previousJob.variants.isEmpty() && live.isEmpty()) {
            // A failed "Generate Again" (a quota, a queue): the variants that
            // were on offer come back, the user can still keep one of them.
            _job = _previousJob;
            _scores = _previousScores;
            _entryTicks = _previousEntryTicks;
            // (shown in the pick window only)
            _offerNote = tr("New variants could not be made (%1) - the earlier ones are on offer again.")
                             .arg(error.display().left(200));
            _waiting = true;
            _placedNotes.clear();
            showDialog(false);
            return;
        }
        // which model it was, and where: an error of a server the asker did
        // not expect is then no riddle
        QJsonObject r = failure(error);
        if (!job.modelName.isEmpty()) {
            r[QStringLiteral("model")] = job.modelName;
        }
        r[QStringLiteral("backend")] = job.backend.english();
        // nothing was written: an empty track made for these bars goes again
        dropAddedEmptyTracks(&r);
        finish(r);
        return;
    }
    if (!_document) {
        finish(failure(UiText::translate("CreatorSession", "The document was closed.")));
        return;
    }
    if (barGrid(_document) != _barGrid) {
        // e.g. measures inserted or deleted: the range would hold other music
        // than the model continued, and the variants would land in it
        // (for MidiPilot's agent only: English, not translated)
        QJsonObject r = failure(QStringLiteral("The document's bars changed while the model was writing (its length or its "
                                               "meter) - nothing was placed. Ask again for the bars as they are now."));
        dropAddedEmptyTracks(&r);
        finish(r);
        return;
    }
    _job = job;
    // the score: fills the range, the written channels play, in key, fits around it
    const QSet<int> scale = scaleAt(_document, _request.startTick);
    const QVector<double> around = fitProfile(_request.startTick, _request.endTick);
    const double quartersPerBar = barQuarters();
    const int bars = rangeBars();
    _scores.clear();
    _entryTicks.clear();
    QList<int> promptOnsets;
    for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
    const int promptGrid = _compose ? 0 : MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
    for (int i = 0; i < job.variants.size(); ++i) {
        // (kept with the job: the tab's list reads the same analysis)
        const GeneratedSplice::Analysis a = GeneratorService::analysis(job, i);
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
            in.placedOnly = true;
            in.placedChannels = SongAssembly::composedChannels(a, _layout, _channels);
        } else {
            in.gridPerQuarter = promptGrid; // the document's own grid
            in.sectionStartTick = int(std::lround(double(_request.startTick - job.prompt.startTick)
                                                  * double(a.ticksPerQuarter)
                                                  / double(qMax(1, job.prompt.ticksPerQuarter))));
            in.wantedChannels = QList<int>(_channels.begin(), _channels.end());
            in.wantDrums = _channels.contains(9);
            // The model continued every instrument it heard, fillVariant()
            // keeps the written channels: only those are judged. A new string
            // part is not "covering the bars" because the vocal line that is
            // thrown away does, and drums that are not written are no topic.
            in.placedOnly = true;
            in.placedChannels = _channels;
        }
        _entryTicks << (_compose ? in.sectionStartTick : 0);
        SongPlan::Score score = SongPlan::scoreVariant(a, in);
        if (_compose && in.sectionStartTick > 0) {
            score.reason = QStringLiteral("from its bar %1 (count-in skipped), %2")
                               .arg(in.sectionStartTick / qMax(1, in.ticksPerBar) + 1).arg(score.reason);
        }
        _scores << score;
    }
    qCInfo(generatorLog).noquote() << "creator session" << _run << "-" << job.variants.size() << "variants arrived from"
                                   << (job.modelName.isEmpty() ? QStringLiteral("(server default)") : job.modelName);
    _offerNote.clear();
    _leftOut.clear();
    _waiting = true;
    _placedNotes.clear();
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
                  .arg(what.toHtmlEscaped(), QString::number(firstBar()), QString::number(lastBar()), channelText().display().toHtmlEscaped(),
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
    if (!_offerNote.isEmpty()) {
        o.title += QStringLiteral(" <b>%1</b>").arg(_offerNote.toHtmlEscaped());
    }
    o.useTip = tr("Keeps the selected variant in the document - MidiPilot hears which one.");
    if (SongBuilder::fillSectionsEnabled() && _runBars > 0 && rangeBars() > _runBars) {
        // the range is written in parts: what the variants leave empty at the
        // end is written after the pick, from the kept one
        o.title += QLatin1Char(' ');
        o.title += tr("One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it "
                      "to bar %2.", nullptr, rangeBars()).arg(_runBars).arg(lastBar());
        o.useTip = tr("Keeps the selected variant in the document; more runs then write the bars it leaves empty at "
                      "the end - MidiPilot hears which one.");
    }
    o.discardText = tr("Keep None");
    o.discardTip = tr("Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.");
    o.closeTip = tr("Hides this window - the variants keep waiting and the selected one stays in the bars for "
                    "listening. \"Show Pick Window\" (right-click the piano roll's ruler) opens it again; Keep None "
                    "or MidiPilot's Stop ends the pick.");
    return o;
}

void CreatorSession::showDialog(bool waiting, const UiText &text) {
    if (!_mainWindow) {
        return;
    }
    if (!_dialog) {
        _dialog = new VariantPickDialog(_mainWindow, this, _mainWindow);
        _dialog->setWindowTitle(tr("Pick a Variant - MidiPilot Creator"));
        // Close, Esc and the window's X only hide it: minutes of generation
        // (and a Space's GPU quota) are not thrown away by a window closed to
        // look at the piano roll. Said where the user looks next, with the
        // way back.
        connect(_dialog, &QDialog::rejected, this, [this]() {
            if (isWaitingForPick() && _mainWindow) {
                _mainWindow->statusBar()->showMessage(
                    tr("The variants keep waiting for your pick - right-click the piano roll's ruler: Show Pick "
                       "Window. Keep None there, or Stop in MidiPilot, ends the pick."),
                    10000);
            }
        });
    }
    if (waiting) {
        _dialog->waitForNext(text.display());
        _dialog->present(false);
    } else {
        _dialog->showOffer();
    }
}

bool CreatorSession::showPickWindow() {
    if (!_active || !_dialog) {
        return false;
    }
    if (isWaitingForPick()) {
        _dialog->showOffer(true); // asked for: it takes the keyboard
    } else {
        _dialog->present(true);   // still writing: the window says so
    }
    return true;
}

void CreatorSession::stopPlayback() {
    VariantPreview::instance()->stop();
    // the document itself playing on the transport: no edit under it either
    if (_mainWindow && _document && MidiPlayer::isPlaying() && _mainWindow->getFile() == _document.data()) {
        _mainWindow->stop();
    }
}

void CreatorSession::takeBackPreview() {
    _placement.takeBack();
}

void CreatorSession::onDocumentGone() {
    if (!_active) {
        return;
    }
    ++_run; // a late job callback is dropped
    const int jobId = _jobId;
    _jobId = 0;
    GeneratorService *service = GeneratorService::instance();
    if (jobId && service->runningJobId() == jobId) {
        service->cancel(); // nobody waits for these variants any more
    }
    _placement.keep(); // gone with the document
    _keptStep.clear();
    _filling = false;
    _regenerating = false;
    qCInfo(generatorLog) << "creator session" << _run << "ended: its document was closed";
    finish(failure(UiText::translate("CreatorSession", "The document was closed.")));
}

QString CreatorSession::modelText() const {
    return _job.modelName.isEmpty() ? QStringLiteral("(midi-composer default)") : _job.modelName;
}

UiText CreatorSession::variantLabel(int variant) const {
    const QString actor = _request.actor.isEmpty() ? QStringLiteral("MidiPilot") : _request.actor;
    return UiText::translate("CreatorSession", "%1 Creator: bars %2-%3 (v%4)")
        .arg(actor).arg(firstBar()).arg(lastBar()).arg(variant + 1);
}

int CreatorSession::fillVariant(int variant, UiText *error) {
    MidiFile *doc = _document;
    MidiFile *generated = GeneratorService::loadVariant(_job.variants.at(variant), error);
    if (!generated) {
        return -1;
    }
    GeneratedSplice::Plan plan;
    if (!_compose) {
        plan = GeneratedSplice::plan(generated, _prompt, QStringLiteral("v%1").arg(variant + 1));
        if (!plan.ok) {
            GeneratorService::freeVariant(generated);
            *error = plan.error;
            return -1;
        }
    }
    QHash<int, MidiTrack *> tracks; // a track deleted meanwhile takes nothing
    for (auto it = _tracks.constBegin(); it != _tracks.constEnd(); ++it) {
        if (doc->tracks()->contains(it.value())) tracks.insert(it.key(), it.value());
    }
    const UiText label = variantLabel(variant);
    QList<int> leftOut;
    const int notes = _compose
        // (the placement takes the range's old notes on these channels out
        // right after: they are no reason to leave a new note out)
        ? SongAssembly::placeComposed(doc, generated, _layout, tracks, _request.startTick, _request.endTick, label,
                                      _entryTicks.value(variant, 0), _channels, &leftOut, true)
        : SongAssembly::placeContinuation(doc, plan, _prompt, tracks, _request.startTick, _request.endTick, label, 0,
                                          _channels, true);
    _leftOut.insert(variant, leftOut); // parts no written channel takes: said with the answer
    // the document holds copies: the variant's own events go with its file
    // (the plan points at them and is not used from here on)
    GeneratorService::freeVariant(generated);
    return notes;
}

int CreatorSession::previewVariant(int variant, UiText *error) {
    if (!isWaitingForPick()) {
        *error = UiText::translate("CreatorSession", "No variants wait for a pick.");
        return -1;
    }
    if (variant < 0 || variant >= _job.variants.size()) {
        *error = UiText::translate("CreatorSession", "There is no variant %1.").arg(variant + 1);
        return -1;
    }
    if (!_document) {
        *error = UiText::translate("CreatorSession", "The document was closed.");
        finish(failure(*error));
        return -1;
    }
    if (variant == _placement.variant() && _placement.isInDocument()) {
        return _placedNotes.value(variant, 0);
    }
    const UiText live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live; // a variant placed for listening would reach every peer
        return -1;
    }
    if (barGrid(_document).mid(2) != _barGrid.mid(2)) {
        // The meter changed (or moved with inserted or deleted bars) while the
        // window was open: the range holds other music than the variants
        // continue. The length is not compared - every variant placed for
        // listening may change it, and so does any edit at the song's end.
        *error = UiText::translate("CreatorSession", "The document's meter changed since the variants were made - they no longer fit bars %1-%2. "
                    "Keep None, then ask again for the bars as they are now.")
                     .arg(firstBar()).arg(lastBar());
        return -1;
    }
    // One undo step: the variant in, the range's old notes on the written
    // channels out. The variant before (also one that was undone by hand) is
    // taken back first.
    const int notes = _placement.place(_document, variant, variantLabel(variant), _request.startTick,
                                       _request.endTick, _channels,
                                       [this, variant, error]() { return fillVariant(variant, error); });
    if (notes < 0) {
        return -1;
    }
    _placedNotes.insert(variant, notes);
    return notes; // 0: nothing of it for the written channels - the old notes stayed
}

bool CreatorSession::choose(int variant, UiText *error) {
    if (!isWaitingForPick()) {
        *error = UiText::translate("CreatorSession", "No variants wait for a pick.");
        return false;
    }
    if (variant < 0 || variant >= _job.variants.size()) {
        *error = UiText::translate("CreatorSession", "There is no variant %1.").arg(variant + 1);
        return false;
    }
    if (!_document) {
        *error = UiText::translate("CreatorSession", "The document was closed.");
        finish(failure(*error));
        return false;
    }
    const UiText live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live;
        return false;
    }
    VariantPreview::instance()->stop();
    if (variant != _placement.variant() || !_placement.isInDocument()) {
        // another one is in the document, or this one was undone by hand: it
        // is placed now - "kept" is never said of bars that hold something else
        // (one that is there stays as it is, edits included)
        if (previewVariant(variant, error) <= 0) {
            if (error->isEmpty()) {
                *error = UiText::translate("CreatorSession", "v%1 has nothing for the written channels - pick another one.")
                             .arg(variant + 1);
            }
            return false;
        }
    }
    const int notes = _placement.notesInDocument(); // what is there now
    // asked before it is kept: the runs that fill its end join its step only
    // while nothing was recorded on top of it
    const bool stepIsLast = _placement.stepIsLast();
    _placement.keep(); // from here on it is the user's: its one undo step stays
    _waiting = false;
    // A track that got a kept part is the song's now: a later Keep None or
    // failed run must not remove it as "the empty track made for this part",
    // even after its notes were deleted by hand.
    QList<MidiTrack *> written;
    for (int ch : _channels) written << _tracks.value(ch, nullptr);
    for (int i = int(_addedTracks.size()) - 1; i >= 0; --i) {
        const auto &entry = _addedTracks.at(i);
        if (entry.first == _document.data() && written.contains(entry.second)) {
            _addedTracks.removeAt(i);
        }
    }
    // what the run wrote, for the next budgets of this model
    GeneratorService::recordRunDensity(_job, variant, _compose ? _entryTicks.value(variant, 0) : _request.startTick,
                                       rangeBars(), barQuarters(), _runVoices);
    QJsonArray channels;
    for (int ch : sortedChannels(_channels)) channels.append(ch);
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("kept")] = QStringLiteral("v%1").arg(variant + 1);
    r[QStringLiteral("variantsOffered")] = int(_job.variants.size());
    r[QStringLiteral("notes")] = notes;
    r[QStringLiteral("firstBar")] = firstBar();
    r[QStringLiteral("lastBar")] = lastBar();
    r[QStringLiteral("channels")] = channels;
    r[QStringLiteral("tracks")] = channelText().english();
    r[QStringLiteral("score")] = _scores.value(variant).total;
    r[QStringLiteral("scoreSays")] = _scores.value(variant).reason;
    r[QStringLiteral("model")] = modelText();
    r[QStringLiteral("backend")] = _job.backend.english();
    r[QStringLiteral("how")] = _compose ? QStringLiteral("composed (nothing played before the bars)")
                                        : QStringLiteral("continued the bars before");
    if (!_leftOut.value(variant).isEmpty()) {
        // an extra instrument the model wrote: no written channel plays it,
        // and it is not merged into another instrument's track
        r[QStringLiteral("partsLeftOut")] = instrumentNames(_leftOut.value(variant));
    }
    if (!_sharedProgram.isEmpty()) {
        QJsonArray shared;
        for (int ch : _sharedProgram) shared.append(ch);
        r[QStringLiteral("channelsNotWritten")] = shared;
        r[QStringLiteral("channelsNotWrittenNote")] =
            QStringLiteral("These channels play the same instrument as another written channel. Composing, the model "
                           "writes one part per instrument, so they keep their notes - write_passage with channels: "
                           "[one of them] writes it on its own.");
    }
    qCInfo(generatorLog) << "creator session" << _run << "- kept variant" << variant + 1;
    _kept = r;
    _keptVariant = variant;
    _keptNotes = notes;
    _keptStep.start(_document, variantLabel(variant), stepIsLast);
    _fillSeparate = false;
    _fillsDone = 0;
    _fillNotes = -1;
    _fillRunsUsed = 0;
    _emptyBefore = emptyBars();
    // the pick window showed the variant as it was generated; its empty end
    // (if any) is written now that it is kept
    fillOrFinish();
    return true;
}

void CreatorSession::fillOrFinish() {
    if (!_document || !SongBuilder::fillSectionsEnabled()) {
        finishKept();
        return;
    }
    const SongPlan::FillStep step = SongPlan::nextFill(_request.startTick, _request.endTick, _ticksPerBar, emptyBars(),
                                                       _fillsDone, _fillNotes);
    if (!step.ok() || !startFill(step)) {
        finishKept();
    }
}

bool CreatorSession::startFill(const SongPlan::FillStep &step) {
    GeneratorService *service = GeneratorService::instance();
    MidiFile *doc = _document;
    // the model that wrote the kept variant continues it
    QString model = _generatorRequest.model;
    // (the reasons go into the answer for MidiPilot's agent: English)
    const QString blocked = service->isBusy() ? QStringLiteral("Another generation is running.")
                                              : service->refusalFor(model, this).english();
    if (!doc || !blocked.isEmpty()) {
        if (!blocked.isEmpty()) _kept[QStringLiteral("fillError")] = blocked;
        return false;
    }
    const bool orpheus = OrpheusBackend::isOrpheusModel(model);
    // the prompt: the document up to the first empty bar - the kept variant's
    // end and the notes that stay in the range included
    GeneratorService::PromptSpec spec;
    spec.source = GeneratorService::PromptSpec::Source::Range;
    spec.endTick = step.fromTick;
    spec.startTick = qMax(0, step.fromTick - (orpheus ? 16 : 8) * _ticksPerBar);
    spec.maxEvents = GeneratorService::promptBudget(model);
    spec.skipMuted = false; // as for the range's own run: the song as written, not the listening setup
    for (int ch : sortedChannels(_channels)) {
        if (SongAssembly::notesStartingIn(doc, spec.startTick, spec.endTick, {ch}) == 0) spec.seedChannels << ch;
    }
    MidiSnippet::Result prompt = GeneratorService::buildPrompt(doc, spec);
    if (prompt.ok && orpheus && MidiSnippet::drumsOnly(prompt)) {
        // Orpheus needs a pitched note to go on from
        const ModelChoice::Companion companion = ModelChoice::companionFor(model);
        if (!companion.ok()) {
            _kept[QStringLiteral("fillError")] = companion.refusal.english();
            return false;
        }
        model = companion.model;
        spec.startTick = qMax(0, step.fromTick - 8 * _ticksPerBar);
        spec.maxEvents = GeneratorService::promptBudget(model);
        prompt = GeneratorService::buildPrompt(doc, spec);
    }
    if (!prompt.ok) {
        // the answer says why the end stayed empty
        _kept[QStringLiteral("fillError")] = prompt.error.english();
        return false;
    }
    // the written channels that are silent in the gap (one that plays on keeps its bars)
    QSet<int> channels;
    for (int ch : sortedChannels(_channels)) {
        // (a track removed meanwhile takes nothing - placeFill() would drop its part)
        if (_tracks.contains(ch) && doc->tracks()->contains(_tracks.value(ch))
            && SongAssembly::notesStartingIn(doc, step.fromTick, _request.endTick, {ch}) == 0) {
            channels.insert(ch);
        }
    }
    if (channels.isEmpty()) {
        return false;
    }
    MidiComposerBackend::Request r;
    r.mode = MidiComposerBackend::Mode::Continue;
    r.model = model;
    r.temperature = _generatorRequest.temperature;
    r.topP = _generatorRequest.topP;
    r.topK = _generatorRequest.topK;
    r.seed = -1;
    const int voices = SongPlan::continuedVoices(prompt.channels);
    const GeneratorService::RunBudget budget = GeneratorService::runBudget(model, prompt.eventCount);
    r.generateEvents = SongPlan::eventsFor(step.bars, barQuarters(), voices, budget.generateEvents,
                                           SongPlan::budgetDensity(GeneratorService::learnedDensity(model)));
    // as for the range's own run: on this PC it stops at the range's end
    if (budget.canStopEarly) {
        r.stopAfterQuarters = SongBuilder::stopQuarters(_request.endTick - step.fromTick, doc->ticksPerQuarter(),
                                                        barQuarters());
        r.promptEndQuarters = SongBuilder::promptEndQuarters(prompt);
        if (r.stopAfterQuarters > 0.0) {
            // twice the estimate, not all the run could write: the stop ends it at the
            // end anyway, and Orpheus reserves its cache for every token allowed
            // (on an 8 GB graphics card the whole sequence would not fit)
            r.generateEvents = qMin(budget.generateEvents, 2 * r.generateEvents);
        }
    }
    const int run = _run;
    UiText error;
    const int jobId = service->start(
        r, prompt, doc, _request.actor.isEmpty() ? QStringLiteral("MidiPilot (Creator)") : _request.actor,
        [this, run](const GeneratorService::Job &job) {
            if (run == _run) onFillGenerated(job);
        },
        &error, this);
    if (!jobId) {
        _kept[QStringLiteral("fillError")] = error.english();
        return false;
    }
    _jobId = jobId;
    _filling = true;
    _fillFrom = step.fromTick;
    _fillBars = step.bars;
    _fillVoices = voices;
    _fillChannels = channels;
    // measured now: the kept variant may have made the document longer
    _barGrid = barGrid(doc);
    int s = 0, e = 0;
    const int bar = doc->measure(step.fromTick, &s, &e);
    showDialog(true, UiText::translate("CreatorSession", "v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars "
                        "%2-%3 (%4)...")
                         .arg(_keptVariant + 1).arg(bar).arg(lastBar()).arg(service->describeModel(model)));
    return true;
}

void CreatorSession::onFillGenerated(const GeneratorService::Job &job) {
    _jobId = 0;
    if (!_active || !_filling) {
        return;
    }
    _filling = false;
    ++_fillsDone;
    if (!_document) {
        finish(failure(UiText::translate("CreatorSession", "The document was closed.")));
        return;
    }
    if (!job.error.isEmpty() || job.variants.isEmpty()) {
        // the kept variant stays as it is; the answer says why its end is empty
        _fillNotes = 0;
        _kept[QStringLiteral("fillError")] = job.error.isEmpty() ? QStringLiteral("The model returned no variants.")
                                                                 : job.error.english();
        finishKept();
        return;
    }
    if (barGrid(_document) != _barGrid) {
        _kept[QStringLiteral("fillError")] = QStringLiteral(
            "The document's bars changed while the model was writing the rest of the range - it was not written.");
        finishKept();
        return;
    }
    const UiText live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        _kept[QStringLiteral("fillError")] = live.english();
        finishKept();
        return;
    }
    // Scored on the gap alone, the user's pick is not asked again: the kept
    // variant is what they chose, this only completes it.
    const QSet<int> scale = scaleAt(_document, _request.startTick);
    const QVector<double> around = fitProfile(_fillFrom, _request.endTick);
    const double qpb = barQuarters();
    QList<int> promptOnsets;
    for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
    const int promptGrid = MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
    const QList<int> wanted = sortedChannels(_fillChannels);
    QList<SongPlan::Score> scores;
    for (int i = 0; i < job.variants.size(); ++i) {
        const GeneratedSplice::Analysis a = GeneratorService::analysis(job, i);
        SongPlan::ScoreInput in;
        in.ticksPerBar = int(std::lround(double(a.ticksPerQuarter) * qpb));
        in.sectionBars = _fillBars;
        in.scale = scale;
        in.songProfile = around;
        in.gridPerQuarter = promptGrid;
        in.sectionStartTick = int(std::lround(double(_fillFrom - job.prompt.startTick) * double(a.ticksPerQuarter)
                                              / double(qMax(1, job.prompt.ticksPerQuarter))));
        in.wantedChannels = wanted;
        in.wantDrums = _fillChannels.contains(9);
        in.placedOnly = true;
        in.placedChannels = _fillChannels;
        scores.append(SongPlan::scoreVariant(a, in));
    }
    QList<int> order = SongPlan::candidates(scores, int(scores.size()));
    QList<int> rest;
    for (int i = 0; i < scores.size(); ++i) {
        if (!order.contains(i)) rest << i;
    }
    std::stable_sort(rest.begin(), rest.end(),
                     [&scores](int a, int b) { return scores.at(a).total > scores.at(b).total; });
    order += rest;
    // a channel that got notes in the gap meanwhile keeps them
    QSet<int> channels = _fillChannels;
    for (int ch : wanted) {
        if (SongAssembly::notesStartingIn(_document, _fillFrom, _request.endTick, {ch}) > 0) channels.remove(ch);
    }
    int notes = 0, used = -1;
    bool joined = false;
    for (int i : order) {
        if (channels.isEmpty()) break;
        UiText error;
        notes = _keptStep.add([this, &job, i, &channels, &error]() { return placeFill(job, i, channels, &error); },
                              &joined);
        if (notes > 0) {
            used = i;
            break;
        }
    }
    _fillNotes = qMax(0, notes);
    if (used >= 0) {
        ++_fillRunsUsed;
        _keptNotes += notes;
        if (!joined) _fillSeparate = true;
        GeneratorService::recordRunDensity(job, used, _fillFrom, _fillBars, qpb, _fillVoices);
    }
    fillOrFinish();
}

int CreatorSession::placeFill(const GeneratorService::Job &job, int variant, const QSet<int> &channels,
                              UiText *error) {
    MidiFile *doc = _document;
    MidiFile *generated = GeneratorService::loadVariant(job.variants.at(variant), error);
    if (!generated) {
        return -1;
    }
    const GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, job.prompt, QStringLiteral("v%1").arg(variant + 1));
    QHash<int, MidiTrack *> tracks; // a track deleted meanwhile takes nothing
    for (auto it = _tracks.constBegin(); it != _tracks.constEnd(); ++it) {
        if (doc->tracks()->contains(it.value())) tracks.insert(it.key(), it.value());
    }
    int notes = 0;
    if (plan.ok) {
        const QString actor = _request.actor.isEmpty() ? QStringLiteral("MidiPilot") : _request.actor;
        notes = SongAssembly::placeContinuation(doc, plan, job.prompt, tracks, _fillFrom, _request.endTick,
                                                UiText::translate("CreatorSession", "%1 Creator: bars %2-%3 (end, v%4)")
                                                    .arg(actor).arg(firstBar()).arg(lastBar()).arg(variant + 1),
                                                0, channels);
    }
    // the document holds copies: the variant's own events go with its file
    GeneratorService::freeVariant(generated);
    return notes;
}

void CreatorSession::finishKept() {
    _filling = false;
    QJsonObject r = _kept;
    const int empty = emptyBars();
    const int filled = _fillRunsUsed > 0 ? qMax(0, _emptyBefore - empty) : 0;
    r[QStringLiteral("notes")] = _keptNotes;
    if (filled > 0) {
        r[QStringLiteral("filledBars")] = filled;
        r[QStringLiteral("fillRuns")] = _fillRunsUsed;
    }
    // bars that stayed silent at the end: the asker hears it instead of
    // reporting bars as written that are not
    if (empty > 0) {
        r[QStringLiteral("emptyBarsAtEnd")] = empty;
        r[QStringLiteral("emptyBarsNote")] =
            QStringLiteral("The written channels have no notes in the last %1 bar(s) of the range%2. write_passage "
                           "for those bars continues from there.")
                .arg(empty)
                .arg(_fillsDone > 0 ? QStringLiteral(", also after more runs") : QString());
    }
    // (the answer goes to MidiPilot's agent only: English, not translated)
    QString note = QStringLiteral("The user listened to the variants and kept v%1 for bars %2-%3.")
                       .arg(_keptVariant + 1).arg(firstBar()).arg(lastBar());
    if (filled > 0) {
        note += QStringLiteral(" It stopped before the end: %1 continued it and wrote %2 more bar(s) there.")
                    .arg(_fillRunsUsed == 1 ? QStringLiteral("a second run") : QStringLiteral("two more runs"))
                    .arg(filled);
    }
    note += _fillSeparate ? QStringLiteral(" The document was edited while the end was written: undo takes the end "
                                           "and the kept variant back in separate steps.")
                          : QStringLiteral(" One undo step takes it back.");
    note += QStringLiteral(" The model did not hear the other notes in those bars while it wrote; the variants were "
                           "ordered by how well they fit them.");
    r[QStringLiteral("note")] = note;
    _keptStep.clear();
    finish(r);
}

bool CreatorSession::discard(UiText *error) {
    if (!isWaitingForPick()) {
        *error = UiText::translate("CreatorSession", "No variants wait for a pick.");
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
    r[QStringLiteral("model")] = modelText();
    r[QStringLiteral("backend")] = _job.backend.english();
    r[QStringLiteral("note")] = QStringLiteral("The user listened to the variants and kept none - bars %1-%2 are as "
                                               "they were. Ask what should be different (other bars, other channels, "
                                               "calmer or wilder) before writing again.")
                                    .arg(firstBar()).arg(lastBar());
    // "Keep None leaves everything as it was": an empty track made for this
    // part goes too
    dropAddedEmptyTracks(&r);
    qCInfo(generatorLog) << "creator session" << _run << "- none kept";
    finish(r);
    return true;
}

QStringList CreatorSession::dropAddedEmptyTracks(QJsonObject *result) {
    const QStringList removed = removeAddedEmptyTracks();
    if (removed.isEmpty() || !result) {
        return removed;
    }
    QJsonArray names;
    for (const QString &name : removed) names.append(name);
    (*result)[QStringLiteral("removedEmptyTracks")] = names;
    const QString said = QStringLiteral("The empty track(s) %1 made for this part were removed again (one undo step "
                                        "brings them back); add_instrument_track makes one anew before another try.")
                             .arg(removed.join(QStringLiteral(", ")));
    const QString note = result->value(QStringLiteral("note")).toString();
    (*result)[QStringLiteral("note")] = note.isEmpty() ? said : note + QLatin1Char(' ') + said;
    return removed;
}

void CreatorSession::noteAddedTrack(MidiFile *file, MidiTrack *track) {
    if (!file || !track) {
        return;
    }
    // forget tracks of closed documents and ones that are gone
    for (int i = int(_addedTracks.size()) - 1; i >= 0; --i) {
        const auto &entry = _addedTracks.at(i);
        if (!entry.first || !entry.first->tracks()->contains(entry.second)) {
            _addedTracks.removeAt(i);
        }
    }
    _addedTracks.append(qMakePair(QPointer<MidiFile>(file), track));
}

QStringList CreatorSession::removeAddedEmptyTracks() {
    QStringList names;
    MidiFile *doc = _document;
    if (!doc) {
        return names;
    }
    QList<MidiTrack *> empty;
    for (int ch : _channels) {
        MidiTrack *track = _tracks.value(ch, nullptr);
        bool added = false;
        for (const auto &entry : std::as_const(_addedTracks)) {
            added = added || (entry.first == doc && entry.second == track);
        }
        if (!added || !doc->tracks()->contains(track) || empty.contains(track)) {
            continue;
        }
        bool hasNotes = false;
        for (int c = 0; c < 16 && !hasNotes; ++c) {
            const QMultiMap<int, MidiEvent *> *map = doc->channel(c)->eventMap();
            for (auto it = map->constBegin(); it != map->constEnd() && !hasNotes; ++it) {
                hasNotes = it.value()->track() == track && dynamic_cast<NoteOnEvent *>(it.value());
            }
        }
        if (!hasNotes) {
            empty << track;
        }
    }
    if (empty.isEmpty() || doc->numTracks() - int(empty.size()) < 1) {
        return names;
    }
    stopPlayback(); // no edit under a playing preview or the playing document
    const QString actor = _request.actor.isEmpty() ? QStringLiteral("MidiPilot") : _request.actor;
    doc->protocol()->startNewAction(UiText::translate("CreatorSession", "%1 Creator: remove empty track").arg(actor));
    for (MidiTrack *track : empty) {
        const QString name = track->name();
        if (doc->removeTrack(track)) {
            names << name;
        }
    }
    doc->protocol()->endAction();
    for (int i = int(_addedTracks.size()) - 1; i >= 0; --i) {
        if (empty.contains(_addedTracks.at(i).second)) _addedTracks.removeAt(i);
    }
    return names;
}

QJsonArray CreatorSession::instrumentNames(const QList<int> &programs) {
    QJsonArray names;
    for (int program : programs) {
        names.append(MidiFile::gmInstrumentNameEnglish(program)); // handed to the AI: English
    }
    return names;
}

bool CreatorSession::generateAgain(UiText *error) {
    if (!isWaitingForPick()) {
        *error = UiText::translate("CreatorSession", "No variants wait for a pick.");
        return false;
    }
    GeneratorService *service = GeneratorService::instance();
    if (service->isBusy()) {
        *error = UiText::translate("CreatorSession", "A generation is running - wait for it first.");
        return false;
    }
    // asked before the variant in the document goes: a run that cannot start
    // leaves the offer as it is
    const UiText blocked = service->refusalFor(_generatorRequest.model, this);
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    takeBackPreview();
    _barGrid = barGrid(_document); // the grid the new variants are measured on
    _waiting = false;
    // kept until the new ones are here: a run that fails brings them back
    _previousJob = _job;
    _previousScores = _scores;
    _previousEntryTicks = _entryTicks;
    _regenerating = true;
    if (!generate(error)) {
        _regenerating = false;
        _waiting = true; // the old variants stay on offer
        return false;
    }
    if (_active) { // (a run that ended already has closed the window with its answer)
        showDialog(true, UiText::translate("CreatorSession", "The MIDI model writes new variants for bars %1-%2...")
                             .arg(firstBar()).arg(lastBar()));
    }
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
    // An empty track add_instrument_track made for these bars goes again, as
    // with Keep None (one undo step); a track that holds notes - a kept
    // variant's too - stays. Nobody waits for an answer any more, so the
    // status bar says it.
    const QStringList removed = removeAddedEmptyTracks();
    if (!removed.isEmpty()) {
        qCInfo(generatorLog) << "creator session" << _run << "- stopped, removed" << removed.size()
                             << "empty track(s) it had added";
        if (_mainWindow) {
            _mainWindow->statusBar()->showMessage(
                tr("MidiPilot's Creator stopped: the empty track(s) %1 made for this part were removed again "
                   "(Undo brings them back).", nullptr, int(removed.size())).arg(removed.join(QStringLiteral(", "))),
                10000);
        }
    }
    // a kept variant and the end written so far are the user's: they stay
    _keptStep.clear();
    _filling = false;
    _regenerating = false;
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
