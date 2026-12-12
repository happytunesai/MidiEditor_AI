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
 *  9. Downloads, what keeps a file right: nothing is fetched without the
 *     Hub's answer, which answers to a file request carry bytes of the file
 *     (never an error's page), the disk space a continued download still
 *     needs, and a check that can be given up in the middle of a large file.
 * 10. The installed models are read from the disk once for a burst of
 *     questions and again when the list changed.
 * 11. Names are unique in the lists (a fork says whose it is), own folders
 *     keep their names, ids from the Hub or the settings are validated before
 *     they become folders, the search listing rules results out, the Hub's
 *     answers are kept for the session, a download's lock is seen by another
 *     window, and the first version's setting waits for its folder.
 */

#include <QtTest/QtTest>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QRegularExpression>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QObject>
#include <QTemporaryDir>

#include <atomic>

#include "../src/AppPaths.h"
#include "../src/generator/NativeDevice.h"
#include "../src/generator/NativeModels.h"
#include "../src/generator/NativeRuntime.h"

#include "ScramblingTranslator.h"

class TestNativeModels : public QObject {
    Q_OBJECT

private:
    static void touch(const QString &path, const QByteArray &content = QByteArray("x")) {
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(content);
    }

private slots:
    // The repos and folders a user added live in the settings: a throwaway scope, so the lists
    // below are the starting list plus what a test adds - never what this PC has saved.
    void initTestCase() {
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTest"), QStringLiteral("test_native_models"));
        AppPaths::settings()->clear();
    }
    void cleanupTestCase() {
        AppPaths::settings()->clear();
        AppPaths::setSettingsScopeForTests(QString(), QString());
    }

    void checkFolder_needsBothFilesAndTokenizerV2() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(NativeModels::checkFolder(QString()).size() > 0);
        // the shown text of the class itself, so the check holds in any interface language
        QCOMPARE(NativeModels::checkFolder(dir.filePath(QStringLiteral("missing"))),
                 NativeModels::tr("The folder does not exist."));
        QCOMPARE(NativeModels::checkFolder(dir.path()),
                 NativeModels::tr("It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), "
                                  "orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and "
                                  "muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, "
                                  "beat_model.onnx and beat_this.json (the beat tracker)."));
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
        // one answer with every result's files: no request per result to rule one out
        QVERIFY(NativeModels::hubSearchUrl(QStringLiteral("midi")).contains(QStringLiteral("full=true")));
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

    // An id from the Hub or the settings becomes a folder name: anything but "user/name" is
    // never taken, wherever it comes from.
    void repoIds_validatedBeforeTheyBecomeFolders() {
        const QByteArray search("[{\"id\": \"a/b\"}, {\"id\": \"x/..\"}, {\"id\": \"x/..\\\\..\\\\Users\"},"
                                " {\"modelId\": \"../c\"}, {\"id\": \"c/d\"}]");
        QCOMPARE(NativeModels::parseSearch(search), QStringList({QStringLiteral("a/b"), QStringLiteral("c/d")}));
        QJsonObject bad;
        bad.insert(QStringLiteral("id"), QStringLiteral("x/..\\..\\Users\\Public"));
        QVERIFY(!NativeModels::parseRepoInfo(bad).ok);
        bad.insert(QStringLiteral("id"), QStringLiteral("x/.."));
        QVERIFY(!NativeModels::parseRepoInfo(bad).ok);

        // a hand-edited list: the bad entry is not listed (and never a folder), the good one is
        AppPaths::settings()->setValue(QStringLiteral("Generator/native_repos"),
                                       QStringList{QStringLiteral("x/..\\..\\evil"), QStringLiteral("someone/fine")});
        bool fine = false;
        for (const NativeModels::CatalogEntry &entry : NativeModels::catalog()) {
            QVERIFY2(!entry.repo.contains(QLatin1String("..")), qPrintable(entry.repo));
            fine = fine || entry.repo == QLatin1String("someone/fine");
        }
        QVERIFY(fine);
        // and nothing that is not an id is added
        NativeModels::instance()->addRepo(QStringLiteral("a/../b"));
        QVERIFY(!NativeModels::savedRepos().contains(QStringLiteral("a/../b")));
        AppPaths::settings()->remove(QStringLiteral("Generator/native_repos"));

        // every folder the manager writes into or deletes lies below the models folder
        QVERIFY(NativeModels::isInside(QStringLiteral("C:/data/models"), QStringLiteral("C:/data/models/tv2o-medium")));
        QVERIFY(!NativeModels::isInside(QStringLiteral("C:/data/models"), QStringLiteral("C:/data/models")));
        QVERIFY(!NativeModels::isInside(QStringLiteral("C:/data/models"), QStringLiteral("C:/data/models/../x")));
        QVERIFY(!NativeModels::isInside(QStringLiteral("C:/data/models"), QStringLiteral("C:/data/models2/x")));
        QVERIFY(!NativeModels::isInside(QString(), QStringLiteral("C:/x")));
    }

    // The search listing names each result's files: a result without the export, or a gated
    // one, is ruled out without a request of its own.
    void searchListing_rulesOutWithoutARequestEach() {
        const QByteArray listing(
            "[{\"id\": \"a/onnx\", \"gated\": false, \"siblings\": [{\"rfilename\": \"onnx/model_base.onnx\"},"
            " {\"rfilename\": \"onnx/model_token.onnx\"}]},"
            " {\"id\": \"b/torch\", \"siblings\": [{\"rfilename\": \"model.pth\"}]},"
            " {\"id\": \"c/gated\", \"gated\": \"manual\", \"siblings\": [{\"rfilename\": \"onnx/model_base.onnx\"},"
            " {\"rfilename\": \"onnx/model_token.onnx\"}]},"
            " {\"id\": \"d/nofiles\"}, {\"id\": \"e/..\"}]");
        const QList<NativeModels::RepoInfo> infos = NativeModels::parseSearchInfos(listing);
        QCOMPARE(infos.size(), 4);   // the bad id is not one of them
        QCOMPARE(infos[0].repo, QStringLiteral("a/onnx"));
        QVERIFY(infos[0].compatible && !infos[0].gated);
        QVERIFY(!infos[1].files.isEmpty() && !infos[1].compatible);
        QVERIFY(infos[2].compatible && infos[2].gated);
        QVERIFY(infos[3].files.isEmpty());   // a listing without files: checked the long way
    }

    // What the Hub said is kept for the session: the manager does not ask again each time it
    // opens - until the answer is old, or a download of the repo failed its check.
    void repoInfo_keptForTheSession() {
        NativeModels::RepoInfo info;
        info.ok = true;
        info.repo = QStringLiteral("Someone/Model");
        info.onnxBytes = 42;
        NativeModels::RepoInfo got;
        QVERIFY(!NativeModels::cachedRepoInfo(QStringLiteral("someone/model"), &got));
        NativeModels::rememberRepoInfo(QStringLiteral("Someone/Model"), info);
        QVERIFY(NativeModels::cachedRepoInfo(QStringLiteral("someone/model"), &got));
        QCOMPARE(got.onnxBytes, qint64(42));
        QVERIFY(!NativeModels::cachedRepoInfo(QStringLiteral("someone/model"), &got, 0));   // too old
        NativeModels::forgetRepoInfo(QStringLiteral("SOMEONE/model"));
        QVERIFY(!NativeModels::cachedRepoInfo(QStringLiteral("someone/model"), &got));
        // an answer that could not be read is never kept
        NativeModels::rememberRepoInfo(QStringLiteral("x/y"), NativeModels::RepoInfo());
        QVERIFY(!NativeModels::cachedRepoInfo(QStringLiteral("x/y"), &got));
    }

    // A download holds a lock in its folder: another editor window sees it and leaves the
    // files alone; a lock left by a process that ended does not count.
    void download_lockOfAnotherWindow() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(!NativeModels::isBeingDownloaded(dir.path()));
        {
            QLockFile lock(NativeModels::downloadLockPath(dir.path()));
            lock.setStaleLockTime(0);
            QVERIFY(lock.tryLock(0));
            qint64 pid = 0;
            QVERIFY(NativeModels::isBeingDownloaded(dir.path(), &pid));
            QCOMPARE(pid, QCoreApplication::applicationPid());
        }
        QVERIFY(!NativeModels::isBeingDownloaded(dir.path()));
        QVERIFY(!QFileInfo::exists(NativeModels::downloadLockPath(dir.path())));
        QVERIFY(!NativeModels::isBeingDownloaded(QString()));
    }

    // The first version's single setting is moved into the own folders only once its folder
    // could be looked at: a drive that is not there at this start loses nothing.
    void legacySetting_keptUntilItsFolderIsThere() {
        const QString key = QStringLiteral("Generator/native_model_dir");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString missing = dir.filePath(QStringLiteral("not-plugged-in"));
        AppPaths::settings()->setValue(key, missing);
        NativeModels::migrateLegacySetting();
        QCOMPARE(AppPaths::settings()->value(key).toString(), missing);
        QVERIFY(QDir().mkpath(missing));
        NativeModels::migrateLegacySetting();
        QVERIFY(!AppPaths::settings()->contains(key));
        bool moved = false;
        for (const QString &f : NativeModels::customFolders()) moved = moved || QDir(f) == QDir(missing);
        QVERIFY(moved);
        NativeModels::instance()->removeCustomFolder(missing);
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

    // No two models have the same name in the lists: a fork never takes over the name of the
    // model it was forked from, and two forks of one name both say whose they are.
    void names_uniqueInTheLists() {
        NativeModels::CatalogEntry builtIn;
        builtIn.id = QStringLiteral("music-llama");
        builtIn.name = QStringLiteral("Music-Llama");
        builtIn.author = QStringLiteral("asigalov61");
        builtIn.repo = QStringLiteral("asigalov61/Music-Llama");
        const NativeModels::CatalogEntry fork = NativeModels::entryForRepo(QStringLiteral("someone/Music-Llama"));
        const NativeModels::CatalogEntry a = NativeModels::entryForRepo(QStringLiteral("a/x-model"));
        const NativeModels::CatalogEntry b = NativeModels::entryForRepo(QStringLiteral("b/X-Model"));
        const NativeModels::CatalogEntry lone = NativeModels::entryForRepo(QStringLiteral("c/lone"));
        const QList<NativeModels::CatalogEntry> catalog{builtIn, fork, a, b, lone};
        QCOMPARE(NativeModels::listName(builtIn, catalog), QStringLiteral("Music-Llama (native)"));
        QCOMPARE(NativeModels::listName(fork, catalog), QStringLiteral("Music-Llama (someone) (native)"));
        QCOMPARE(NativeModels::listName(a, catalog), QStringLiteral("x-model (a) (native)"));
        QCOMPARE(NativeModels::listName(b, catalog), QStringLiteral("X-Model (b) (native)"));
        QCOMPARE(NativeModels::listName(lone, catalog), QStringLiteral("lone (native)"));
        // the fork's name does not depend on whether the starting list's model is installed
        QCOMPARE(NativeModels::listName(fork, {builtIn, fork}), QStringLiteral("Music-Llama (someone) (native)"));
        QStringList names;
        for (const auto &e : catalog) names << NativeModels::listName(e, catalog);
        names.removeDuplicates();
        QCOMPARE(names.size(), catalog.size());
        QVERIFY(NativeModels::isNativeName(NativeModels::qualifiedName(fork)));

        // a found repo also answers to the form with its author, which never changes
        NativeModels::Model m;
        m.name = QStringLiteral("lone (native)");
        m.alias = NativeModels::qualifiedName(lone);
        QVERIFY(NativeModels::answersTo(m, QStringLiteral("lone (native)")));
        QVERIFY(NativeModels::answersTo(m, QStringLiteral("lone (c) (native)")));
        QVERIFY(!NativeModels::answersTo(m, QStringLiteral("lone (d) (native)")));
        // the stable ids: the catalog id, or the own folder
        m.catalogId = QStringLiteral("c--lone");
        QCOMPARE(NativeModels::idOf(m), QStringLiteral("c--lone"));
        NativeModels::Model own;
        own.folder = QDir::tempPath() + QStringLiteral("/models/fast4bit");
        QCOMPARE(NativeModels::idOf(own), QStringLiteral("own:") + QDir::cleanPath(QDir(own.folder).absolutePath()));

        // own folders: an earlier folder that is unplugged or removed does not hand its name on
        const QStringList both{QStringLiteral("C:/a/fast4bit"), QStringLiteral("D:/b/fast4bit")};
        QCOMPARE(NativeModels::ownNames(both, {}),
                 (QStringList{QStringLiteral("fast4bit (native, own)"), QStringLiteral("fast4bit 2 (native, own)")}));
        QCOMPARE(NativeModels::ownNames({QStringLiteral("D:/b/fast4bit")}, {QStringLiteral("fast4bit 2 (native, own)")}),
                 QStringList{QStringLiteral("fast4bit 2 (native, own)")});
        // a stored name another folder before it has, or one that is not an own folder's, is not taken
        QCOMPARE(NativeModels::ownNames(both, {QString(), QStringLiteral("fast4bit (native, own)")}),
                 (QStringList{QStringLiteral("fast4bit (native, own)"), QStringLiteral("fast4bit 2 (native, own)")}));
        QCOMPARE(NativeModels::ownNames({QStringLiteral("C:/a/q4")}, {QStringLiteral("Music-Llama (native)")}),
                 QStringList{QStringLiteral("q4 (native, own)")});
    }

    // Through the real list: two own folders of one folder name keep their names when the
    // first one is taken out of the list - a saved choice of it finds nothing instead of
    // quietly running the other folder.
    void ownFolders_keepTheirNames() {
        QTemporaryDir first, second;
        QVERIFY(first.isValid() && second.isValid());
        const QString a = first.filePath(QStringLiteral("fast4bit"));
        const QString b = second.filePath(QStringLiteral("fast4bit"));
        QVERIFY(QDir().mkpath(a) && QDir().mkpath(b));
        touch(QDir(a).filePath(QStringLiteral("orpheus.onnx")));
        touch(QDir(b).filePath(QStringLiteral("orpheus.onnx")));
        QCOMPARE(NativeModels::instance()->addCustomFolder(a), QString());
        QCOMPARE(NativeModels::instance()->addCustomFolder(b), QString());
        const auto nameOf = [](const QString &folder) {
            for (const NativeModels::Model &m : NativeModels::installed())
                if (QDir(m.folder) == QDir(folder)) return m.name;
            return QString();
        };
        QCOMPARE(nameOf(a), QStringLiteral("fast4bit (native, own)"));
        QCOMPARE(nameOf(b), QStringLiteral("fast4bit 2 (native, own)"));
        // the first folder's drive is gone for a while: the second keeps its name
        QVERIFY(QFile::remove(QDir(a).filePath(QStringLiteral("orpheus.onnx"))));
        NativeModels::instance()->notifyChanged();
        QCOMPARE(nameOf(b), QStringLiteral("fast4bit 2 (native, own)"));
        QVERIFY(NativeModels::folderFor(QStringLiteral("fast4bit (native, own)")).isEmpty());
        // ... and when it is taken out of the list
        NativeModels::instance()->removeCustomFolder(a);
        QCOMPARE(nameOf(b), QStringLiteral("fast4bit 2 (native, own)"));
        QVERIFY(NativeModels::folderFor(QStringLiteral("fast4bit (native, own)")).isEmpty());
        QVERIFY(QDir(NativeModels::folderFor(QStringLiteral("fast4bit 2 (native, own)"))) == QDir(b));
        const QString id = NativeModels::idForName(QStringLiteral("fast4bit 2 (native, own)"));
        QVERIFY(id.startsWith(QStringLiteral("own:")));
        QCOMPARE(NativeModels::nameForId(id), QStringLiteral("fast4bit 2 (native, own)"));
        NativeModels::instance()->removeCustomFolder(b);
    }

    // Blanks around a model's name (a tool call's argument) keep it a model on this PC: it
    // is never taken for a Space's model, and it finds its folder.
    void names_blanksAroundStayOnThisPc() {
        QVERIFY(NativeModels::isNativeName(QStringLiteral("Orpheus medium (native) ")));
        QVERIFY(NativeModels::isNativeName(QStringLiteral("  my4bit (native, own)\n")));
        QVERIFY(NativeModels::isNativeName(QString::fromLatin1(NativeModels::kLegacyName) + QLatin1Char(' ')));
        QVERIFY(!NativeModels::isNativeName(QStringLiteral(" Orpheus Large Fine-Tuned Model ")));
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString folder = dir.filePath(QStringLiteral("blank4bit"));
        QVERIFY(QDir().mkpath(folder));
        touch(QDir(folder).filePath(QStringLiteral("orpheus.onnx")));
        QCOMPARE(NativeModels::instance()->addCustomFolder(folder), QString());
        QVERIFY(QDir(NativeModels::folderFor(QStringLiteral(" blank4bit (native, own) "))) == QDir(folder));
        QVERIFY(NativeModels::isOrpheusName(QStringLiteral("blank4bit (native, own) ")));
        NativeModels::instance()->removeCustomFolder(folder);
    }

    // The model manager marks one model of every kind as the one to start
    // with: a new user cannot tell from the names which one a tab needs.
    void startingList_oneToStartWithPerKind() {
        QHash<int, QStringList> recommended;
        for (const NativeModels::CatalogEntry &e : NativeModels::catalog()) {
            if (e.recommended) recommended[int(e.family)] << e.id;
        }
        QCOMPARE(recommended.value(int(NativeModels::Family::MidiComposer)), QStringList{QStringLiteral("tv2o-medium")});
        QCOMPARE(recommended.value(int(NativeModels::Family::Orpheus)), QStringList{QStringLiteral("orpheus-medium")});
        QCOMPARE(recommended.value(int(NativeModels::Family::MuScriptor)),
                 QStringList{QStringLiteral("muscriptor-medium")});
        QCOMPARE(recommended.value(int(NativeModels::Family::BeatThis)), QStringList{QStringLiteral("beat-this")});
        // a repo the user found or entered is never one of them
        QVERIFY(!NativeModels::entryForRepo(QStringLiteral("someone/some-midi-model")).recommended);
    }

    // Which models also run online on a Space - the "Also as Space" column.
    void startingList_alsoOnASpace() {
        QHash<QString, QString> space, model;
        for (const NativeModels::CatalogEntry &e : NativeModels::catalog()) {
            space.insert(e.id, e.space);
            model.insert(e.id, e.spaceModel);
            QCOMPARE(e.space.isEmpty(), e.spaceModel.isEmpty());
        }
        QCOMPARE(space.value(QStringLiteral("tv2o-medium")), QStringLiteral("midi-composer"));
        QCOMPARE(model.value(QStringLiteral("tv2o-medium-jpop")),
                 QStringLiteral("generic pretrain model (tv2o-medium) by skytnt with jpop lora"));
        QCOMPARE(model.value(QStringLiteral("music-llama")), QStringLiteral("generic pretrain model (tv2o-large) by asigalov61"));
        QCOMPARE(space.value(QStringLiteral("orpheus-medium")), QStringLiteral("Orpheus"));
        QCOMPARE(model.value(QStringLiteral("orpheus-large-ft")), QStringLiteral("Orpheus Large Fine-Tuned Model"));
        // only on this PC: no Space runs them
        QVERIFY(space.value(QStringLiteral("muscriptor-small")).isEmpty());
        QVERIFY(space.value(QStringLiteral("beat-this")).isEmpty());
        QVERIFY(space.value(QStringLiteral("bread-tv2o-medium")).isEmpty());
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
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("a.dll is missing")));
        QVERIFY(!isComplete(p, dir.path()));
        touch(dir.filePath(QStringLiteral("a.dll")), "hello");
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("b.dll is missing")));
        // an unfinished download: the size gives it away without reading the file
        touch(dir.filePath(QStringLiteral("b.dll")), "wor");
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("b.dll has the wrong size")));
        QVERIFY(!isComplete(p, dir.path()));
        // the right size and another content: complete at a glance, refused by its hash
        touch(dir.filePath(QStringLiteral("b.dll")), "w0rld!");
        QVERIFY(isComplete(p, dir.path()));
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("b.dll is not the expected file")));
        touch(dir.filePath(QStringLiteral("b.dll")), "world!");
        QCOMPARE(verify(p, dir.path()).english(), QString());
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
        QVERIFY(NativeModels::checkDownloaded(path, f).english().contains(QStringLiteral("missing")));
        touch(path, "hell");
        QVERIFY(NativeModels::checkDownloaded(path, f).english().contains(QStringLiteral("4 bytes instead of 5")));
        touch(path, "jello");   // the right size, another content
        QVERIFY(NativeModels::checkDownloaded(path, f).english().contains(QStringLiteral("not the published file")));
        touch(path, "hello");
        QCOMPARE(NativeModels::checkDownloaded(path, f).english(), QString());
        // a small file by its blob id
        NativeModels::DownloadFile small;
        small.target = dir.filePath(QStringLiteral("config.json"));
        small.gitSha1 = "ce013625030ba8dba906f756967f9e9ca394464a";
        touch(small.target + QStringLiteral(".part"), "hello\n");
        QCOMPARE(NativeModels::checkDownloaded(small.target + QStringLiteral(".part"), small).english(), QString());
        touch(small.target + QStringLiteral(".part"), "hello!");
        QVERIFY(!NativeModels::checkDownloaded(small.target + QStringLiteral(".part"), small).isEmpty());
        // nothing known about a file: there only has to be one - which is why such a file is
        // not downloaded in the first place
        NativeModels::DownloadFile unknown;
        unknown.target = dir.filePath(QStringLiteral("x"));
        touch(unknown.target + QStringLiteral(".part"), "anything");
        QCOMPARE(NativeModels::checkDownloaded(unknown.target + QStringLiteral(".part"), unknown).english(), QString());
        QVERIFY(!NativeModels::isCheckable(unknown));
    }

    void download_onlyWithTheHubsAnswer() {
        NativeModels::CatalogEntry mus, composer;
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("muscriptor-small"), &mus));
        QVERIFY(NativeModels::catalogEntry(QStringLiteral("tv2o-medium"), &composer));
        // no answer yet (the row still says "checking..."), or one that could not be read:
        // nothing is known that the files could be held to
        QVERIFY(!NativeModels::canDownload(mus, NativeModels::RepoInfo()));
        QVERIFY(!NativeModels::canDownload(composer, NativeModels::RepoInfo()));

        NativeModels::RepoInfo info;
        info.ok = true;
        info.repo = mus.repo;
        qint64 size = 100;
        for (const QString &f : mus.files) info.files.insert(f, size++);
        QVERIFY(NativeModels::canDownload(mus, info));
        for (const NativeModels::DownloadFile &f : NativeModels::downloadPlan(mus, info, false, QStringLiteral("C:/m")))
            QVERIFY2(NativeModels::isCheckable(f), qPrintable(f.target));
        NativeModels::RepoInfo gated = info;   // needs an access request first
        gated.gated = true;
        QVERIFY(!NativeModels::canDownload(mus, gated));
        NativeModels::RepoInfo incomplete = info;   // a file is not there
        incomplete.files.remove(QStringLiteral("decoder.onnx.data"));
        QVERIFY(!NativeModels::canDownload(mus, incomplete));
        // one file the Hub names neither a size nor a hash for: its download could not be checked
        NativeModels::RepoInfo sizeless = info;
        sizeless.files.insert(QStringLiteral("README.md"), qint64(0));
        QVERIFY(!NativeModels::canDownload(mus, sizeless));
        sizeless.blobIds.insert(QStringLiteral("README.md"), QByteArray("e69de29bb2d1d6434b8b29ae775ad8c2e48c5391"));
        QVERIFY(NativeModels::canDownload(mus, sizeless));   // an empty file, known by its blob id

        // the midi-composer layout: both graphs, and config.json when the repo has one
        NativeModels::RepoInfo llama;
        llama.ok = true;
        llama.compatible = true;
        llama.files.insert(QStringLiteral("onnx/model_base.onnx"), qint64(800));
        llama.files.insert(QStringLiteral("onnx/model_token.onnx"), qint64(95));
        QVERIFY(NativeModels::canDownload(composer, llama));
        llama.hasConfig = true;   // said to be there, nothing known about it
        QVERIFY(!NativeModels::canDownload(composer, llama));
        llama.files.insert(QStringLiteral("config.json"), qint64(2016));
        QVERIFY(NativeModels::canDownload(composer, llama));
        llama.compatible = false;
        QVERIFY(!NativeModels::canDownload(composer, llama));

        NativeModels::DownloadFile f;
        QVERIFY(!NativeModels::isCheckable(f));
        f.bytes = 1;
        QVERIFY(NativeModels::isCheckable(f));
        f = NativeModels::DownloadFile();
        f.sha256 = "2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824";
        QVERIFY(NativeModels::isCheckable(f));
        f = NativeModels::DownloadFile();
        f.gitSha1 = "ce013625030ba8dba906f756967f9e9ca394464a";
        QVERIFY(NativeModels::isCheckable(f));
    }

    void download_whatBecomesOfAnAnswer() {
        using Action = NativeModels::BodyAction;
        // the header that says which bytes a partial answer carries
        qint64 first = -1, total = -1;
        QVERIFY(NativeModels::parseContentRange("bytes 400-999/1000", &first, &total));
        QCOMPARE(first, qint64(400));
        QCOMPARE(total, qint64(1000));
        QVERIFY(NativeModels::parseContentRange(" Bytes 0-0/1 ", &first, &total));
        QCOMPARE(first, qint64(0));
        QCOMPARE(total, qint64(1));
        QVERIFY(NativeModels::parseContentRange("bytes 400-999/*", &first, &total));   // total not named
        QCOMPARE(first, qint64(400));
        QCOMPARE(total, qint64(-1));
        QVERIFY(NativeModels::parseContentRange("bytes 5-9/10", nullptr, nullptr));
        for (const char *bad : {"", "bytes", "bytes */1000", "bytes 400-999", "bytes 999-400/1000", "bytes 400-999/900",
                                "bytes 400-999/999", "bytes x-999/1000", "bytes 400-y/1000", "bytes -5-9/10",
                                "items 0-5/6", "400-999/1000"}) {
            QVERIFY2(!NativeModels::parseContentRange(bad, &first, &total), bad);
        }

        // asked from the start: the whole file
        QCOMPARE(NativeModels::bodyAction(200, 0, QByteArray(), 1000), Action::Append);
        // asked for the rest: exactly that range continues the part
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 400-999/1000", 1000), Action::Append);
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 400-999/*", 1000), Action::Append);
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 400-899/900", 0), Action::Append);   // size not known
        // a server that ignores the range sends everything: the part starts over
        QCOMPARE(NativeModels::bodyAction(200, 400, QByteArray(), 1000), Action::Restart);
        // another range, none named, the range of a file of another size: not what continues the part
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 0-999/1000", 1000), Action::Drop);
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 500-999/1000", 1000), Action::Drop);
        QCOMPARE(NativeModels::bodyAction(206, 400, QByteArray(), 1000), Action::Drop);
        QCOMPARE(NativeModels::bodyAction(206, 400, "bytes 400-899/900", 1000), Action::Drop);
        // the page of an error is never the file - from the start as little as in a continuation
        for (int status : {0, 204, 301, 302, 400, 401, 403, 404, 408, 416, 429, 500, 502, 503}) {
            QVERIFY2(NativeModels::bodyAction(status, 0, QByteArray(), 1000) == Action::Drop,
                     qPrintable(QString::number(status)));
            QVERIFY2(NativeModels::bodyAction(status, 400, "bytes 400-999/1000", 1000) == Action::Drop,
                     qPrintable(QString::number(status)));
        }
    }

    void download_spaceForWhatIsStillToCome() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QList<NativeModels::DownloadFile> plan;
        const auto add = [&](const QString &name, qint64 bytes) {
            NativeModels::DownloadFile f;
            f.target = dir.filePath(name);
            f.bytes = bytes;
            plan << f;
        };
        add(QStringLiteral("a.onnx"), 1000);
        add(QStringLiteral("b.onnx"), 500);
        add(QStringLiteral("c.json"), 300);
        add(QStringLiteral("d.md"), 200);
        QCOMPARE(NativeModels::remainingBytes(plan), qint64(2000));   // nothing there yet: all of it
        touch(dir.filePath(QStringLiteral("a.onnx.part")), QByteArray(400, 'x'));   // broke off: the rest
        touch(dir.filePath(QStringLiteral("c.json.part")), QByteArray(300, 'x'));   // complete
        touch(dir.filePath(QStringLiteral("d.md.part")), QByteArray(250, 'x'));     // too long: starts over in its place
        QCOMPARE(NativeModels::remainingBytes(plan), qint64(600 + 500));
        QCOMPARE(NativeModels::remainingBytes(QList<NativeModels::DownloadFile>()), qint64(0));
    }

    void download_checkCanBeGivenUp() {
        // a large file is read in pieces, and the check stops between two of them when asked to
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QByteArray content(3 * 1024 * 1024 + 123, 'm');
        content[1500000] = 'x';
        NativeModels::DownloadFile big;
        big.target = dir.filePath(QStringLiteral("model.onnx"));
        big.bytes = content.size();
        big.sha256 = QCryptographicHash::hash(content, QCryptographicHash::Sha256).toHex();
        const QString part = big.target + QStringLiteral(".part");
        touch(part, content);
        QCOMPARE(NativeModels::checkDownloaded(part, big).english(), QString());   // the pieces add up to the file's hash
        std::atomic_bool cancel{false};
        QCOMPARE(NativeModels::checkDownloaded(part, big, &cancel).english(), QString());
        cancel.store(true);
        const QString stopped = NativeModels::checkDownloaded(part, big, &cancel).english();
        QVERIFY(stopped.contains(QStringLiteral("stopped")));   // neither fine nor "not the file"
        QVERIFY(!stopped.contains(QStringLiteral("not the published file")));
        // a blob id over several pieces
        NativeModels::DownloadFile blob;
        blob.target = big.target;
        blob.gitSha1 = NativeModels::gitBlobSha1(content);
        QCOMPARE(NativeModels::checkDownloaded(part, blob).english(), QString());
        content[7] = 'y';   // the same size, another content
        touch(part, content);
        QVERIFY(NativeModels::checkDownloaded(part, big).english().contains(QStringLiteral("not the published file")));
        QVERIFY(NativeModels::checkDownloaded(part, blob).english().contains(QStringLiteral("not the published file")));
    }

    void installed_oneLookServesABurst() {
        // every question by a model's name asks for the installed models: the folders are read
        // once for a burst of questions, and again when the list changed
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        touch(dir.filePath(QStringLiteral("orpheus.onnx")));
        QCOMPARE(NativeModels::instance()->addCustomFolder(dir.path()), QString());
        QElapsedTimer burst;
        burst.start();
        QString name;
        for (const NativeModels::Model &m : NativeModels::installed())
            if (QDir(m.folder) == QDir(dir.path())) name = m.name;
        QVERIFY(NativeModels::isNativeName(name));
        QVERIFY(NativeModels::isOrpheusName(name));
        QVERIFY(!NativeModels::isTranscriberName(name));
        QVERIFY(!NativeModels::isHelperName(name));
        QVERIFY(QDir(NativeModels::folderFor(name)) == QDir(dir.path()));
        // the model's file goes away behind the editor's back: within the burst the answer is
        // still the first look's - nothing was read again
        QVERIFY(QFile::remove(dir.filePath(QStringLiteral("orpheus.onnx"))));
        const bool remembered = NativeModels::isOrpheusName(name);
        if (burst.elapsed() < 1500) QVERIFY(remembered);   // a stalled run has outlived the burst
        // the word that the list changed makes the next question look again
        NativeModels::instance()->notifyChanged();
        QVERIFY(!NativeModels::isOrpheusName(name));
        QVERIFY(NativeModels::folderFor(name).isEmpty());
        NativeModels::instance()->removeCustomFolder(dir.path());
    }

    void download_whatIsTriedAgain() {
        // QNetworkReply's codes: 2 closed by the server, 4 timeout, 5 cancelled (a transfer timeout),
        // 7 temporary failure, 99 unknown network error; 203 not found, 201 access denied, 101 proxy
        for (int code : {1, 2, 3, 4, 5, 7, 8, 99}) QVERIFY2(NativeModels::isRetryable(code, 0), qPrintable(QString::number(code)));
        // a refused certificate (6) or a refused redirect (10 too many, 11 insecure) meets the same
        // answer on every try: the user is told at once instead of after four waits
        for (int code : {6, 10, 11}) QVERIFY2(!NativeModels::isRetryable(code, 0), qPrintable(QString::number(code)));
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
                 "bad allocation",   // MSVC's std::bad_alloc::what(), as it stands
                 "[ONNXRuntimeError] : 6 : RUNTIME_EXCEPTION : BFCArena::AllocateRawInternal Failed to allocate memory"}) {
            QVERIFY2(isOutOfMemory(QString::fromLatin1(raw)), raw);
        }
        QVERIFY(!isOutOfMemory(QStringLiteral("Invalid input name: prefix")));
        QVERIFY(!isOutOfMemory(QString()));

        const QString raw = QStringLiteral("CUDA failure 2: out of memory ; GPU=0\nstack trace line");
        const QString gpu = runError(Run::Transcription, raw, true).english();
        QVERIFY(gpu.startsWith(QStringLiteral("Transcription stopped: the graphics card ran out of memory.")));
        QVERIFY(gpu.contains(QStringLiteral("Settings > MIDI Models > Device")));
        QVERIFY(gpu.contains(QStringLiteral("Monitor tab")));
        QVERIFY(gpu.contains(QStringLiteral("(ONNX Runtime: CUDA failure 2: out of memory ; GPU=0)")));   // first line only
        QVERIFY(!gpu.contains(QStringLiteral("stack trace")));
        const QString cpu = runError(Run::Generation, QStringLiteral("std::bad_alloc"), false).english();
        QVERIFY(cpu.startsWith(QStringLiteral("Generation stopped: there is not enough free memory.")));
        QVERIFY(cpu.contains(QStringLiteral("smaller model")));
        QVERIFY(!cpu.contains(QStringLiteral("GPU")));
        // anything else stays as it was said
        QCOMPARE(runError(Run::Generation, QStringLiteral("Invalid input"), true).english(),
                 QStringLiteral("Generation failed: Invalid input"));
        // each run has its own sentence (I18N-356), never a subject put into a frame
        QCOMPARE(runError(Run::Repitching, QStringLiteral("Invalid input"), true).english(),
                 QStringLiteral("Re-pitching failed: Invalid input"));
        QCOMPARE(runError(Run::TempoDetection, QStringLiteral("Invalid input"), false).english(),
                 QStringLiteral("Tempo detection failed: Invalid input"));
        QCOMPARE(runError(Run::Loading, QStringLiteral("Invalid input"), false).english(),
                 QStringLiteral("Loading the model failed: Invalid input"));
        // a long text is shortened
        const QString longRaw = QStringLiteral("out of memory ") + QString(400, QLatin1Char('x'));
        QVERIFY(runError(Run::Transcription, longRaw, true).english().size() < 600);
        QVERIFY(memoryHint(true).english() != memoryHint(false).english());

        // Phase 54: under a translator that alters every sentence the AI's text stays
        // English, the widget's is translated - the runtime's own words stay as they were
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        const UiText message = runError(Run::Transcription, raw, true);
        QCOMPARE(message.english(), gpu);
        QVERIFY(!message.display().contains(QStringLiteral("graphics card")));
        QVERIFY2(message.display().contains(QStringLiteral("CUDA failure 2: out of memory ; GPU=0")), qPrintable(message.display()));
        // the places the hint names are the widgets' own texts, translated with them
        QVERIFY(message.display().contains(ScramblingTranslator::scramble(QStringLiteral("Free Model Memory"))));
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
        // a pinned commit of the project's Hugging Face repo, never a branch that can move
        QVERIFY2(QRegularExpression(QStringLiteral(
                     "^https://huggingface\\.co/happytunesai/onnxruntime-windows/resolve/[0-9a-f]{40}/"))
                     .match(baseUrl()).hasMatch(),
                 qPrintable(baseUrl()));
        QVERIFY(baseUrl().endsWith(version() + QLatin1Char('/')));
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
        QCOMPARE(verify(cpu, QStringLiteral(MIDIEDITOR_ORT_CPU_DIR)).english(), QString());
#endif
#ifdef MIDIEDITOR_ORT_GPU_DIR
        QCOMPARE(verify(gpu, QStringLiteral(MIDIEDITOR_ORT_GPU_DIR)).english(), QString());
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
