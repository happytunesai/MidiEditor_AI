/*
 * test_native_models
 *
 * MidiCreator: the model list of the native
 * generator, its pure part - no network, no downloads.
 *
 *  1. checkFolder(): both ONNX files needed, tokenizer v2 only (config.json).
 *  2. parseRepoInfo(): what the Hugging Face Hub API says about a repo -
 *     compatible (both ONNX files), size, config, license (card or tag), gated.
 *  3. parseSearch() / isRepoId() / entryForRepo(): search results and repo ids.
 *  4. Names: "<name> (native)", "<folder> (native, own)", numbering, the first
 *     version's single name; the starting list is consistent.
 *  5. Families: a folder with orpheus.onnx is Orpheus (and usable).
 *     The exports made for the editor (Orpheus, MuScriptor, the beat tracker):
 *     their file lists, what the Hub must hold for them, and the conditions of
 *     use MuScriptor's download asks to accept.
 *  6. NativeDevice: where the CUDA 12 / cuDNN 9 DLLs are looked for (toolkits
 *     newest first, cuDNN's install layout, PATH), version text.
 *  7. NativeRuntime: the runtime that is downloaded on demand - where it is
 *     looked for, which of several is taken, what counts as complete, the
 *     check of every file against its SHA-256, and the hosted file lists
 *     against the packages the editor is built with.
 *  8. Downloads: the hashes the Hub gives, the plan of a download, where a
 *     broken-off download continues, the check of a finished file, which
 *     errors are tried again, and the message when memory runs out.
 */

#include <QtTest/QtTest>
#include <QFile>
#include <QJsonDocument>
#include <QObject>
#include <QTemporaryDir>

#include "../src/generator/NativeDevice.h"
#include "../src/generator/NativeModels.h"
#include "../src/generator/NativeRuntime.h"

