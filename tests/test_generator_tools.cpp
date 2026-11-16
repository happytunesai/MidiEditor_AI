/*
 * test_generator_tools
 *
 * Experimental MidiCreator (playground): the tool layer that lets MidiPilot's
 * agent and MCP clients steer the generator - everything without network.
 *
 *  1. normalizeKey(): "Bb" / "F#m" / "Eb major" -> the Space's spelling.
 *  2. requestFromArgs(): compose and continue arguments -> request + prompt
 *     spec (defaults, clamping, de-duplicated programs) and the errors.
 *  3. The schemas are strict (every key required, no extra keys).
 *  4. MidiComposerBackend::resolveRequest(): GM programs -> the Space's
 *     names; unknown model / drum kit refused with the accepted values.
 *  5. GeneratorService::buildPrompt(): bars before a position, a range with
 *     a track filter, and the errors (no selection, invalid track).
 *  6. jobSummary() / variantNotes(): compose variant (meter, instruments,
 *     polyphony, truncation) and continue variant (new notes only, document
 *     ticks, bars and channels).
 *  7. insertVariant(): new tracks at the document ticks, one undo step with
 *     the actor in its label; the refusals (compose job, unknown job/variant,
 *     closed document, no main window).
 *  8. GeneratorAccount: the token comes from the Settings' provider profiles
 *     (shared profile > MidiPilot's active HF connection > first HF profile).
 *
 * Harness: the REAL MidiFile/MidiChannel/MidiTrack/Protocol/MidiEvent stack;
 * GUI periphery ODR-shimmed (Appearance, EventWidget, two MainWindow methods).
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QJsonArray>
#include <QJsonObject>
#include <QObject>

#include "../src/AppPaths.h"
#include "../src/ai/ProviderProfileStore.h"
#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/GeneratorAccount.h"
#include "../src/generator/GeneratorService.h"
#include "../src/generator/GeneratorTools.h"
#include "../src/generator/TranscribeTools.h"
#include "../src/generator/MidiComposerBackend.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/protocol/ProtocolStep.h"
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
MidiFile *MainWindow::openGeneratedDocument(const QByteArray &, const QString &, QString *error) {
    if (error) *error = QStringLiteral("stub");
    return nullptr;
}
int MainWindow::documentListIndexOf(MidiFile *) const { return -1; }

using MidiSnippet::RawEvent;
using Mode = MidiComposerBackend::Mode;

class TestGeneratorTools : public QObject {
    Q_OBJECT

private:
    static QString flat(const char *letter, const char *suffix = "") {
        return QLatin1String(letter) + QChar(0x266D) + QLatin1String(suffix);
    }
    static QString sharp(const char *letter, const char *suffix = "") {
        return QLatin1String(letter) + QChar(0x266F) + QLatin1String(suffix);
    }
    static QByteArray note(int ch, int pitch, bool on) {
        QByteArray b;
        b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 80 : 0));
        return b;
    }
    // 192 tpq, 4/4; track 1 "Melody" ch 0: a note on every beat of bars 1-4;
    // track 2 "Strings" ch 3: one whole note per bar.
    static MidiFile *makeSong() {
        MidiFile *f = new MidiFile();
        MidiTrack *melody = f->track(1);
        melody->setName(QStringLiteral("Melody"));
        melody->assignChannel(0);
        f->addTrack();
        MidiTrack *strings = f->tracks()->last();
        strings->setName(QStringLiteral("Strings"));
        strings->assignChannel(3);
        for (int beat = 0; beat < 16; ++beat) {
            f->channel(0)->insertNote(60 + beat % 12, beat * 192, beat * 192 + 180, 90, melody, false);
        }
        for (int bar = 0; bar < 4; ++bar) {
            f->channel(3)->insertNote(48 + bar, bar * 768, bar * 768 + 760, 70, strings, false);
        }
        return f;
    }
    static QList<NoteOnEvent *> notesOn(MidiFile *f, int ch) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(it.value())) out << on;
        }
        return out;
    }

private slots:

    void initTestCase() {
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTests"),
                                           QStringLiteral("generator_tools"));
    }

    // The generator's token comes from the Settings (provider profiles), never
    // from a field of its own: only a huggingface.co profile can share it, an
    // explicit choice wins, then MidiPilot's active HF connection, then the
    // first HF profile; a vanished choice falls back.
    void account_tokenFromTheSettings() {
        auto s = AppPaths::settings();
        s->clear();
        QVERIFY(GeneratorAccount::canShare(QStringLiteral("https://router.huggingface.co/v1")));
        QVERIFY(GeneratorAccount::canShare(QStringLiteral("https://skytnt-midi-composer.hf.space")));
        QVERIFY(!GeneratorAccount::canShare(QStringLiteral("https://openrouter.ai/api/v1")));
        QVERIFY(!GeneratorAccount::canShare(QString()));
        QString source = QStringLiteral("x");
        QVERIFY(GeneratorAccount::token(&source).isEmpty()); // nothing stored: anonymous

        auto profile = [](const QString &name, const QString &provider, const QString &url) {
            ProviderProfileStore::Profile p;
            p.name = name;
            p.provider = provider;
            p.baseUrl = url;
            return p;
        };
        QVERIFY(ProviderProfileStore::save(profile("OpenRouter", "openrouter", "https://openrouter.ai/api/v1"),
                                           QStringLiteral("sk-or-1")));
        QVERIFY(GeneratorAccount::token().isEmpty()); // not a Hugging Face host
        QVERIFY(ProviderProfileStore::save(profile("hf a", "custom", "https://router.huggingface.co/v1"),
                                           QStringLiteral("hf_aaa")));
        QVERIFY(ProviderProfileStore::save(profile("hf b", "custom", "https://router.huggingface.co/v1"),
                                           QStringLiteral("hf_bbb")));
        QCOMPARE(GeneratorAccount::candidateProfiles(), QStringList({"hf a", "hf b"}));
        QCOMPARE(GeneratorAccount::token(&source), QStringLiteral("hf_aaa")); // the first
        QVERIFY(source.contains("hf a"));

        // MidiPilot's active connection on the router beats "the first profile"
        s->setValue(QStringLiteral("AI/provider"), QStringLiteral("custom"));
        s->setValue(QStringLiteral("AI/api_base_url"), QStringLiteral("https://router.huggingface.co/v1"));
        s->setValue(QStringLiteral("AI/api_key"), QStringLiteral("hf_active"));
        QCOMPARE(GeneratorAccount::token(), QStringLiteral("hf_active"));

        // ... and the profile shared in the Settings beats both
        GeneratorAccount::setSharedProfile(QStringLiteral("hf b"));
        QCOMPARE(GeneratorAccount::token(&source), QStringLiteral("hf_bbb"));
        QVERIFY(source.contains("hf b"));
        // a profile that cannot share is not taken, a deleted one falls back
        GeneratorAccount::setSharedProfile(QStringLiteral("OpenRouter"));
        QCOMPARE(GeneratorAccount::token(), QStringLiteral("hf_active"));
        GeneratorAccount::setSharedProfile(QStringLiteral("hf b"));
        QVERIFY(ProviderProfileStore::remove(QStringLiteral("hf b")));
        QCOMPARE(GeneratorAccount::token(), QStringLiteral("hf_active"));
        GeneratorAccount::setSharedProfile(QString());
        QVERIFY(GeneratorAccount::sharedProfile().isEmpty());
        s->clear();
    }

    void normalizeKey() {
        QCOMPARE(GeneratorTools::normalizeKey("Bb"), flat("B"));
        QCOMPARE(GeneratorTools::normalizeKey("bb"), flat("B"));
        QCOMPARE(GeneratorTools::normalizeKey("F#m"), sharp("F", "m"));
        QCOMPARE(GeneratorTools::normalizeKey("C"), QStringLiteral("C"));
        QCOMPARE(GeneratorTools::normalizeKey("am"), QStringLiteral("Am"));
        QCOMPARE(GeneratorTools::normalizeKey("Eb major"), flat("E"));
        QCOMPARE(GeneratorTools::normalizeKey("C# minor"), sharp("C", "m"));
        QCOMPARE(GeneratorTools::normalizeKey(flat("B", "m")), flat("B", "m"));
        QCOMPARE(GeneratorTools::normalizeKey("auto"), QStringLiteral("auto"));
        QCOMPARE(GeneratorTools::normalizeKey(""), QStringLiteral("auto"));
        QCOMPARE(GeneratorTools::normalizeKey("H"), QStringLiteral("H")); // left alone
    }

    void requestFromArgs_compose() {
        const QJsonObject args{{"mode", "compose"},
                               {"instruments", QJsonArray{0, 73, 0}},
                               {"drumKit", "Jazz"},
                               {"bpm", 400},
                               {"timeSignature", "3/4"},
                               {"key", "Bb"},
                               {"model", QJsonValue()},
                               {"length", 5000},
                               {"temperature", 3.0},
                               {"topP", QJsonValue()},
                               {"topK", QJsonValue()},
                               {"seed", 42}};
        MidiComposerBackend::Request r;
        GeneratorService::PromptSpec spec;
        QCOMPARE(GeneratorTools::requestFromArgs(args, &r, &spec), QString());
        QCOMPARE(r.mode, Mode::Compose);
        QCOMPARE(r.instrumentPrograms, QList<int>({0, 73}));
        QCOMPARE(r.drumKit, QStringLiteral("Jazz"));
        QCOMPARE(r.bpm, 255);
        QCOMPARE(r.timeSignature, QStringLiteral("3/4"));
        QCOMPARE(r.keySignature, flat("B"));
        QVERIFY(r.model.isEmpty());
        QCOMPARE(r.generateEvents, 1024);
        QCOMPARE(r.temperature, 1.2);
        QCOMPARE(r.topP, 0.95);
        QCOMPARE(r.topK, 20);
        QCOMPARE(r.seed, qint64(42));
        QVERIFY(!r.allowControllers);

        // defaults
        MidiComposerBackend::Request d;
        QCOMPARE(GeneratorTools::requestFromArgs(QJsonObject{{"mode", "compose"}}, &d, &spec), QString());
        QCOMPARE(d.drumKit, QStringLiteral("None"));
        QCOMPARE(d.timeSignature, QStringLiteral("auto"));
        QCOMPARE(d.keySignature, QStringLiteral("auto"));
        QCOMPARE(d.generateEvents, 256);
        QCOMPARE(d.seed, qint64(-1));
        QVERIFY(d.instrumentPrograms.isEmpty());
    }

    void requestFromArgs_continueAndErrors() {
        MidiComposerBackend::Request r;
        GeneratorService::PromptSpec spec;
        const QJsonObject range{{"mode", "continue"}, {"promptSource", "range"},
                                {"startTick", 0}, {"endTick", 768},
                                {"trackIndexes", QJsonArray{1, 2}}};
        QCOMPARE(GeneratorTools::requestFromArgs(range, &r, &spec), QString());
        QCOMPARE(r.mode, Mode::Continue);
        QCOMPARE(spec.source, GeneratorService::PromptSpec::Source::Range);
        QCOMPARE(spec.startTick, 0);
        QCOMPARE(spec.endTick, 768);
        QCOMPARE(spec.trackIndexes, QList<int>({1, 2}));

        const QJsonObject before{{"mode", "continue"}, {"bars", 4}, {"atTick", 3072}};
        QCOMPARE(GeneratorTools::requestFromArgs(before, &r, &spec), QString());
        QCOMPARE(spec.source, GeneratorService::PromptSpec::Source::BarsBefore);
        QCOMPARE(spec.bars, 4);
        QCOMPARE(spec.atTick, 3072);

        QVERIFY(!GeneratorTools::requestFromArgs(QJsonObject{{"mode", "remix"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "continue"}, {"promptSource", "range"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "continue"}, {"promptSource", "middle"}}, &r, &spec).isEmpty());
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "compose"}, {"instruments", QJsonArray{200}}}, &r, &spec).isEmpty());
        QJsonArray sixteen;
        for (int i = 0; i < 16; ++i) sixteen.append(i);
        QVERIFY(!GeneratorTools::requestFromArgs(
                     QJsonObject{{"mode", "compose"}, {"instruments", sixteen}}, &r, &spec).isEmpty());
    }

    void schemas_areStrict() {
        const QJsonArray tools = GeneratorTools::schemas();
        QStringList names;
        for (const QJsonValue &t : tools) {
            const QJsonObject fn = t.toObject().value("function").toObject();
            names << fn.value("name").toString();
            QVERIFY(fn.value("strict").toBool());
            const QJsonObject params = fn.value("parameters").toObject();
            QCOMPARE(params.value("additionalProperties").toBool(true), false);
            QStringList keys = params.value("properties").toObject().keys();
            QStringList required;
            for (const QJsonValue &r : params.value("required").toArray()) required << r.toString();
            keys.sort();
            required.sort();
            QCOMPARE(required, keys);
            QVERIFY(GeneratorTools::handles(fn.value("name").toString()));
        }
        QCOMPARE(names, QStringList({"generate_midi", "get_generated_variant", "apply_generated_variant",
                                     "build_song"}));
        QVERIFY(GeneratorTools::isAsync("generate_midi"));
        QVERIFY(GeneratorTools::isAsync("build_song"));
        QVERIFY(!GeneratorTools::isAsync("apply_generated_variant"));
        QVERIFY(!GeneratorTools::handles("insert_events"));
    }

    void resolveRequest_mapsProgramsAndRejectsUnknowns() {
        MidiComposerBackend::Schema s;
        s.valid = true;
        s.models = {"m1", "m2"};
        for (int i = 0; i < 128; ++i) s.instruments << QStringLiteral("I%1").arg(i);
        s.drumKits = {"None", "Jazz"};
        s.timeSignatures = {"auto", "3/4"};
        s.keySignatures = {"auto", flat("B")};

        MidiComposerBackend::Request r;
        r.mode = Mode::Compose;
        r.instrumentPrograms = {0, 5};
        r.drumKit = "Jazz";
        r.timeSignature = "3/4";
        r.keySignature = flat("B");
        QCOMPARE(MidiComposerBackend::resolveRequest(r, s), QString());
        QCOMPARE(r.instruments, QStringList({"I0", "I5"}));
        QVERIFY(r.instrumentPrograms.isEmpty());

        MidiComposerBackend::Request kit = r;
        kit.drumKit = "Rock";
        QVERIFY(MidiComposerBackend::resolveRequest(kit, s).contains("Jazz"));
        MidiComposerBackend::Request model = r;
        model.model = "nope";
        QVERIFY(MidiComposerBackend::resolveRequest(model, s).contains("m1"));
        MidiComposerBackend::Request key = r;
        key.keySignature = "Q";
        QVERIFY(!MidiComposerBackend::resolveRequest(key, s).isEmpty());
        // continue: only the model matters
        MidiComposerBackend::Request cont;
        cont.mode = Mode::Continue;
        cont.drumKit = "whatever";
        QCOMPARE(MidiComposerBackend::resolveRequest(cont, s), QString());
    }

    void buildPrompt_sources() {
        MidiFile *f = makeSong();
        GeneratorService::PromptSpec before;
        before.source = GeneratorService::PromptSpec::Source::BarsBefore;
        before.atTick = 4 * 768;
        before.bars = 2;
        const MidiSnippet::Result a = GeneratorService::buildPrompt(f, before);
        QVERIFY2(a.ok, qPrintable(a.error));
        QCOMPARE(a.startTick, 2 * 768);
        QCOMPARE(a.notes.size(), 8 + 2);

        GeneratorService::PromptSpec range;
        range.source = GeneratorService::PromptSpec::Source::Range;
        range.startTick = 0;
        range.endTick = 768;
        range.trackIndexes = {1};
        const MidiSnippet::Result b = GeneratorService::buildPrompt(f, range);
        QVERIFY2(b.ok, qPrintable(b.error));
        QCOMPARE(b.channels, QList<int>({0}));
        QCOMPARE(b.notes.size(), 4);

        GeneratorService::PromptSpec badTrack = range;
        badTrack.trackIndexes = {9};
        QVERIFY(!GeneratorService::buildPrompt(f, badTrack).ok);
        GeneratorService::PromptSpec selection;
        selection.source = GeneratorService::PromptSpec::Source::Selection;
        QVERIFY(!GeneratorService::buildPrompt(f, selection).ok);
        QVERIFY(!GeneratorService::buildPrompt(nullptr, before).ok);
    }

    void jobSummary_composeVariant() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, QByteArray("\xFF\x58\x04\x03\x02\x18\x08", 7)}});
        tracks.append({{0, 0, QByteArray("\xC0\x49", 2)},
                       {0, 2, note(0, 72, true)}, {240, 1, note(0, 72, false)},
                       {480, 2, note(0, 74, true)}, {700, 1, note(0, 74, false)}});
        tracks.append({{0, 2, note(9, 36, true)}, {30, 1, note(9, 36, false)},
                       {1440, 2, note(9, 38, true)}, {1470, 1, note(9, 38, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        job.seed = 7;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);
        QVERIFY(stored);

        const QJsonObject summary = GeneratorService::jobSummary(*stored);
        QCOMPARE(summary.value("jobId").toInt(), id);
        QCOMPARE(summary.value("mode").toString(), QStringLiteral("compose"));
        QCOMPARE(summary.value("seed").toInt(), 7);
        const QJsonObject v = summary.value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("notes").toInt(), 4);
        QCOMPARE(v.value("firstBar").toInt(), 1);
        QCOMPARE(v.value("lastBar").toInt(), 2); // tick 1440 = bar 2 of 3/4 at 480 tpq
        const QJsonArray channels = v.value("channels").toArray();
        QCOMPARE(channels.size(), 2);
        QCOMPARE(channels.at(0).toObject().value("instrument").toString(), MidiFile::gmInstrumentName(73));
        QCOMPARE(channels.at(0).toObject().value("lowest").toString(), QStringLiteral("C5"));
        QCOMPARE(channels.at(0).toObject().value("highest").toString(), QStringLiteral("D5"));
        QCOMPARE(channels.at(0).toObject().value("maxPolyphony").toInt(), 1);
        QCOMPARE(channels.at(1).toObject().value("instrument").toString(), QStringLiteral("Drums"));

        const QJsonObject notes = GeneratorService::variantNotes(*stored, 0, 3);
        QVERIFY(notes.value("success").toBool());
        QCOMPARE(notes.value("totalNotes").toInt(), 4);
        QVERIFY(notes.value("truncated").toBool());
        QCOMPARE(notes.value("meter").toString(), QStringLiteral("3/4"));
        const QJsonArray list = notes.value("notes").toArray();
        QCOMPARE(list.size(), 3);
        QCOMPARE(list.at(0).toObject().value("name").toString(), QStringLiteral("C2")); // drum 36 first
        QCOMPARE(list.at(1).toObject().value("pitch").toInt(), 72);
        QCOMPARE(list.at(1).toObject().value("duration").toInt(), 240);
        QVERIFY(!GeneratorService::variantNotes(*stored, 5, 10).value("success").toBool());
    }

    void continueJob_summaryNotesAndInsert() {
        MidiFile *origin = new MidiFile(); // 192 tpq, 4/4
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.endTick = 1920;
        prompt.channels = {3};
        prompt.trackNames = {{3, QStringLiteral("Strings")}};
        prompt.notes = {{0, 3, 60}, {192, 3, 64}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {480, 2, note(0, 64, true)}, {900, 1, note(0, 64, false)},
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)},
                       {1440, 2, note(0, 72, true)}, {1900, 1, note(0, 72, false)}});
        GeneratorService::Job job;
        job.mode = Mode::Continue;
        job.origin = origin;
        job.prompt = prompt;
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);

        const QJsonObject v = GeneratorService::jobSummary(*stored).value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("newNotes").toInt(), 2);
        QCOMPARE(v.value("firstBar").toInt(), 3); // document tick 1920
        QCOMPARE(v.value("lastBar").toInt(), 3);  // document tick 2112
        const QJsonObject ch = v.value("channels").toArray().at(0).toObject();
        QCOMPARE(ch.value("channel").toInt(), 3);
        QCOMPARE(ch.value("track").toString(), QStringLiteral("Strings"));
        QCOMPARE(ch.value("lowest").toString(), QStringLiteral("G4"));
        QCOMPARE(ch.value("highest").toString(), QStringLiteral("C5"));

        const QJsonObject notes = GeneratorService::variantNotes(*stored, 0, 50);
        QCOMPARE(notes.value("ticksPerQuarter").toInt(), 192);
        const QJsonArray list = notes.value("notes").toArray();
        QCOMPARE(list.size(), 2);
        QCOMPARE(list.at(0).toObject().value("tick").toInt(), 1920);
        QCOMPARE(list.at(0).toObject().value("channel").toInt(), 3);
        QCOMPARE(list.at(1).toObject().value("tick").toInt(), 2112);

        const int tracksBefore = origin->numTracks();
        const int stepsBefore = origin->protocol()->stepsBack();
        const QJsonObject r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("insertedNotes").toInt(), 2);
        QCOMPARE(r.value("tracksCreated").toInt(), 1);
        QCOMPARE(r.value("firstBar").toInt(), 3);
        QCOMPARE(r.value("trackNames").toArray().at(0).toString(), QStringLiteral("Strings - gen v1"));
        QCOMPARE(origin->numTracks(), tracksBefore + 1);
        const QList<NoteOnEvent *> inserted = notesOn(origin, 3);
        QCOMPARE(inserted.size(), 2);
        QCOMPARE(inserted.at(0)->midiTime(), 1920);
        QCOMPARE(inserted.at(1)->midiTime(), 2112);
        QCOMPARE(origin->protocol()->stepsBack(), stepsBefore + 1);
        QCOMPARE(origin->protocol()->undoStep(origin->protocol()->stepsBack() - 1)->description(),
                 QStringLiteral("MidiPilot: MidiCreator insert v1 (2 notes)"));
        origin->protocol()->undo(false);
        QCOMPARE(origin->numTracks(), tracksBefore);
        QVERIFY(notesOn(origin, 3).isEmpty());

        // refusals
        QVERIFY(!service->insertVariant(id, 7, QString()).value("success").toBool());
        QVERIFY(!service->insertVariant(987654, 0, QString()).value("success").toBool());
        QVERIFY(!service->openVariant(id, 0, nullptr).value("success").toBool());
        delete origin; // the job's QPointer goes null
        const QJsonObject closed = service->insertVariant(id, 0, QString());
        QVERIFY(!closed.value("success").toBool());
        QVERIFY(closed.value("error").toString().contains("closed"));
    }

    void repitchJob_summaryNotesAndApply() {
        MidiFile *origin = makeSong();  // ch 0: beats 60, 61, 62, ... from tick 0
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 768;  // bar 2: beats 4..7 = pitches 64..67
        GeneratorService::Job job;
        job.mode = Mode::Inpaint;
        job.origin = origin;
        job.prompt = prompt;
        job.request.mode = Mode::Inpaint;
        job.request.model = QStringLiteral("orpheus-medium (native, own)");
        job.request.repitch = {{0, 0, 64}, {192, 0, 65}, {384, 0, 66}, {576, 0, 67}};
        job.pitches = {{70, -1, 66, 55}};  // changed, not reached, same, changed
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 70, true)}, {180, 1, note(0, 70, false)}});
        job.variants = {MidiSnippet::writeSmf(192, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        const GeneratorService::Job *stored = service->job(id);

        const QJsonObject summary = GeneratorService::jobSummary(*stored);
        QCOMPARE(summary.value("mode").toString(), QStringLiteral("repitch"));
        const QJsonObject v = summary.value("variants").toArray().at(0).toObject();
        QCOMPARE(v.value("notes").toInt(), 4);
        QCOMPARE(v.value("reached").toInt(), 3);
        QCOMPARE(v.value("changedPitches").toInt(), 2);
        const QJsonArray list = GeneratorService::variantNotes(*stored, 0, 50).value("notes").toArray();
        QCOMPARE(list.size(), 4);
        QCOMPARE(list.at(0).toObject().value("tick").toInt(), 768);
        QCOMPARE(list.at(0).toObject().value("newPitch").toInt(), 70);
        QCOMPARE(list.at(1).toObject().value("newPitch").toInt(), -1);

        // the user changed the last note meanwhile: it is left alone
        origin->protocol()->startNewAction(QStringLiteral("edit"));
        notesOn(origin, 0).at(7)->setNote(40);
        origin->protocol()->endAction();
        const int stepsBefore = origin->protocol()->stepsBack();
        const QJsonObject r = service->insertVariant(id, 0, QStringLiteral("MidiPilot"));  // = applyRepitch
        QVERIFY2(r.value("success").toBool(), qPrintable(r.value("error").toString()));
        QCOMPARE(r.value("changedNotes").toInt(), 1);
        QCOMPARE(r.value("missingNotes").toInt(), 1);
        QList<NoteOnEvent *> notes = notesOn(origin, 0);
        QCOMPARE(notes.at(4)->note(), 70);
        QCOMPARE(notes.at(5)->note(), 65);
        QCOMPARE(notes.at(6)->note(), 66);
        QCOMPARE(notes.at(7)->note(), 40);
        QCOMPARE(notes.at(4)->offEvent()->midiTime(), 768 + 180);  // only the pitch changed
        QCOMPARE(origin->protocol()->stepsBack(), stepsBefore + 1);
        QCOMPARE(origin->protocol()->undoStep(origin->protocol()->stepsBack() - 1)->description(),
                 QStringLiteral("MidiPilot: MidiCreator re-pitch v1 (1 notes)"));
        origin->protocol()->undo(false);
        QCOMPARE(notesOn(origin, 0).at(4)->note(), 64);

        // refusals: no pitches for that variant, a closed document
        QVERIFY(!service->applyRepitch(id, 3, QString()).value("success").toBool());
        delete origin;
        QVERIFY(service->applyRepitch(id, 0, QString()).value("error").toString().contains("closed"));
    }

    void repitch_needsANativeOrpheusModel() {
        GeneratorService *service = GeneratorService::instance();
        MidiComposerBackend::Request request;
        request.mode = Mode::Inpaint;
        request.model = QStringLiteral("Orpheus Medium Base Model");  // the Space: no inpainting
        request.repitch = {{0, 0, 60}};
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.smf = QByteArray("MThd");
        QString error;
        QCOMPARE(service->start(request, prompt, nullptr, QStringLiteral("test"), nullptr, &error), 0);
        QVERIFY(error.contains("native Orpheus"));
    }

    void insert_refusesComposeJobs() {
        GeneratorService::Job job;
        job.mode = Mode::Compose;
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 2, note(0, 60, true)}, {100, 1, note(0, 60, false)}});
        job.variants = {MidiSnippet::writeSmf(480, tracks)};
        GeneratorService *service = GeneratorService::instance();
        const int id = service->addJobForTests(job);
        QVERIFY(!service->insertVariant(id, 0, QString()).value("success").toBool());
    }

    void pitchNames() {
        QCOMPARE(GeneratorService::pitchName(60), QStringLiteral("C4"));
        QCOMPARE(GeneratorService::pitchName(61), QStringLiteral("C#4"));
        QCOMPARE(GeneratorService::pitchName(0), QStringLiteral("C-1"));
        QCOMPARE(GeneratorService::pitchName(127), QStringLiteral("G9"));
    }

    // ---- the transcriber's tools (TranscribeTools): schemas, transcribe_audio's
    // ---- arguments as a request, a finished job as the report a language model
    // ---- reads, and the hook into these tools. LAST: the hook stays installed.

private:
    static QJsonObject transcribeArgs(std::initializer_list<QPair<QString, QJsonValue>> pairs) {
        QJsonObject o;
        for (const auto &p : pairs) o.insert(p.first, p.second);
        return o;
    }

private slots:
    void transcribe_schemas() {
        const QJsonArray tools = TranscribeTools::schemas();
        QCOMPARE(int(tools.size()), 2);
        QStringList names;
        for (const QJsonValue &t : tools) {
            const QJsonObject fn = t.toObject().value(QStringLiteral("function")).toObject();
            names << fn.value(QStringLiteral("name")).toString();
            QVERIFY(fn.value(QStringLiteral("strict")).toBool());
            const QJsonObject params = fn.value(QStringLiteral("parameters")).toObject();
            QCOMPARE(params.value(QStringLiteral("additionalProperties")).toBool(true), false);
            // strict mode: every property is required (optional ones allow null)
            QCOMPARE(int(params.value(QStringLiteral("required")).toArray().size()),
                     int(params.value(QStringLiteral("properties")).toObject().size()));
        }
        QCOMPARE(names, (QStringList{QStringLiteral("get_transcription_options"), QStringLiteral("transcribe_audio")}));
        QVERIFY(TranscribeTools::handles(QStringLiteral("transcribe_audio")));
        QVERIFY(TranscribeTools::isAsync(QStringLiteral("transcribe_audio")));
        QVERIFY(!TranscribeTools::isAsync(QStringLiteral("get_transcription_options")));
        QVERIFY(!TranscribeTools::handles(QStringLiteral("generate_midi")));
        // the instrument names an argument may carry are the model's 35
        const QJsonObject props = tools.at(1).toObject().value(QStringLiteral("function")).toObject()
                                      .value(QStringLiteral("parameters")).toObject().value(QStringLiteral("properties")).toObject();
        const QJsonArray instrumentEnum = props.value(QStringLiteral("instruments")).toObject().value(QStringLiteral("anyOf"))
                                              .toArray().at(0).toObject().value(QStringLiteral("items")).toObject()
                                              .value(QStringLiteral("enum")).toArray();
        QCOMPARE(int(instrumentEnum.size()), 35);
        QVERIFY(instrumentEnum.contains(QStringLiteral("acoustic_guitar")));
        QVERIFY(instrumentEnum.contains(QStringLiteral("drums")));
    }

    void transcribe_requestDefaults() {
        TranscribeService::Request r;
        bool open = false;
        QCOMPARE(TranscribeTools::requestFromArgs(transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("C:/music/song.mp3")}}), &r, &open),
                 QString());
        QCOMPARE(r.audioPath, QStringLiteral("C:/music/song.mp3"));
        QVERIFY(r.model.isEmpty());
        QVERIFY(r.instruments.isEmpty());
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Detect);
        QCOMPARE(r.bpm, 120.0);
        QCOMPARE(r.tempoMap, -1);
        QCOMPARE(r.beatsPerBar, 0);
        QVERIFY(!r.quantize);
        QVERIFY(open);
        // nulls are the defaults too (strict mode sends every key)
        QCOMPARE(TranscribeTools::requestFromArgs(
                     transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("C:/a.wav")}, {QStringLiteral("model"), QJsonValue()},
                           {QStringLiteral("instruments"), QJsonValue()}, {QStringLiteral("tempo"), QJsonValue()},
                           {QStringLiteral("bpm"), QJsonValue()}, {QStringLiteral("tempoChanges"), QJsonValue()},
                           {QStringLiteral("beatsPerBar"), QJsonValue()}, {QStringLiteral("quantize"), QJsonValue()},
                           {QStringLiteral("openAsTab"), QJsonValue()}}),
                     &r, &open),
                 QString());
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Detect);
        QVERIFY(open);
    }

    void transcribe_requestEveryLever() {
        TranscribeService::Request r;
        bool open = true;
        const QJsonObject a = transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("D:/take 3.wav")},
                                    {QStringLiteral("model"), QStringLiteral("muscriptor-medium (native, own)")},
                                    {QStringLiteral("instruments"), QJsonArray{QStringLiteral("Acoustic Guitar"), QStringLiteral("drums"),
                                                                              QStringLiteral("acoustic_guitar")}},
                                    {QStringLiteral("tempo"), QStringLiteral("fixed")},
                                    {QStringLiteral("bpm"), 96.5},
                                    {QStringLiteral("tempoChanges"), QStringLiteral("one")},
                                    {QStringLiteral("beatsPerBar"), 3},
                                    {QStringLiteral("quantize"), true},
                                    {QStringLiteral("openAsTab"), false}});
        QCOMPARE(TranscribeTools::requestFromArgs(a, &r, &open), QString());
        QCOMPARE(r.model, QStringLiteral("muscriptor-medium (native, own)"));
        // a label is understood as its name; no instrument twice; the caller's order
        QCOMPARE(r.instruments, (QStringList{QStringLiteral("acoustic_guitar"), QStringLiteral("drums")}));
        QCOMPARE(r.tempo, TranscribeService::Request::Tempo::Fixed);
        QCOMPARE(r.bpm, 96.5);
        QCOMPARE(r.tempoMap, 0);
        QCOMPARE(r.beatsPerBar, 3);
        QVERIFY(r.quantize);
        QVERIFY(!open);
        QJsonObject follow = a;
        follow[QStringLiteral("tempoChanges")] = QStringLiteral("follow");
        QCOMPARE(TranscribeTools::requestFromArgs(follow, &r, &open), QString());
        QCOMPARE(r.tempoMap, 1);
    }

    void transcribe_requestRefusals_data() {
        QTest::addColumn<QJsonObject>("arguments");
        QTest::addColumn<QString>("mentions");
        const QPair<QString, QJsonValue> path{QStringLiteral("audioPath"), QStringLiteral("C:/a.wav")};
        QTest::newRow("no path") << transcribeArgs({}) << QStringLiteral("audioPath");
        QTest::newRow("relative path") << transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("song.wav")}}) << QStringLiteral("absolute");
        QTest::newRow("unknown instrument") << transcribeArgs({path, {QStringLiteral("instruments"), QJsonArray{QStringLiteral("drums"), QStringLiteral("kazoo")}}})
                                            << QStringLiteral("kazoo");
        QTest::newRow("instruments not a list") << transcribeArgs({path, {QStringLiteral("instruments"), QStringLiteral("drums")}}) << QStringLiteral("list");
        QTest::newRow("tempo") << transcribeArgs({path, {QStringLiteral("tempo"), QStringLiteral("fast")}}) << QStringLiteral("tempo");
        QTest::newRow("bpm low") << transcribeArgs({path, {QStringLiteral("bpm"), 5}}) << QStringLiteral("bpm");
        QTest::newRow("bpm text") << transcribeArgs({path, {QStringLiteral("bpm"), QStringLiteral("120")}}) << QStringLiteral("bpm");
        QTest::newRow("tempo changes") << transcribeArgs({path, {QStringLiteral("tempoChanges"), QStringLiteral("many")}}) << QStringLiteral("tempoChanges");
        QTest::newRow("meter") << transcribeArgs({path, {QStringLiteral("beatsPerBar"), 12}}) << QStringLiteral("beatsPerBar");
    }

    void transcribe_requestRefusals() {
        QFETCH(QJsonObject, arguments);
        QFETCH(QString, mentions);
        TranscribeService::Request r;
        r.audioPath = QStringLiteral("untouched");
        bool open = true;
        const QString error = TranscribeTools::requestFromArgs(arguments, &r, &open);
        QVERIFY2(error.contains(mentions), qPrintable(error));
        QCOMPARE(r.audioPath, QStringLiteral("untouched"));   // a refused request leaves the caller's alone
    }

    void transcribe_report() {
        TranscribeService::Result result;
        result.midi = QByteArray("MThd");
        result.title = QStringLiteral("Song");
        result.notes = 120;
        result.tracks = {{QStringLiteral("Acoustic piano"), 0, 0, false, 120}};
        result.audioSeconds = 61.26;
        result.elapsedSeconds = 9.04;
        result.gpu = true;
        result.tempoDetected = true;
        result.bpm = 128.437;
        result.beatsPerBar = 4;
        result.meterSure = false;
        result.meterAgreement = 0.898;
        result.steady = false;
        result.tempoChanges = 36;
        result.barOffset = 0.94712;
        result.onsetDelay = 0.0086;
        result.subdivision = 2;
        result.unfinishedChunks = 2;
        QJsonObject r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(r.value(QStringLiteral("notes")).toInt(), 120);
        QCOMPARE(r.value(QStringLiteral("device")).toString(), QStringLiteral("graphics card"));
        QCOMPARE(r.value(QStringLiteral("audioSeconds")).toDouble(), 61.3);
        const QJsonObject track = r.value(QStringLiteral("tracks")).toArray().at(0).toObject();
        QCOMPARE(track.value(QStringLiteral("name")).toString(), QStringLiteral("Acoustic piano"));
        QCOMPARE(track.value(QStringLiteral("program")).toInt(-1), 0);
        const QJsonObject tempo = r.value(QStringLiteral("tempo")).toObject();
        QCOMPARE(tempo.value(QStringLiteral("detected")).toBool(), true);
        QCOMPARE(tempo.value(QStringLiteral("bpm")).toDouble(), 128.44);
        QCOMPARE(tempo.value(QStringLiteral("timeSignature")).toString(), QStringLiteral("4/4"));
        QCOMPARE(tempo.value(QStringLiteral("timeSignatureSure")).toBool(true), false);
        QCOMPARE(tempo.value(QStringLiteral("barsThatAgree")).toDouble(), 0.9);
        QCOMPARE(tempo.value(QStringLiteral("steady")).toBool(true), false);
        QCOMPARE(tempo.value(QStringLiteral("tempoChanges")).toInt(), 36);
        QCOMPARE(tempo.value(QStringLiteral("musicStartsLaterBySeconds")).toDouble(), 0.947);
        QCOMPARE(tempo.value(QStringLiteral("notesMovedBackMs")).toDouble(), 8.6);
        QCOMPARE(tempo.value(QStringLiteral("notesSitOnBeatDividedBy")).toInt(), 2);
        // the hints: everything piano with a free choice, a meter that is only likely, dense passages
        QString hints;
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(hints.contains(QStringLiteral("piano")));
        QVERIFY(hints.contains(QStringLiteral("beatsPerBar")));
        QVERIFY(hints.contains(QStringLiteral("2 passage")));
        QVERIFY(hints.contains(QStringLiteral("velocities")));

        // a fixed tempo: no bars to report, and no piano hint when instruments were named
        result.tempoDetected = false;
        result.tempoNote = QStringLiteral("No beat was found. Written at 120.0 BPM in the recording's own time.");
        result.request.instruments = QStringList{QStringLiteral("acoustic_piano")};
        result.unfinishedChunks = 0;
        r = TranscribeTools::resultJson(result);
        QCOMPARE(r.value(QStringLiteral("tempo")).toObject().value(QStringLiteral("detected")).toBool(true), false);
        QVERIFY(r.value(QStringLiteral("tempo")).toObject().value(QStringLiteral("note")).toString().contains(QStringLiteral("No beat")));
        QVERIFY(!r.value(QStringLiteral("tempo")).toObject().contains(QStringLiteral("timeSignature")));
        hints.clear();
        for (const QJsonValue &h : r.value(QStringLiteral("hints")).toArray()) hints += h.toString() + QLatin1Char('\n');
        QVERIFY(!hints.contains(QStringLiteral("came out as piano")));
        QVERIFY(!hints.contains(QStringLiteral("passage")));
    }

    void transcribe_hookedIntoTheGeneratorTools() {
        // without the hook the generator tools know nothing of the transcriber's
        QVERIFY(!GeneratorTools::handles(QStringLiteral("transcribe_audio")));
        const int before = int(GeneratorTools::schemas().size());
        TranscribeTools::install();
        QVERIFY(GeneratorTools::handles(QStringLiteral("transcribe_audio")));
        QVERIFY(GeneratorTools::handles(QStringLiteral("get_transcription_options")));
        QVERIFY(GeneratorTools::isAsync(QStringLiteral("transcribe_audio")));
        QVERIFY(!GeneratorTools::isAsync(QStringLiteral("get_transcription_options")));
        QVERIFY(GeneratorTools::handles(QStringLiteral("generate_midi")));   // its own stay
        QCOMPARE(int(GeneratorTools::schemas().size()), before + 2);

        // the synchronous one through the generator tools' door
        const QJsonObject options =
            GeneratorTools::execute(QStringLiteral("get_transcription_options"), QJsonObject(), nullptr, nullptr, QString());
        QCOMPARE(options.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(int(options.value(QStringLiteral("instruments")).toArray().size()), 35);
        QVERIFY(options.contains(QStringLiteral("models")));
        QVERIFY(options.contains(QStringLiteral("beatTrackerInstalled")));
        QCOMPARE(options.value(QStringLiteral("busy")).toBool(true), false);

        // the asynchronous one: a refusal arrives later, never inside the call
        bool called = false;
        QJsonObject got;
        const std::function<void()> cancel = GeneratorTools::executeAsync(
            QStringLiteral("transcribe_audio"), transcribeArgs({{QStringLiteral("audioPath"), QStringLiteral("relative.wav")}}), nullptr, nullptr,
            QStringLiteral("MidiPilot"), [&](const QJsonObject &r) { called = true; got = r; });
        QVERIFY(!called);
        QTRY_VERIFY(called);
        QCOMPARE(got.value(QStringLiteral("success")).toBool(true), false);
        QVERIFY(got.value(QStringLiteral("error")).toString().contains(QStringLiteral("absolute")));
        cancel();   // after the answer: nothing happens
    }
};

QTEST_GUILESS_MAIN(TestGeneratorTools)
#include "test_generator_tools.moc"
