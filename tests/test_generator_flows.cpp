/*
 * test_generator_flows
 *
 * MidiCreator: the generator's multi-step flows, with a scripted run in
 * place of a server or a model (GeneratorService::setRunOverrideForTests).
 * The test plays the backend: it sees each run's request and ends the run
 * with variants, a failure or a cancel, the way a backend reports it.
 *
 *  1. The Song Builder: the score picks the variant that fills a section; a
 *     kept variant that stops early gets a run that fills its empty end,
 *     joined into the section's undo step; a build waiting for the user's
 *     pick holds the generator (a foreign start and MidiPilot's Creator are
 *     refused), Stop takes the variant placed for listening back out and
 *     Resume offers the same variants again without a new run; a failed
 *     "Generate Again" brings the earlier variants back; a run cancelled
 *     elsewhere stops the build and Resume builds the section anew, also
 *     after a Stop while the model writes.
 *  2. MidiPilot's Creator (CreatorSession): a variant placed for listening
 *     replaces the range's notes on the written channel, the next one takes
 *     it back, the kept one is one undo step; Keep None leaves the bars (and
 *     the unmodified state) as they were; a failed "Generate Again" brings the
 *     earlier variants back on offer; the answer never comes inside the call.
 *
 * Harness: the REAL MidiFile/Protocol stack and the real GeneratorService,
 * SongBuilder and CreatorSession; the GUI periphery is ODR-shimmed
 * (Appearance, EventWidget, the MainWindow methods the flows call - the song
 * a build opens is read into a real MidiFile -, the pick window and the
 * preview player, which a session without a main window never shows).
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QHideEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QSignalSpy>

#include <algorithm>
#include <climits>
#include <cmath>

#include "support/ScramblingTranslator.h"

#include "../src/AppPaths.h"
#include "../src/generator/CreatorSession.h"
#include "../src/generator/GeneratorService.h"
#include "../src/generator/GeneratorTools.h"
#include "../src/generator/MidiComposerBackend.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/generator/ModelChoice.h"
#include "../src/generator/SongAssembly.h"
#include "../src/generator/SongBuilder.h"
#include "../src/generator/SongPlan.h"
#include "../src/generator/VariantPickDialog.h"
#include "../src/generator/VariantPreview.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"

#include "../src/gui/Appearance.h"
QColor Appearance::borderColor() { return QColor(); }
QColor *Appearance::channelColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}
QColor *Appearance::trackColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}

#include "../src/gui/EventWidget.h"
void EventWidget::setEvents(QList<MidiEvent *>) {}
void EventWidget::reload() {}
QList<MidiEvent *> EventWidget::events() { return {}; }

#include "../src/gui/MainWindow.h"
// The song a build opens: its bytes read into a real document, as the editor
// does (no tab, no window).
MidiFile *MainWindow::openGeneratedDocument(const QByteArray &smf, const QString &, UiText *error, const QString &) {
    MidiFile *file = MidiFile::fromSmf(smf);
    if (!file && error) *error = UiText::verbatim(QStringLiteral("the song could not be read"));
    return file;
}
int MainWindow::documentListIndexOf(MidiFile *) const { return -1; }
QString MainWindow::documentShownTitle(MidiFile *) const { return QString(); }
MidiFile *MainWindow::getFile() { return nullptr; }
void MainWindow::stop(bool, bool, bool) {}

#include "../src/midi/MidiPlayer.h"
bool MidiPlayer::isPlaying() { return false; }

// The preview player: nothing plays in a test.
VariantPreview::VariantPreview(QObject *parent) : QObject(parent) {}
VariantPreview::~VariantPreview() = default;
VariantPreview *VariantPreview::instance() {
    static VariantPreview *preview = new VariantPreview(QCoreApplication::instance());
    return preview;
}
void VariantPreview::stop() {}

// The pick window: a session without a main window never makes one; the test
// answers through the VariantPicker interface the window would use.
VariantPickDialog::VariantPickDialog(MainWindow *, VariantPicker *, QWidget *parent) : QDialog(parent) {}
void VariantPickDialog::showOffer(bool) {}
void VariantPickDialog::present(bool) {}
void VariantPickDialog::waitForNext(const QString &) {}
void VariantPickDialog::setStatusText(const QString &) {}
void VariantPickDialog::reject() { QDialog::reject(); }
void VariantPickDialog::hideEvent(QHideEvent *event) { QDialog::hideEvent(event); }

using MidiSnippet::RawEvent;
using Mode = MidiComposerBackend::Mode;

namespace {

// SongBuilder::start() needs a main window only to open the song's tab and
// to stop a playback - both through the shimmed methods above, which never
// read the object. A zeroed block of the right size stands in for it.
MainWindow *fakeMainWindow() {
    alignas(MainWindow) static unsigned char storage[sizeof(MainWindow)] = {};
    return reinterpret_cast<MainWindow *>(storage);
}

QByteArray noteBytes(int ch, int pitch, bool on) {
    QByteArray b;
    b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 90 : 0));
    return b;
}

QByteArray programBytes(int ch, int program) {
    QByteArray b;
    b.append(char(0xC0 | ch)).append(char(program));
    return b;
}

// One part of a composed variant: a note per quarter from quarter \a from.
struct Part {
    int channel = 0;
    int program = 0;
    QList<int> pitches;
    int from = 0;
};

QByteArray composed(const QList<Part> &parts) {
    QList<QList<RawEvent>> tracks;
    tracks.append(QList<RawEvent>());
    for (const Part &p : parts) {
        QList<RawEvent> t;
        t.append({0, 0, programBytes(p.channel, p.program)});
        for (int i = 0; i < p.pitches.size(); ++i) {
            const int at = (p.from + i) * 480;
            t.append({at, 2, noteBytes(p.channel, p.pitches.at(i), true)});
            t.append({at + 400, 1, noteBytes(p.channel, p.pitches.at(i), false)});
        }
        tracks.append(t);
    }
    return MidiSnippet::writeSmf(480, tracks);
}

// A note a continuation adds, at DOCUMENT ticks and channels.
struct Added {
    int tick = 0;
    int channel = 0;
    int pitch = 0;
};

// What midi-composer returns for a continue job: the prompt as it was sent
// (its notes on the model's channels, in the model's track order), then the
// new notes - at 480 ticks per quarter from the prompt's start.
QByteArray continuationOf(const GeneratorService::Job &job, const QList<Added> &added) {
    const MidiSnippet::Result &p = job.prompt;
    const double scale = 480.0 / double(qMax(1, p.ticksPerQuarter));
    const QHash<int, int> modelChannel = MidiSnippet::modelChannels(p.channels);
    QList<QList<RawEvent>> tracks;
    tracks.append(QList<RawEvent>());
    for (int ch : MidiSnippet::modelTrackOrder(p.channels)) {
        const int out = modelChannel.value(ch, ch);
        QList<RawEvent> t;
        auto put = [&t, out](int at, int pitch) {
            t.append({at, 2, noteBytes(out, pitch, true)});
            t.append({at + 200, 1, noteBytes(out, pitch, false)});
        };
        for (const MidiSnippet::PromptNote &n : p.notes) {
            if (n.channel == ch) put(int(std::lround(n.tick * scale)), n.pitch);
        }
        for (const Added &a : added) {
            if (a.channel == ch) put(int(std::lround((a.tick - p.startTick) * scale)), a.pitch);
        }
        tracks.append(t);
    }
    return MidiSnippet::writeSmf(480, tracks);
}

QList<NoteOnEvent *> notesOn(MidiFile *f, int ch, int from = 0, int to = INT_MAX) {
    QList<NoteOnEvent *> out;
    QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
    for (auto it = map->begin(); it != map->end(); ++it) {
        auto *on = dynamic_cast<NoteOnEvent *>(it.value());
        if (on && it.key() >= from && it.key() < to) out << on;
    }
    return out;
}

QList<int> pitchesOn(MidiFile *f, int ch, int from = 0, int to = INT_MAX) {
    QList<int> out;
    for (NoteOnEvent *on : notesOn(f, ch, from, to)) out << on->note();
    return out; // in time order
}

// ---- the Song Builder's material (480 per quarter, 4/4: a bar is 1920) ----

const QList<int> kTune = {72, 74, 76, 77, 79, 81, 83, 84};      // the flute (73), 8 pitches
const QList<int> kOtherTune = {84, 83, 81, 79, 77, 76, 74, 72};
const QList<int> kBass = {36, 41, 43, 38, 40, 45, 47, 36};      // the bass (33)

// A plan of one compose section of \a bars bars: flute (lead) and bass.
SongPlan::Plan flowPlan(int bars) {
    const QJsonObject section{{"name", "Intro"}, {"bars", bars}, {"source", "compose"},
                              {"instruments", QJsonArray{73, 33}}, {"drums", false}};
    const QJsonObject plan{{"title", "Flow"}, {"bpm", 120}, {"timeSignature", "4/4"}, {"key", "C"},
                           {"band", QJsonArray{73, 33}}, {"lead", 73}, {"drumKit", "None"},
                           {"sections", QJsonArray{section}}};
    return SongPlan::parse(QString::fromUtf8(QJsonDocument(plan).toJson()));
}

// Both instruments through two bars.
QByteArray fullVariant(const QList<int> &tune = kTune) {
    return composed({{0, 73, tune, 0}, {1, 33, kBass, 0}});
}

// Half a bar of the tune and one bar of bass: it fills a quarter of two bars.
QByteArray shortVariant() {
    return composed({{0, 73, {72, 76}, 0}, {1, 33, kBass.mid(0, 4), 0}});
}

// ---- the Creator's document (192 per quarter, 4/4: a bar is 768) ----

const QList<int> kMelody = {60, 62, 64, 65, 67, 69, 71, 72};

// "Melody" on channel 0: a quarter note on every beat of bars 1-4. Unmodified.
MidiFile *melodySong() {
    MidiFile *f = new MidiFile();
    MidiTrack *melody = f->track(1);
    melody->setName(QStringLiteral("Melody"));
    melody->assignChannel(0);
    for (int beat = 0; beat < 16; ++beat) {
        f->channel(0)->insertNote(kMelody.at(beat % 8), beat * 192, beat * 192 + 180, 90, melody, false);
    }
    f->setSaved(true);
    return f;
}

constexpr int kRangeStart = 2 * 768;  // bars 3-4
constexpr int kRangeEnd = 4 * 768;

// A variant for the Creator's range: \a pitches, one per quarter of bars 3-4.
QByteArray rangeVariant(const GeneratorService::Job &job, const QList<int> &pitches) {
    QList<Added> added;
    for (int i = 0; i < pitches.size(); ++i) added.append({kRangeStart + i * 192, 0, pitches.at(i)});
    return continuationOf(job, added);
}

const QList<int> kWritten = {67, 65, 64, 62, 60, 62, 64, 67};
const QList<int> kWrittenToo = {72, 71, 69, 67, 65, 64, 62, 60};

} // namespace

class TestGeneratorFlows : public QObject {
    Q_OBJECT

private:
    QList<MidiComposerBackend::Request> _runs;  ///< every run start() handed to "the backend"

    static GeneratorService *service() { return GeneratorService::instance(); }
    // the running job ends as a backend ends it
    static void finishRun(const QList<QByteArray> &variants) {
        emit service()->backend()->finished(variants, 1200, 42);
    }
    static void failRun(const QString &error) { emit service()->backend()->failed(UiText::verbatim(error)); }
    bool waitForRuns(int count) {
        return QTest::qWaitFor([this, count]() { return _runs.size() >= count; }, 5000);
    }
    const GeneratorService::Job *runningJob() const { return service()->job(service()->runningJobId()); }

    // Starts MidiPilot's Creator on bars 3-4 of \a doc (channel 0); \a answer
    // gets the asker's answer.
    bool startCreator(MidiFile *doc, QJsonObject *answer, bool *answered, UiText *error) {
        CreatorSession::Request request;
        request.document = doc;
        request.startTick = kRangeStart;
        request.endTick = kRangeEnd;
        request.channels = {0};
        request.actor = QStringLiteral("MidiPilot");
        return CreatorSession::instance()->start(request, nullptr,
                                                 [answer, answered](const QJsonObject &r) {
                                                     *answer = r;
                                                     *answered = true;
                                                 },
                                                 error);
    }

private slots:
    void initTestCase() {
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTests"), QStringLiteral("generator_flows"));
        AppPaths::settings()->clear();
        ModelChoice::forgetChosenForTests();
        service()->setRunOverrideForTests([this](const MidiComposerBackend::Request &request) { _runs.append(request); });
    }

    void init() {
        _runs.clear();
        // what earlier runs taught about each model's density changes the budgets
        AppPaths::settings()->remove(QStringLiteral("Generator/density"));
    }

    void cleanup() {
        SongBuilder::instance()->stop();
        CreatorSession::instance()->cancel();
        if (service()->isBusy()) service()->cancel();
    }

    void cleanupTestCase() {
        service()->setRunOverrideForTests(nullptr);
        AppPaths::settings()->clear();
    }

    // ---- the Song Builder --------------------------------------------------------------

    // The score picks the variant that fills the section (not the first one),
    // the section and its marker are ONE undo step, and the generator is free
    // again when the build is done.
    void build_scorePicksTheVariantThatFillsTheSection() {
        const SongPlan::Plan plan = flowPlan(2);
        QVERIFY2(plan.ok, qPrintable(plan.error.english()));
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy finished(builder, &SongBuilder::finished);
        QSignalSpy failed(builder, &SongBuilder::failed);
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), SongBuilder::Options(), QStringLiteral("a test"), &error),
                 qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(song);
        QVERIFY(waitForRuns(1));
        QCOMPARE(_runs.last().mode, Mode::Compose);
        QCOMPARE(_runs.last().instrumentPrograms, QList<int>({73, 33})); // the lead first
        QCOMPARE(_runs.last().bpm, 120);
        QCOMPARE(_runs.last().timeSignature, QStringLiteral("4/4"));
        QVERIFY(builder->isBuildJob(service()->runningJobId()));

        const int stepsBefore = song->protocol()->stepsBack();
        finishRun({shortVariant(), fullVariant()});
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(failed.count(), 0);
        QCOMPARE(_runs.size(), 1); // nothing was left empty: no run for the end
        const QList<SongBuilder::SectionResult> results = builder->results();
        QCOMPARE(results.size(), 1);
        QVERIFY2(results.first().how.english().contains(QStringLiteral("v2")), qPrintable(results.first().how.english()));
        QCOMPARE(results.first().emptyBarsAtEnd, 0);
        QCOMPARE(pitchesOn(song, 0), kTune);
        QCOMPARE(notesOn(song, 1).size(), kBass.size());
        QCOMPARE(song->protocol()->stepsBack(), stepsBefore + 1);
        QVERIFY(!builder->isRunning());
        QVERIFY(service()->refusalFor(QString()).isEmpty());
    }

    // A kept variant that stops after two of four bars: one more run continues
    // the song from the first empty bar, its notes fill the end - joined into
    // the section's undo step, so one undo takes the whole section back.
    void build_anEmptyEndIsFilledByAnotherRun() {
        const SongPlan::Plan plan = flowPlan(4);
        QVERIFY2(plan.ok, qPrintable(plan.error.english()));
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy finished(builder, &SongBuilder::finished);
        QSignalSpy failed(builder, &SongBuilder::failed);
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), SongBuilder::Options(), QStringLiteral("a test"), &error),
                 qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(song);
        QVERIFY(waitForRuns(1));
        const int stepsBefore = song->protocol()->stepsBack();
        finishRun({fullVariant()}); // bars 1-2 only
        QVERIFY(waitForRuns(2));
        QCOMPARE(_runs.last().mode, Mode::Continue);
        const GeneratorService::Job *fill = runningJob();
        QVERIFY(fill);
        QVERIFY(fill->owner == builder);
        QCOMPARE(fill->prompt.endTick, 2 * 1920); // the song up to its first empty bar
        QCOMPARE(fill->prompt.channels, QList<int>({0, 1}));
        QCOMPARE(song->protocol()->stepsBack(), stepsBefore + 1);

        QList<Added> added;
        for (int q = 0; q < 8; ++q) {
            added.append({2 * 1920 + q * 480, 0, kOtherTune.at(q)});
            added.append({2 * 1920 + q * 480, 1, kBass.at(q)});
        }
        finishRun({continuationOf(*fill, added)});
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(failed.count(), 0);
        QCOMPARE(_runs.size(), 2);
        const SongBuilder::SectionResult r = builder->results().value(0);
        QCOMPARE(r.emptyBarsAtEnd, 0);
        QCOMPARE(r.filledBars, 2);
        QCOMPARE(r.fillRuns, 1);
        QCOMPARE(pitchesOn(song, 0, 2 * 1920, 4 * 1920), kOtherTune);
        QCOMPARE(notesOn(song, 1, 2 * 1920, 4 * 1920).size(), 8);
        QCOMPARE(song->protocol()->stepsBack(), stepsBefore + 1);
        song->protocol()->undo(false);
        QCOMPARE(notesOn(song, 0).size() + notesOn(song, 1).size(), 0);
    }

    // Waiting for the user's pick, the build holds the generator: another
    // caller's run and MidiPilot's Creator are refused. Stop takes the variant
    // placed for listening out of the song; Resume offers the same variants
    // without a new run, and the one chosen is placed.
    void build_stopWhilePickingAndResumeKeepsTheOffer() {
        const SongPlan::Plan plan = flowPlan(2);
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy wanted(builder, &SongBuilder::pickWanted);
        QSignalSpy finished(builder, &SongBuilder::finished);
        SongBuilder::Options options;
        options.userPicks = true;
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), options, QStringLiteral("a test"), &error), qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(waitForRuns(1));
        finishRun({fullVariant(), fullVariant(kOtherTune)});
        QTRY_COMPARE(wanted.count(), 1);
        QVERIFY(builder->isWaitingForPick());
        QCOMPARE(builder->pickOffer().variants.size(), 2);

        // nobody else's run takes the generator from the next section
        MidiComposerBackend::Request foreign;
        foreign.mode = Mode::Compose;
        QCOMPARE(service()->start(foreign, MidiSnippet::Result(), nullptr, QStringLiteral("someone else"), nullptr,
                                  &error),
                 0);
        QVERIFY2(error.english().contains(QStringLiteral("A song is being built")), qPrintable(error.english()));
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        error = UiText();
        QVERIFY(!startCreator(doc, &answer, &answered, &error));
        QVERIFY2(error.english().contains(QStringLiteral("A song is being built")), qPrintable(error.english()));
        QCOMPARE(_runs.size(), 1);

        // a variant for listening, then Stop: it leaves the song
        QVERIFY2(builder->previewVariant(1, &error) > 0, qPrintable(error.english()));
        QCOMPARE(builder->previewedVariant(), 1);
        QCOMPARE(pitchesOn(song, 0), kOtherTune);
        builder->stop();
        QVERIFY(!builder->isWaitingForPick());
        QVERIFY(notesOn(song, 0).isEmpty());
        QVERIFY(builder->canResume());
        QVERIFY(service()->refusalFor(QString()).isEmpty()); // a stopped build holds nothing

        // Resume: the same variants again, no run
        QVERIFY2(builder->resume(&error), qPrintable(error.english()));
        QTRY_COMPARE(wanted.count(), 2);
        QCOMPARE(_runs.size(), 1);
        QCOMPARE(builder->pickOffer().variants.size(), 2);
        QVERIFY(!service()->refusalFor(QString()).isEmpty());
        QVERIFY2(builder->choose(0, &error), qPrintable(error.english()));
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(pitchesOn(song, 0), kTune);
        const QString how = builder->results().value(0).how.english();
        QVERIFY2(how.contains(QStringLiteral("v1")) && how.contains(QStringLiteral("your pick")), qPrintable(how));
    }

    // "Generate Again" that fails (a quota, a queue): the variants that waited
    // are offered again - and the score can still pick from them.
    void build_failedGenerateAgainBringsTheOfferBack() {
        const SongPlan::Plan plan = flowPlan(2);
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy wanted(builder, &SongBuilder::pickWanted);
        QSignalSpy finished(builder, &SongBuilder::finished);
        QSignalSpy failed(builder, &SongBuilder::failed);
        SongBuilder::Options options;
        options.userPicks = true;
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), options, QStringLiteral("a test"), &error), qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(waitForRuns(1));
        finishRun({shortVariant(), fullVariant()});
        QTRY_COMPARE(wanted.count(), 1);

        QVERIFY2(builder->generateAgain(&error), qPrintable(error.english()));
        QCOMPARE(_runs.size(), 2);
        QVERIFY(!builder->isWaitingForPick());
        failRun(QStringLiteral("You have exceeded your GPU quota."));
        QTRY_COMPARE(wanted.count(), 2);
        QCOMPARE(failed.count(), 0);
        QVERIFY(builder->isWaitingForPick());
        QCOMPARE(builder->pickOffer().variants.size(), 2);
        // the score takes over: the variant that fills the section
        QVERIFY2(builder->handOver(&error), qPrintable(error.english()));
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(pitchesOn(song, 0), kTune);
    }

    // A build's run cancelled elsewhere (the MidiCreator tab) stops the build;
    // Resume builds the section again. Stop while the model writes cancels
    // the build's own run, and Resume runs it anew too.
    void build_aCancelledRunStopsTheBuildAndResumeRunsItAgain() {
        const SongPlan::Plan plan = flowPlan(2);
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy finished(builder, &SongBuilder::finished);
        QSignalSpy failed(builder, &SongBuilder::failed);
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), SongBuilder::Options(), QStringLiteral("a test"), &error),
                 qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(waitForRuns(1));
        service()->cancel();
        QTRY_COMPARE(failed.count(), 1);
        QVERIFY2(failed.first().first().value<UiText>().english().contains(QStringLiteral("cancelled")),
                 qPrintable(failed.first().first().value<UiText>().english()));
        QVERIFY(builder->canResume());
        QVERIFY(service()->refusalFor(QString()).isEmpty());

        QVERIFY2(builder->resume(&error), qPrintable(error.english()));
        QVERIFY(waitForRuns(2));
        builder->stop();
        QVERIFY(!service()->isBusy()); // its own run went with it
        QVERIFY(builder->canResume());
        QVERIFY2(builder->resume(&error), qPrintable(error.english()));
        QVERIFY(waitForRuns(3));
        finishRun({fullVariant()});
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(failed.count(), 1);
        QCOMPARE(pitchesOn(song, 0), kTune);
    }

    // "Generate Again" whose run cannot even start (here: a band track was
    // removed): the build does not end and lose the variants that waited -
    // they are offered again, and the call says why it did not start.
    void build_generateAgainThatCannotStartKeepsTheOffer() {
        const SongPlan::Plan plan = flowPlan(2);
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy wanted(builder, &SongBuilder::pickWanted);
        QSignalSpy failed(builder, &SongBuilder::failed);
        SongBuilder::Options options;
        options.userPicks = true;
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), options, QStringLiteral("a test"), &error), qPrintable(error.english()));
        MidiFile *song = builder->song();
        QVERIFY(waitForRuns(1));
        finishRun({shortVariant(), fullVariant()});
        QTRY_COMPARE(wanted.count(), 1);

        song->protocol()->startNewAction(QStringLiteral("remove a track"));
        QVERIFY(song->removeTrack(song->track(2)));
        song->protocol()->endAction();
        error = UiText();
        QVERIFY(!builder->generateAgain(&error));
        QVERIFY2(error.english().contains(QStringLiteral("earlier ones wait")), qPrintable(error.english()));
        QCOMPARE(_runs.size(), 1);
        QCOMPARE(failed.count(), 0);
        QVERIFY(builder->isRunning());
        QVERIFY(builder->isWaitingForPick());
        QCOMPARE(wanted.count(), 2);
        QCOMPARE(builder->pickOffer().variants.size(), 2);
    }

    // Resume of a build whose variants waited for a pick, while someone else's
    // run has the generator: refused like any other Resume - the build would
    // take the generator back and its next run would find it busy.
    void build_resumeOfAPickWaitsForAForeignRun() {
        const SongPlan::Plan plan = flowPlan(2);
        SongBuilder *builder = SongBuilder::instance();
        QSignalSpy wanted(builder, &SongBuilder::pickWanted);
        SongBuilder::Options options;
        options.userPicks = true;
        UiText error;
        QVERIFY2(builder->start(plan, fakeMainWindow(), options, QStringLiteral("a test"), &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        finishRun({fullVariant(), fullVariant(kOtherTune)});
        QTRY_COMPARE(wanted.count(), 1);
        builder->stop();
        QVERIFY(builder->canResume());

        MidiComposerBackend::Request foreign;
        foreign.mode = Mode::Compose;
        QVERIFY2(service()->start(foreign, MidiSnippet::Result(), nullptr, QStringLiteral("someone else"), nullptr,
                                  &error),
                 qPrintable(error.english()));
        error = UiText();
        QVERIFY(!builder->resume(&error));
        QVERIFY2(error.english().contains(QStringLiteral("generation is running")), qPrintable(error.english()));
        QVERIFY(!builder->isRunning());
        service()->cancel();

        QVERIFY2(builder->resume(&error), qPrintable(error.english()));
        QTRY_COMPARE(wanted.count(), 2);
        QCOMPARE(builder->pickOffer().variants.size(), 2);
    }

    // ---- the generate_midi tool ---------------------------------------------------------

    // generate_midi answers when its run ends (with the job's summary), never
    // inside the call; while the run is out its variants are refused; the
    // variants count from 1; the tool's cancel handle ends a run it started
    // and nothing is answered for that one.
    void tool_generateMidiAnswersWhenTheRunEnds() {
        const QJsonObject args{{"mode", "compose"}, {"instruments", QJsonArray{73, 33}}};
        int calls = 0;
        QJsonObject result;
        const std::function<void()> cancel = GeneratorTools::executeAsync(
            QStringLiteral("generate_midi"), args, nullptr, nullptr, QStringLiteral("MidiPilot"),
            [&](const QJsonObject &r) {
                ++calls;
                result = r;
            });
        QVERIFY(waitForRuns(1));
        QCOMPARE(_runs.last().mode, Mode::Compose);
        QCOMPARE(_runs.last().instrumentPrograms, QList<int>({73, 33}));
        const int jobId = service()->runningJobId();
        QVERIFY(jobId != 0);
        QCOMPARE(calls, 0);
        QJsonObject r = GeneratorTools::execute(QStringLiteral("get_generated_variant"),
                                                QJsonObject{{"jobId", jobId}, {"variant", 1}, {"maxNotes", 50}},
                                                nullptr, nullptr, QString());
        QVERIFY(!r.value(QStringLiteral("success")).toBool(true));
        QVERIFY2(r.value(QStringLiteral("error")).toString().contains(QStringLiteral("still running")),
                 qPrintable(r.value(QStringLiteral("error")).toString()));

        finishRun({shortVariant(), fullVariant()});
        QTRY_COMPARE(calls, 1);
        QVERIFY2(result.value(QStringLiteral("success")).toBool(), qPrintable(result.value("error").toString()));
        QCOMPARE(result.value(QStringLiteral("jobId")).toInt(), jobId);
        QCOMPARE(result.value(QStringLiteral("variants")).toArray().size(), 2);
        // variant 1 is the first one: half a bar of tune and a bar of bass
        r = GeneratorTools::execute(QStringLiteral("get_generated_variant"),
                                    QJsonObject{{"jobId", jobId}, {"variant", 1}, {"maxNotes", 50}}, nullptr, nullptr,
                                    QString());
        QVERIFY2(r.value(QStringLiteral("success")).toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value(QStringLiteral("notes")).toArray().size(), 6);
        r = GeneratorTools::execute(QStringLiteral("get_generated_variant"),
                                    QJsonObject{{"jobId", jobId}, {"variant", 2}, {"maxNotes", 50}}, nullptr, nullptr,
                                    QString());
        QCOMPARE(r.value(QStringLiteral("notes")).toArray().size(), 16);
        for (int outside : {0, 3}) {
            r = GeneratorTools::execute(QStringLiteral("get_generated_variant"),
                                        QJsonObject{{"jobId", jobId}, {"variant", outside}, {"maxNotes", 50}}, nullptr,
                                        nullptr, QString());
            QVERIFY2(!r.value(QStringLiteral("success")).toBool(true), qPrintable(QString::number(outside)));
        }
        cancel(); // after the end: nothing happens
        QTest::qWait(20);
        QCOMPARE(calls, 1);

        // a second run, cancelled through the handle: the run ends, no answer
        calls = 0;
        const std::function<void()> cancelSecond = GeneratorTools::executeAsync(
            QStringLiteral("generate_midi"), args, nullptr, nullptr, QStringLiteral("MidiPilot"),
            [&](const QJsonObject &) { ++calls; });
        QVERIFY(waitForRuns(2));
        QVERIFY(service()->isBusy());
        cancelSecond();
        QVERIFY(!service()->isBusy());
        QTest::qWait(50);
        QCOMPARE(calls, 0);
    }

    // ---- MidiPilot's Creator ----------------------------------------------------------

    // The bars before the range are the prompt; a variant placed for listening
    // replaces the range's notes on the written channel, the next one takes it
    // back first, and the kept one stays as ONE undo step - the answer comes
    // after the call, never inside it.
    void creator_pickPlacesTakesBackAndKeepsOneUndoStep() {
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        UiText error;
        QVERIFY2(startCreator(doc, &answer, &answered, &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        QCOMPARE(_runs.last().mode, Mode::Continue);
        const GeneratorService::Job *job = runningJob();
        QVERIFY(job);
        QCOMPARE(job->prompt.endTick, kRangeStart);
        QCOMPARE(job->prompt.channels, QList<int>({0}));
        finishRun({rangeVariant(*job, kWritten), rangeVariant(*job, kWrittenToo)});
        CreatorSession *session = CreatorSession::instance();
        QTRY_VERIFY(session->isWaitingForPick());
        QCOMPARE(session->pickOffer().variants.size(), 2);
        QVERIFY(!answered);

        const QList<int> before = pitchesOn(doc, 0, 0, kRangeStart);
        const int steps = doc->protocol()->stepsBack();
        QVERIFY2(session->previewVariant(0, &error) == 8, qPrintable(error.english()));
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kWritten);
        QVERIFY2(session->previewVariant(1, &error) == 8, qPrintable(error.english()));
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kWrittenToo);
        QCOMPARE(session->previewedVariant(), 1);
        QCOMPARE(doc->protocol()->stepsBack(), steps + 1);

        QVERIFY2(session->choose(1, &error), qPrintable(error.english()));
        QVERIFY(!answered);
        QTRY_VERIFY(answered);
        QVERIFY2(answer.value(QStringLiteral("success")).toBool(), qPrintable(answer.value("error").toString()));
        QCOMPARE(answer.value(QStringLiteral("kept")).toString(), QStringLiteral("v2"));
        QCOMPARE(answer.value(QStringLiteral("notes")).toInt(), 8);
        QVERIFY(!answer.contains(QStringLiteral("emptyBarsAtEnd")));
        QVERIFY(!session->isBusy());
        QCOMPARE(_runs.size(), 1); // the kept variant fills the range: no run for its end
        QCOMPARE(pitchesOn(doc, 0, 0, kRangeStart), before);
        QCOMPARE(doc->protocol()->stepsBack(), steps + 1);
        doc->protocol()->undo(false);
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kMelody);
    }

    // Keep None: the variant placed for listening goes again, the range holds
    // its old notes, nothing is left to undo, and an unmodified document is
    // unmodified again. The asker hears that none was kept.
    void creator_keepNoneLeavesTheBarsAsTheyWere() {
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        UiText error;
        QVERIFY2(startCreator(doc, &answer, &answered, &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        const GeneratorService::Job *job = runningJob();
        QVERIFY(job);
        finishRun({rangeVariant(*job, kWritten), rangeVariant(*job, kWrittenToo)});
        CreatorSession *session = CreatorSession::instance();
        QTRY_VERIFY(session->isWaitingForPick());
        const int steps = doc->protocol()->stepsBack();
        QVERIFY2(session->previewVariant(0, &error) > 0, qPrintable(error.english()));
        QVERIFY(!doc->saved());

        QVERIFY2(session->discard(&error), qPrintable(error.english()));
        QTRY_VERIFY(answered);
        QVERIFY(answer.value(QStringLiteral("success")).toBool());
        QVERIFY(answer.contains(QStringLiteral("kept")));
        QVERIFY(answer.value(QStringLiteral("kept")).isNull());
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kMelody);
        QCOMPARE(doc->protocol()->stepsBack(), steps);
        QVERIFY(doc->saved());
        QVERIFY(!session->isBusy());
    }

    // "Generate Again" takes the variant placed for listening back before the
    // new run; when that run fails, the earlier variants are on offer again
    // (and say why) - the asker still waits and can still get one.
    void creator_failedGenerateAgainKeepsTheOffer() {
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        UiText error;
        QVERIFY2(startCreator(doc, &answer, &answered, &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        const GeneratorService::Job *job = runningJob();
        QVERIFY(job);
        finishRun({rangeVariant(*job, kWritten), rangeVariant(*job, kWrittenToo)});
        CreatorSession *session = CreatorSession::instance();
        QTRY_VERIFY(session->isWaitingForPick());
        QVERIFY2(session->previewVariant(1, &error) > 0, qPrintable(error.english()));

        QVERIFY2(session->generateAgain(&error), qPrintable(error.english()));
        QCOMPARE(_runs.size(), 2);
        QVERIFY(!session->isWaitingForPick());
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kMelody);
        failRun(QStringLiteral("You have exceeded your GPU quota."));
        QTRY_VERIFY(session->isWaitingForPick());
        const VariantPicker::Offer offer = session->pickOffer();
        QCOMPARE(offer.variants.size(), 2);
        // the title is shown only: it holds the note in the display language
        const QString note = QCoreApplication::translate(
            "CreatorSession", "New variants could not be made (%1) - the earlier ones are on offer again.");
        const QString tail = note.mid(note.indexOf(QLatin1String("%1")) + 2).toHtmlEscaped();
        QVERIFY2(offer.title.contains(tail), qPrintable(offer.title));
        QVERIFY(!answered);

        QVERIFY2(session->choose(0, &error), qPrintable(error.english()));
        QTRY_VERIFY(answered);
        QCOMPARE(answer.value(QStringLiteral("kept")).toString(), QStringLiteral("v1"));
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kWritten);
    }

    // A live session that begins while "Generate Again" runs cancels the run
    // (MainWindow::settleGeneratorForLiveSession): the earlier variants are not
    // offered again - the session refuses every pick - and the asker hears why.
    void creator_generateAgainCancelledByALiveSessionEnds() {
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        UiText error;
        QVERIFY2(startCreator(doc, &answer, &answered, &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        const GeneratorService::Job *job = runningJob();
        QVERIFY(job);
        finishRun({rangeVariant(*job, kWritten), rangeVariant(*job, kWrittenToo)});
        CreatorSession *session = CreatorSession::instance();
        QTRY_VERIFY(session->isWaitingForPick());
        QVERIFY2(session->generateAgain(&error), qPrintable(error.english()));
        QVERIFY(!session->isWaitingForPick());

        service()->setLiveSessionCheck([]() { return true; });
        service()->cancel();
        const bool waiting = session->isWaitingForPick();
        const bool busy = session->isBusy();
        service()->setLiveSessionCheck(nullptr); // (the answer was made already; it arrives a turn later)
        QTRY_VERIFY(answered);
        QVERIFY(!waiting);
        QVERIFY(!busy);
        QVERIFY(!answer.value(QStringLiteral("success")).toBool(true));
        QVERIFY2(answer.value(QStringLiteral("error")).toString().contains(QStringLiteral("live collaboration")),
                 qPrintable(answer.value(QStringLiteral("error")).toString()));
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kMelody); // the bars as they were
    }

    // Phase 54, the display bridge: a whole Creator round under a translator
    // that alters every sentence. The answer to MidiPilot stays English
    // (I18N-033, I18N-035: "tracks", "note"), the pick window's refusals are
    // translated, and the round decides what it decides without it.
    void creator_answerStaysEnglishUnderATranslator() {
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        MidiFile *doc = melodySong();
        QJsonObject answer;
        bool answered = false;
        UiText error;
        QVERIFY2(startCreator(doc, &answer, &answered, &error), qPrintable(error.english()));
        QVERIFY(waitForRuns(1));
        const GeneratorService::Job *job = runningJob();
        QVERIFY(job);
        finishRun({rangeVariant(*job, kWritten), rangeVariant(*job, kWrittenToo)});
        CreatorSession *session = CreatorSession::instance();
        QTRY_VERIFY(session->isWaitingForPick());
        // a refusal for the pick window: translated there, English underneath
        QCOMPARE(session->previewVariant(7, &error), -1);
        QCOMPARE(error.english(), QStringLiteral("There is no variant 8."));
        QCOMPARE(error.display(), ScramblingTranslator::scramble(QStringLiteral("There is no variant %1.")).arg(8));
        QVERIFY2(session->choose(1, &error), qPrintable(error.english()));
        QTRY_VERIFY(answered);
        QVERIFY(answer.value(QStringLiteral("success")).toBool());
        QCOMPARE(answer.value(QStringLiteral("kept")).toString(), QStringLiteral("v2"));
        const QString note = answer.value(QStringLiteral("note")).toString();
        QVERIFY2(note.startsWith(QStringLiteral("The user listened to the variants and kept v2")), qPrintable(note));
        const QString tracks = answer.value(QStringLiteral("tracks")).toString();
        QVERIFY2(!tracks.isEmpty() && !tracks.contains(ScramblingTranslator::scramble(QStringLiteral("channel"))),
                 qPrintable(tracks));
        QCOMPARE(pitchesOn(doc, 0, kRangeStart, kRangeEnd), kWrittenToo);
    }
};

QTEST_GUILESS_MAIN(TestGeneratorFlows)
#include "test_generator_flows.moc"