class TestNativeModels : public QObject {
    Q_OBJECT

private:
    static void touch(const QString &path, const QByteArray &content = QByteArray("x")) {
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(content);
    }

private slots:
    void checkFolder_needsBothFilesAndTokenizerV2() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(NativeModels::checkFolder(QString()).size() > 0);
        QVERIFY(NativeModels::checkFolder(dir.filePath(QStringLiteral("missing"))).contains(QStringLiteral("does not exist")));
        QVERIFY(NativeModels::checkFolder(dir.path()).contains(QStringLiteral("model_base.onnx")));
        touch(dir.filePath(QStringLiteral("model_base.onnx")));
        QVERIFY(!NativeModels::checkFolder(dir.path()).isEmpty());  // the token model is missing
        touch(dir.filePath(QStringLiteral("model_token.onnx")));
        QCOMPARE(NativeModels::checkFolder(dir.path()), QString());  // no config.json: a fine-tune, assumed v2
        touch(dir.filePath(QStringLiteral("config.json")), R"({"tokenizer": {"version": "v1"}})");
        QCOMPARE(NativeModels::tokenizerVersion(dir.path()), QStringLiteral("v1"));
        QVERIFY(NativeModels::checkFolder(dir.path()).contains(QStringLiteral("v1")));
        touch(dir.filePath(QStringLiteral("config.json")), R"({"tokenizer": {"version": "v2", "optimise_midi": true}})");
        QCOMPARE(NativeModels::checkFolder(dir.path()), QString());
        QCOMPARE(NativeModels::tokenizerVersionOf("not json"), QString());
    }

    void parseRepoInfo_readsTheHubAnswer() {
        const QJsonObject json = QJsonDocument::fromJson(R"({
            "id": "asigalov61/Music-Llama-Medium", "lastModified": "2025-02-01T10:00:00.000Z", "gated": false,
            "cardData": {"license": "apache-2.0"}, "tags": ["onnx", "license:apache-2.0"],
            "siblings": [
                {"rfilename": "config.json", "size": 2016},
                {"rfilename": "onnx/README.md", "size": 0},
                {"rfilename": "onnx/model_base.onnx", "size": 822458836},
                {"rfilename": "onnx/model_token.onnx", "size": 116861529},
                {"rfilename": "model.safetensors", "size": 467000000}
            ]})").object();
        const NativeModels::RepoInfo info = NativeModels::parseRepoInfo(json);
        QVERIFY(info.ok);
        QCOMPARE(info.repo, QStringLiteral("asigalov61/Music-Llama-Medium"));
        QVERIFY(info.compatible);
        QVERIFY(info.hasConfig);
        QVERIFY(!info.gated);
        QCOMPARE(info.onnxBytes, qint64(822458836) + 116861529);  // only the two ONNX files
        QCOMPARE(info.license, QStringLiteral("apache-2.0"));
        QCOMPARE(info.lastModified.left(10), QStringLiteral("2025-02-01"));

        // a fine-tune without config.json, licensed by tag only, gated
        const NativeModels::RepoInfo tagged = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "modelId": "someone/finetune", "gated": "auto", "tags": ["license:mit"],
            "siblings": [{"rfilename": "onnx/model_base.onnx", "size": 10},
                         {"rfilename": "onnx/model_token.onnx", "size": 5}]})").object());
        QVERIFY(tagged.ok && tagged.compatible && tagged.gated && !tagged.hasConfig);
        QCOMPARE(tagged.repo, QStringLiteral("someone/finetune"));
        QCOMPARE(tagged.license, QStringLiteral("mit"));

        // PyTorch only: not runnable natively
        const NativeModels::RepoInfo torch = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "id": "asigalov61/Orpheus-Music-Transformer",
            "siblings": [{"rfilename": "Orpheus_Music_Transformer_Trained_Model.pth", "size": 1900000000}]})").object());
        QVERIFY(torch.ok);
        QVERIFY(!torch.compatible);
        QVERIFY(torch.license.isEmpty());
        QVERIFY(!NativeModels::parseRepoInfo(QJsonObject()).ok);
    }

    void searchAndRepoIds() {
        QCOMPARE(NativeModels::parseSearch(R"([{"id": "a/b"}, {"modelId": "c/d"}, {"likes": 3}])"),
                 QStringList({QStringLiteral("a/b"), QStringLiteral("c/d")}));
        QVERIFY(NativeModels::parseSearch("{}").isEmpty());
        QVERIFY(NativeModels::isRepoId(QStringLiteral("skytnt/midi-model-tv2o-medium")));
        QVERIFY(NativeModels::isRepoId(QStringLiteral(" user.name/model_v1.2 ")));
        QVERIFY(!NativeModels::isRepoId(QStringLiteral("midi-model")));
        QVERIFY(!NativeModels::isRepoId(QStringLiteral("a/b/c")));
        QVERIFY(!NativeModels::isRepoId(QStringLiteral("https://huggingface.co/a/b")));
        QVERIFY(NativeModels::hubSearchUrl(QStringLiteral("midi model")).contains(QStringLiteral("search=midi%20model")));
        QVERIFY(NativeModels::hubModelUrl(QStringLiteral("a/b")).endsWith(QStringLiteral("/api/models/a/b?blobs=true")));
        QCOMPARE(NativeModels::fileUrl(QStringLiteral("a/b"), QStringLiteral("onnx/model_base.onnx")),
                 QStringLiteral("https://huggingface.co/a/b/resolve/main/onnx/model_base.onnx?download=true"));

        const NativeModels::CatalogEntry e = NativeModels::entryForRepo(QStringLiteral("someone/my-model"));
        QCOMPARE(e.id, QStringLiteral("someone--my-model"));  // a folder name
        QCOMPARE(e.author, QStringLiteral("someone"));
        QCOMPARE(e.name, QStringLiteral("my-model"));
        QVERIFY(!e.builtIn);
        QCOMPARE(NativeModels::displayName(e), QStringLiteral("my-model (native)"));
    }

    void names() {
        QVERIFY(NativeModels::isNativeName(QStringLiteral("Music-Llama (native)")));
        QVERIFY(NativeModels::isNativeName(QStringLiteral("my4bit (native, own)")));
        QVERIFY(NativeModels::isNativeName(QString::fromLatin1(NativeModels::kLegacyName)));
        QVERIFY(!NativeModels::isNativeName(QStringLiteral("Orpheus Large Fine-Tuned Model")));
        QVERIFY(!NativeModels::isNativeName(QString()));
        QCOMPARE(NativeModels::ownName(QStringLiteral("C:/models/fast4bit/"), {}), QStringLiteral("fast4bit (native, own)"));
        QCOMPARE(NativeModels::ownName(QStringLiteral("D:/x/fast4bit"), {QStringLiteral("fast4bit (native, own)")}),
                 QStringLiteral("fast4bit 2 (native, own)"));
    }

    void startingList() {
        QSet<QString> ids, repos;
        int builtIn = 0;
        for (const NativeModels::CatalogEntry &e : NativeModels::catalog()) {
            if (!e.builtIn) continue;
            ++builtIn;
            QVERIFY2(!ids.contains(e.id), qPrintable(e.id));
            QVERIFY(NativeModels::isRepoId(e.repo));
            QVERIFY(!repos.contains(e.repo.toLower()));
            QVERIFY(e.sizeMB > 0);
            ids.insert(e.id);
            repos.insert(e.repo.toLower());
        }
        QVERIFY(builtIn >= 5);
        QVERIFY(repos.contains(QStringLiteral("skytnt/midi-model-tv2o-medium")));
        QVERIFY(!repos.contains(QStringLiteral("skytnt/midi-model")));  // tokenizer v1
        NativeModels::CatalogEntry e;
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("music-llama"), &e));
        QCOMPARE(e.author, QStringLiteral("asigalov61"));
    }
    void projectExports_filesAndTerms() {
        // the exports made for the editor: a fixed list of files each, in the project's own repos
        NativeModels::CatalogEntry mus, musMedium, beat, medium, large, composer;
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("muscriptor-small"), &mus));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("muscriptor-medium"), &musMedium));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("beat-this"), &beat));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("orpheus-medium"), &medium));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("orpheus-large-ft"), &large));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("tv2o-medium"), &composer));
        QCOMPARE(mus.family, NativeModels::Family::MuScriptor);
        QCOMPARE(musMedium.family, NativeModels::Family::MuScriptor);
        QCOMPARE(musMedium.files, mus.files);          // the same export, a larger model
        QVERIFY(musMedium.repo != mus.repo);
        QVERIFY(musMedium.sizeMB > 2 * mus.sizeMB);
        QCOMPARE(beat.family, NativeModels::Family::BeatThis);
        QCOMPARE(medium.family, NativeModels::Family::Orpheus);
        QCOMPARE(large.family, NativeModels::Family::Orpheus);
        QCOMPARE(composer.family, NativeModels::Family::MidiComposer);
        for (const NativeModels::CatalogEntry &e : {mus, musMedium, beat, medium, large}) {
            QVERIFY2(e.repo.startsWith(NativeModels::projectAccount() + QLatin1Char('/')), qPrintable(e.repo));
            QVERIFY(e.builtIn);
            // the model page (origin, changes, license) comes along with every one of them
            QVERIFY2(e.files.contains(QStringLiteral("README.md")), qPrintable(e.id));
            QCOMPARE(NativeModels::downloadFiles(e, true), e.files);  // a config.json plays no part
            QCOMPARE(NativeModels::downloadFiles(e, false), e.files);
        }
        // what the editor needs to see the folder as that family is in the list
        for (const char *f : {"frontend.onnx", "decoder.onnx", "decoder.onnx.data", "muscriptor.json"})
            QVERIFY2(mus.files.contains(QLatin1String(f)), f);
        for (const char *f : {"beat_frontend.onnx", "beat_model.onnx", "beat_this.json", "LICENSE"})
            QVERIFY2(beat.files.contains(QLatin1String(f)), f);
        QVERIFY(medium.files.contains(QStringLiteral("orpheus.onnx")) && medium.files.contains(QStringLiteral("orpheus.json")));
        QVERIFY(medium.repo != large.repo);

        // only MuScriptor's authors attach conditions (the same for both sizes): their words, the
        // license, where they state them
        QVERIFY(mus.terms.contains(QStringLiteral("CC BY-NC 4.0")));
        QVERIFY(mus.terms.contains(QStringLiteral("Mirelo and Kyutai")));
        QVERIFY(mus.terms.contains(QStringLiteral("without having all the necessary rights")));
        QVERIFY(mus.terms.contains(QStringLiteral("indemnify, defend, and hold harmless")));
        QCOMPARE(mus.termsUrl, QStringLiteral("https://huggingface.co/MuScriptor/muscriptor-small"));
        QCOMPARE(mus.license, QStringLiteral("CC BY-NC 4.0"));
        QCOMPARE(musMedium.terms, mus.terms);
        QCOMPARE(musMedium.termsUrl, QStringLiteral("https://huggingface.co/MuScriptor/muscriptor-medium"));
        QCOMPARE(musMedium.license, mus.license);
        for (const NativeModels::CatalogEntry &e : NativeModels::catalog())
            QVERIFY2(e.terms.isEmpty() == (e.family != NativeModels::Family::MuScriptor), qPrintable(e.id));

        // the midi-composer layout: the two graphs, config.json when the repo has one
        QVERIFY(composer.files.isEmpty());
        QCOMPARE(NativeModels::downloadFiles(composer, true),
                 QStringList({QStringLiteral("config.json"), QStringLiteral("onnx/model_token.onnx"),
                              QStringLiteral("onnx/model_base.onnx")}));
        QCOMPARE(NativeModels::downloadFiles(composer, false),
                 QStringList({QStringLiteral("onnx/model_token.onnx"), QStringLiteral("onnx/model_base.onnx")}));
    }

    void projectExports_whatTheHubHolds() {
        NativeModels::CatalogEntry mus, composer;
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("muscriptor-small"), &mus));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("tv2o-medium"), &composer));
        const NativeModels::RepoInfo full = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "id": "happytunesai/muscriptor-small-onnx", "cardData": {"license": "cc-by-nc-4.0"},
            "siblings": [
                {"rfilename": ".gitattributes", "size": 1500},
                {"rfilename": "README.md", "size": 4000},
                {"rfilename": "frontend.onnx", "size": 6776915},
                {"rfilename": "decoder.onnx", "size": 34592},
                {"rfilename": "decoder.onnx.data", "size": 214695936},
                {"rfilename": "muscriptor.json", "size": 550}
            ]})").object());
        QVERIFY(full.ok);
        QVERIFY(!full.compatible);  // no midi-composer export - and it does not have to be one
        QCOMPARE(full.files.value(QStringLiteral("decoder.onnx.data")), qint64(214695936));
        QVERIFY(NativeModels::isAvailable(mus, full));
        QCOMPARE(NativeModels::downloadBytes(mus, full), qint64(4000) + 6776915 + 34592 + 214695936 + 550);  // not .gitattributes
        QVERIFY(!NativeModels::isAvailable(composer, full));

        // the weights' file is missing: not offered
        const NativeModels::RepoInfo part = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "id": "happytunesai/muscriptor-small-onnx",
            "siblings": [{"rfilename": "README.md", "size": 4000}, {"rfilename": "frontend.onnx", "size": 6776915},
                         {"rfilename": "decoder.onnx", "size": 34592}, {"rfilename": "muscriptor.json", "size": 550}]})").object());
        QVERIFY(!NativeModels::isAvailable(mus, part));

        // nothing known yet (offline, not asked): no size, not available
        QCOMPARE(NativeModels::downloadBytes(mus, NativeModels::RepoInfo()), qint64(0));
        QVERIFY(!NativeModels::isAvailable(mus, NativeModels::RepoInfo()));

        // the midi-composer layout keeps counting its two graphs only
        const NativeModels::RepoInfo llama = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "id": "skytnt/midi-model-tv2o-medium",
            "siblings": [{"rfilename": "config.json", "size": 2016}, {"rfilename": "model.safetensors", "size": 467000000},
                         {"rfilename": "onnx/model_base.onnx", "size": 800}, {"rfilename": "onnx/model_token.onnx", "size": 95}]})").object());
        QVERIFY(NativeModels::isAvailable(composer, llama));
        QCOMPARE(NativeModels::downloadBytes(composer, llama), qint64(895));
        QVERIFY(!NativeModels::isAvailable(mus, llama));
    }

    void family_orpheusFolder() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::MidiComposer);
        touch(dir.filePath(QStringLiteral("orpheus.onnx")));
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::Orpheus);
        QCOMPARE(NativeModels::checkFolder(dir.path()), QString());  // usable without the midi-composer files
    }
    void family_transcriptionFolder() {
        // a MuScriptor export needs all three of its files to count as one
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        touch(dir.filePath(QStringLiteral("decoder.onnx")));
        touch(dir.filePath(QStringLiteral("muscriptor.json")));
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::MidiComposer);
        QVERIFY(!NativeModels::checkFolder(dir.path()).isEmpty());
        touch(dir.filePath(QStringLiteral("frontend.onnx")));
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::MuScriptor);
        QCOMPARE(NativeModels::checkFolder(dir.path()), QString());
    }
    void family_beatTrackerFolder() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        touch(dir.filePath(QStringLiteral("beat_model.onnx")));
        touch(dir.filePath(QStringLiteral("beat_this.json")));
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::MidiComposer);
        touch(dir.filePath(QStringLiteral("beat_frontend.onnx")));
        QCOMPARE(NativeModels::familyOf(dir.path()), NativeModels::Family::BeatThis);
        QCOMPARE(NativeModels::checkFolder(dir.path()), QString());
    }

    void runtime_whereAndWhich() {
        using namespace NativeRuntime;
        // next to the exe first, then the downloaded packages of the version the editor is built with
        QCOMPARE(candidateFolders(QStringLiteral("C:/app/bin"), QStringLiteral("C:/data/runtime"), QStringLiteral("1.24.4")),
                 (QStringList{QStringLiteral("C:/app/bin"), QStringLiteral("C:/data/runtime/onnxruntime-1.24.4-gpu"),
                              QStringLiteral("C:/data/runtime/onnxruntime-1.24.4-cpu")}));
        // built against no known version: only what sits next to the exe
        QCOMPARE(candidateFolders(QStringLiteral("C:/app/bin"), QStringLiteral("C:/data/runtime"), QString()),
                 QStringList{QStringLiteral("C:/app/bin")});

        QTemporaryDir exe, gpu, cpu, empty, odd;
        QVERIFY(exe.isValid() && gpu.isValid() && cpu.isValid() && empty.isValid() && odd.isValid());
        touch(exe.filePath(QStringLiteral("onnxruntime.dll")));
        touch(cpu.filePath(QStringLiteral("onnxruntime.dll")));
        touch(gpu.filePath(QStringLiteral("onnxruntime.dll")));
        touch(gpu.filePath(QStringLiteral("onnxruntime_providers_cuda.dll")));
        touch(odd.filePath(QStringLiteral("onnxruntime_providers_cuda.dll")));   // the provider without the runtime
        QCOMPARE(kindIn(empty.path()), Kind::None);
        QCOMPARE(kindIn(QString()), Kind::None);
        QCOMPARE(kindIn(odd.path()), Kind::None);
        QCOMPARE(kindIn(cpu.path()), Kind::Cpu);
        QCOMPARE(kindIn(gpu.path()), Kind::Gpu);
        // a downloaded graphics card package wins over a processor-only runtime next to the exe;
        // within a kind the candidates' order stays
        QCOMPARE(runtimeFolders({exe.path(), gpu.path(), cpu.path(), empty.path(), odd.path()}),
                 (QStringList{gpu.path(), exe.path(), cpu.path()}));
        QCOMPARE(runtimeFolders({exe.path(), cpu.path()}), (QStringList{exe.path(), cpu.path()}));
        QVERIFY(runtimeFolders({empty.path(), odd.path()}).isEmpty());
    }

    void runtime_onlyTheExpectedFiles() {
        using namespace NativeRuntime;
        Package p;
        p.kind = Kind::Cpu;
        p.version = QStringLiteral("0");
        p.files << File{QStringLiteral("x-a.dll"), QStringLiteral("a.dll"), 5,
                        QByteArray("2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824")};   // "hello"
        p.files << File{QStringLiteral("x-b.dll"), QStringLiteral("b.dll"), 6,
                        QByteArray("711e9609339e92b03ddc0a211827dba421f38f9ed8b9d806e1ffdd8c15ffa03d")};   // "world!"
        QCOMPARE(p.bytes(), qint64(11));
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(verify(p, dir.path()).contains(QStringLiteral("a.dll is missing")));
        QVERIFY(!isComplete(p, dir.path()));
        touch(dir.filePath(QStringLiteral("a.dll")), "hello");
        QVERIFY(verify(p, dir.path()).contains(QStringLiteral("b.dll is missing")));
        // an unfinished download: the size gives it away without reading the file
        touch(dir.filePath(QStringLiteral("b.dll")), "wor");
        QVERIFY(verify(p, dir.path()).contains(QStringLiteral("b.dll has the wrong size")));
        QVERIFY(!isComplete(p, dir.path()));
        // the right size and another content: complete at a glance, refused by its hash
        touch(dir.filePath(QStringLiteral("b.dll")), "w0rld!");
        QVERIFY(isComplete(p, dir.path()));
        QVERIFY(verify(p, dir.path()).contains(QStringLiteral("b.dll is not the expected file")));
        touch(dir.filePath(QStringLiteral("b.dll")), "world!");
        QCOMPARE(verify(p, dir.path()), QString());
        QVERIFY(isComplete(p, dir.path()));
        QCOMPARE(sha256Of(dir.filePath(QStringLiteral("a.dll"))),
                 QByteArray("2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824"));
        QVERIFY(sha256Of(dir.filePath(QStringLiteral("none.dll"))).isEmpty());
        // nothing to compare with is never fine
        QVERIFY(!verify(Package(), dir.path()).isEmpty());
        QVERIFY(!isComplete(Package(), dir.path()));
    }

    void download_planAndHashes() {
        // the Hub's answer: an LFS file's own SHA-256, a small file's blob id (an LFS file's
        // blob id belongs to its pointer and is not used)
        const NativeModels::RepoInfo info = NativeModels::parseRepoInfo(QJsonDocument::fromJson(R"({
            "id": "happytunesai/muscriptor-small-onnx",
            "siblings": [
                {"rfilename": "decoder.onnx.data", "size": 214695936, "blobId": "aaaa",
                 "lfs": {"sha256": "E6F0D9CF3D0C5B0A2E5B1A4C9D8E7F6A5B4C3D2E1F0A9B8C7D6E5F4A3B2C1D0E", "size": 214695936}},
                {"rfilename": "muscriptor.json", "size": 550, "blobId": "CE013625030BA8DBA906F756967F9E9CA394464A"},
                {"rfilename": "README.md", "size": 4910}
            ]})").object());
        QCOMPARE(info.sha256.value(QStringLiteral("decoder.onnx.data")),
                 QByteArray("e6f0d9cf3d0c5b0a2e5b1a4c9d8e7f6a5b4c3d2e1f0a9b8c7d6e5f4a3b2c1d0e"));   // lower case
        QVERIFY(!info.blobIds.contains(QStringLiteral("decoder.onnx.data")));
        QCOMPARE(info.blobIds.value(QStringLiteral("muscriptor.json")), QByteArray("ce013625030ba8dba906f756967f9e9ca394464a"));
        QVERIFY(!info.sha256.contains(QStringLiteral("muscriptor.json")));
        QVERIFY(!info.sha256.contains(QStringLiteral("README.md")) && !info.blobIds.contains(QStringLiteral("README.md")));

        // the plan: every file of the entry, into the folder under its own name, with what the Hub said
        NativeModels::CatalogEntry mus, composer;
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("muscriptor-small"), &mus));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("tv2o-medium"), &composer));
        const QList<NativeModels::DownloadFile> plan = NativeModels::downloadPlan(mus, info, false, QStringLiteral("C:/m"));
        QCOMPARE(int(plan.size()), int(mus.files.size()));
        for (const NativeModels::DownloadFile &f : plan) {
            QVERIFY(f.url.startsWith(QStringLiteral("https://huggingface.co/happytunesai/muscriptor-small-onnx/resolve/main/")));
            QVERIFY(f.target.startsWith(QStringLiteral("C:/m/")));
            if (f.target.endsWith(QStringLiteral("/decoder.onnx.data"))) {
                QCOMPARE(f.bytes, qint64(214695936));
                QCOMPARE(int(f.sha256.size()), 64);
                QVERIFY(f.gitSha1.isEmpty());
            } else if (f.target.endsWith(QStringLiteral("/muscriptor.json"))) {
                QCOMPARE(f.bytes, qint64(550));
                QVERIFY(f.sha256.isEmpty());
                QCOMPARE(int(f.gitSha1.size()), 40);
            }
        }
        // the midi-composer layout: the graphs live in onnx/ on the Hub, side by side on disk
        const QList<NativeModels::DownloadFile> composerPlan =
            NativeModels::downloadPlan(composer, NativeModels::RepoInfo(), true, QStringLiteral("C:/c"));
        QCOMPARE(int(composerPlan.size()), 3);
        QCOMPARE(composerPlan[1].target, QStringLiteral("C:/c/model_token.onnx"));
        QVERIFY(composerPlan[1].url.endsWith(QStringLiteral("/resolve/main/onnx/model_token.onnx?download=true")));
        QCOMPARE(composerPlan[1].bytes, qint64(0));   // nothing known: nothing to hold it to
        QVERIFY(composerPlan[1].sha256.isEmpty());
    }

    void download_continueAndCheck() {
        // where a broken-off download continues
        QCOMPARE(NativeModels::resumeOffset(0, 1000), qint64(0));
        QCOMPARE(NativeModels::resumeOffset(-1, 1000), qint64(0));   // no part
        QCOMPARE(NativeModels::resumeOffset(400, 1000), qint64(400));
        QCOMPARE(NativeModels::resumeOffset(1000, 1000), qint64(-1));  // complete already
        QCOMPARE(NativeModels::resumeOffset(1200, 1000), qint64(0));   // longer than the file: not this file
        QCOMPARE(NativeModels::resumeOffset(400, 0), qint64(400));     // size not known: ask for the rest

        // git's blob ids, as `git hash-object` gives them
        QCOMPARE(NativeModels::gitBlobSha1("hello\n"), QByteArray("ce013625030ba8dba906f756967f9e9ca394464a"));
        QCOMPARE(NativeModels::gitBlobSha1(QByteArray()), QByteArray("e69de29bb2d1d6434b8b29ae775ad8c2e48c5391"));

        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        NativeModels::DownloadFile f;
        f.target = dir.filePath(QStringLiteral("model.onnx"));
        f.bytes = 5;
        f.sha256 = "2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824";   // "hello"
        const QString path = f.target + QStringLiteral(".part");
        QVERIFY(NativeModels::checkDownloaded(path, f).contains(QStringLiteral("missing")));
        touch(path, "hell");
        QVERIFY(NativeModels::checkDownloaded(path, f).contains(QStringLiteral("4 bytes instead of 5")));
        touch(path, "jello");   // the right size, another content
        QVERIFY(NativeModels::checkDownloaded(path, f).contains(QStringLiteral("not the published file")));
        touch(path, "hello");
        QCOMPARE(NativeModels::checkDownloaded(path, f), QString());
        // a small file by its blob id
        NativeModels::DownloadFile small;
        small.target = dir.filePath(QStringLiteral("config.json"));
        small.gitSha1 = "ce013625030ba8dba906f756967f9e9ca394464a";
        touch(small.target + QStringLiteral(".part"), "hello\n");
        QCOMPARE(NativeModels::checkDownloaded(small.target + QStringLiteral(".part"), small), QString());
        touch(small.target + QStringLiteral(".part"), "hello!");
        QVERIFY(!NativeModels::checkDownloaded(small.target + QStringLiteral(".part"), small).isEmpty());
        // nothing known about a file: there only has to be one
        NativeModels::DownloadFile unknown;
        unknown.target = dir.filePath(QStringLiteral("x"));
        touch(unknown.target + QStringLiteral(".part"), "anything");
        QCOMPARE(NativeModels::checkDownloaded(unknown.target + QStringLiteral(".part"), unknown), QString());
    }

    void download_whatIsTriedAgain() {
        // QNetworkReply's codes: 2 closed by the server, 4 timeout, 5 cancelled (a transfer timeout),
        // 7 temporary failure, 99 unknown network error; 203 not found, 201 access denied, 101 proxy
        for (int code : {1, 2, 3, 4, 5, 6, 7, 8, 99}) QVERIFY2(NativeModels::isRetryable(code, 0), qPrintable(QString::number(code)));
        for (int code : {0, 101, 201, 203, 302}) QVERIFY2(!NativeModels::isRetryable(code, 0), qPrintable(QString::number(code)));
        // by the server's answer: busy or broken is tried again, missing or forbidden is not
        for (int status : {408, 429, 500, 502, 503, 504}) QVERIFY(NativeModels::isRetryable(401, status));
        for (int status : {400, 401, 403, 404, 410, 416}) QVERIFY(!NativeModels::isRetryable(2, status));
    }

    void runError_whenMemoryRunsOut() {
        using namespace NativeRuntime;
        // what ONNX Runtime and the CUDA provider say when memory runs out
        for (const char *raw : {
                 "CUDA failure 2: out of memory ; GPU=0 ; hostname=PC ; file=cuda_allocator.cc ; line=47",
                 "Failed to allocate memory for requested buffer of size 268435456",
                 "CUBLAS failure 3: CUBLAS_STATUS_ALLOC_FAILED",
                 "bad allocation: std::bad_alloc",
                 "[ONNXRuntimeError] : 6 : RUNTIME_EXCEPTION : BFCArena::AllocateRawInternal Failed to allocate memory"}) {
            QVERIFY2(isOutOfMemory(QString::fromLatin1(raw)), raw);
        }
        QVERIFY(!isOutOfMemory(QStringLiteral("Invalid input name: prefix")));
        QVERIFY(!isOutOfMemory(QString()));

        const QString raw = QStringLiteral("CUDA failure 2: out of memory ; GPU=0\nstack trace line");
        const QString gpu = runError(QStringLiteral("Transcription"), raw, true);
        QVERIFY(gpu.startsWith(QStringLiteral("Transcription stopped: the graphics card ran out of memory.")));
        QVERIFY(gpu.contains(QStringLiteral("untick GPU")));
        QVERIFY(gpu.contains(QStringLiteral("Monitor tab")));
        QVERIFY(gpu.contains(QStringLiteral("(ONNX Runtime: CUDA failure 2: out of memory ; GPU=0)")));   // first line only
        QVERIFY(!gpu.contains(QStringLiteral("stack trace")));
        const QString cpu = runError(QStringLiteral("Generation"), QStringLiteral("std::bad_alloc"), false);
        QVERIFY(cpu.startsWith(QStringLiteral("Generation stopped: there is not enough free memory.")));
        QVERIFY(cpu.contains(QStringLiteral("smaller model")));
        QVERIFY(!cpu.contains(QStringLiteral("GPU")));
        // anything else stays as it was said
        QCOMPARE(runError(QStringLiteral("Generation"), QStringLiteral("Invalid input"), true),
                 QStringLiteral("Generation failed: Invalid input"));
        // a long text is shortened
        const QString longRaw = QStringLiteral("out of memory ") + QString(400, QLatin1Char('x'));
        QVERIFY(runError(QStringLiteral("T"), longRaw, true).size() < 600);
        QVERIFY(memoryHint(true) != memoryHint(false));
    }

    void runtime_whatIsHosted() {
        using namespace NativeRuntime;
        QVERIFY(!package(Kind::None).isValid());
        if (version().isEmpty()) QSKIP("built without ONNX Runtime");
        const Package cpu = package(Kind::Cpu), gpu = package(Kind::Gpu);
        if (!cpu.isValid()) QSKIP("the files of this ONNX Runtime version are not hosted");
        QVERIFY(gpu.isValid());
        QCOMPARE(cpu.version, version());
        QVERIFY(baseUrl().contains(version()));
        QSet<QString> assets;
        for (const Package &p : {cpu, gpu}) {
            QSet<QString> names;
            for (const File &f : p.files) {
                QVERIFY2(!assets.contains(f.asset), qPrintable(f.asset));   // one name per file where they are hosted
                assets.insert(f.asset);
                names.insert(f.name);
                QVERIFY(f.bytes > 0);
                QCOMPARE(int(f.sha256.size()), 64);
                QCOMPARE(f.sha256, f.sha256.toLower());
                QCOMPARE(fileUrl(f), baseUrl() + f.asset);
            }
            QVERIFY(names.contains(QStringLiteral("onnxruntime.dll")));
            // the CUDA provider is what makes the graphics card package one
            QCOMPARE(names.contains(QStringLiteral("onnxruntime_providers_cuda.dll")), p.kind == Kind::Gpu);
        }
        QVERIFY(gpu.bytes() > cpu.bytes());
#ifdef MIDIEDITOR_ORT_CPU_DIR
        // what a download is checked against is what the editor is built with
        QCOMPARE(verify(cpu, QStringLiteral(MIDIEDITOR_ORT_CPU_DIR)), QString());
#endif
#ifdef MIDIEDITOR_ORT_GPU_DIR
        QCOMPARE(verify(gpu, QStringLiteral(MIDIEDITOR_ORT_GPU_DIR)), QString());
        // ... and the two packages' files are not interchangeable
        QVERIFY(!verify(cpu, QStringLiteral(MIDIEDITOR_ORT_GPU_DIR)).isEmpty());
#endif
    }

    void device_candidateFoldersAndVersions() {
        QTemporaryDir root;
        QVERIFY(root.isValid());
        // cuDNN's installer: <root>/v9.x/bin/12.y (and a CUDA 11 folder that must not come first)
        QVERIFY(QDir(root.path()).mkpath(QStringLiteral("v9.11/bin/12.9")));
        QVERIFY(QDir(root.path()).mkpath(QStringLiteral("v9.11/bin/11.8")));
        QVERIFY(QDir(root.path()).mkpath(QStringLiteral("v9.2/bin/12.4")));
        const QList<QPair<QString, QString>> env{
            {QStringLiteral("CUDA_PATH"), QStringLiteral("C:/CUDA/v13.0")},
            {QStringLiteral("CUDA_PATH_V12_4"), QStringLiteral("C:/CUDA/v12.4")},
            {QStringLiteral("CUDA_PATH_V12_9"), QStringLiteral("C:/CUDA/v12.9")},
            {QStringLiteral("CUDA_PATH_V11_0"), QStringLiteral("C:/CUDA/v11.0")},
            {QStringLiteral("Path"), QStringLiteral("C:/Tools;C:/CUDA/v12.9/bin;C:/Windows")}};
        const QStringList f = NativeDevice::candidateFolders(QStringLiteral("C:/App"), env, root.path());
        QCOMPARE(f.value(0), QStringLiteral("C:/App"));
        QCOMPARE(f.value(1), QStringLiteral("C:/CUDA/v12.9/bin"));  // newest toolkit first
        QCOMPARE(f.value(2), QStringLiteral("C:/CUDA/v12.4/bin"));
        QVERIFY(!f.contains(QStringLiteral("C:/CUDA/v13.0/bin")));  // CUDA 13 is not what the provider loads
        QVERIFY(!f.contains(QStringLiteral("C:/CUDA/v11.0/bin")));
        const int cudnn = int(f.indexOf(QDir::cleanPath(root.filePath(QStringLiteral("v9.11/bin/12.9")))));
        QCOMPARE(cudnn, 3);  // the newest cuDNN, its CUDA 12 folder
        QVERIFY(f.indexOf(QDir::cleanPath(root.filePath(QStringLiteral("v9.2/bin/12.4")))) > cudnn);
        QVERIFY(!f.contains(QDir::cleanPath(root.filePath(QStringLiteral("v9.11/bin/11.8")))));
        QVERIFY(f.contains(QStringLiteral("C:/Tools")));
        QCOMPARE(f.count(QStringLiteral("C:/CUDA/v12.9/bin")), 1);  // PATH does not repeat it
        // CUDA_PATH itself counts when it is a 12.x toolkit
        const QStringList g = NativeDevice::candidateFolders(QString(), {{QStringLiteral("CUDA_PATH"), QStringLiteral("D:/cuda/v12.6")}},
                                                             QStringLiteral("D:/nowhere"));
        QCOMPARE(g, QStringList{QStringLiteral("D:/cuda/v12.6/bin")});

        QCOMPARE(NativeDevice::versionText(12090), QStringLiteral("12.9"));
        QCOMPARE(NativeDevice::versionText(13000), QStringLiteral("13.0"));
        QCOMPARE(NativeDevice::versionText(0), QStringLiteral("?"));
        QVERIFY(NativeDevice::requiredDlls().contains(QStringLiteral("cudnn64_9.dll")));
        QVERIFY(NativeDevice::requiredDlls().contains(QStringLiteral("cudart64_12.dll")));
    }
};

QTEST_GUILESS_MAIN(TestNativeModels)
#include "test_native_models.moc"
