/*
 * test_native_models
 *
 * Experimental MidiCreator (playground): the model list of the native
 * generator, its pure part - no network, no downloads.
 *
 *  1. checkFolder(): both ONNX files needed, tokenizer v2 only (config.json).
 *  2. parseRepoInfo(): what the Hugging Face Hub API says about a repo -
 *     compatible (both ONNX files), size, config, license (card or tag), gated.
 *  3. parseSearch() / isRepoId() / entryForRepo(): search results and repo ids.
 *  4. Names: "<name> (native)", "<folder> (native, own)", numbering, the first
 *     version's single name; the starting list is consistent.
 */

#include <QtTest/QtTest>
#include <QFile>
#include <QJsonDocument>
#include <QObject>
#include <QTemporaryDir>

#include "../src/generator/NativeModels.h"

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
};

QTEST_GUILESS_MAIN(TestNativeModels)
#include "test_native_models.moc"
