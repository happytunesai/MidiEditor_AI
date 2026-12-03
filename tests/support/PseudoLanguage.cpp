/*
 * MidiEditor AI - test support
 *
 * The pseudo-language guard - see PseudoLanguage.h.
 */

#include "PseudoLanguage.h"

#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QPointer>
#include <QTextStream>
#include <QTranslator>

#include <cstdio>
#include <cstdlib>

namespace {

const QChar kOpen(0x27E6);   // MATHEMATICAL LEFT WHITE SQUARE BRACKET
const QChar kClose(0x27E7);  // MATHEMATICAL RIGHT WHITE SQUARE BRACKET

QChar accented(QChar c) {
    switch (c.unicode()) {
    case 'a': return QChar(0x00E0);
    case 'e': return QChar(0x00E9);
    case 'i': return QChar(0x00EE);
    case 'o': return QChar(0x00F6);
    case 'u': return QChar(0x00FC);
    case 'y': return QChar(0x00FD);
    case 'A': return QChar(0x00C5);
    case 'E': return QChar(0x00C9);
    case 'I': return QChar(0x00CE);
    case 'O': return QChar(0x00D6);
    case 'U': return QChar(0x00DC);
    case 'Y': return QChar(0x00DD);
    default: return c;
    }
}

// The English plural forms built into the executable (the resource of the
// CMake target MidiEditorEnglishPlurals, linked into every test): installed
// into every test application below any other translator, as the editor does,
// so a text with %n reads "1 note" / "2 notes" and not "2 note(s)".
QTranslator *englishPlurals() {
    static QTranslator *const s_plurals = []() {
        auto *t = new QTranslator;
        const bool loaded = t->load(QStringLiteral(":/i18n/english_plurals.qm"), QString(),
                                    QStringLiteral(""), QStringLiteral(""));
        Q_UNUSED(loaded); // empty when the resource is missing
        return t;
    }();
    return s_plurals;
}

class PseudoTranslator : public QTranslator {
public:
    using QTranslator::QTranslator;

    QString translate(const char *context, const char *sourceText,
                      const char *disambiguation, int n) const override {
        if (!sourceText || !*sourceText) {
            return QString();
        }
        // A text with a count: the English form for this count, altered -
        // as a real language would bring forms of its own.
        if (n >= 0) {
            const QString form = englishPlurals()->translate(context, sourceText, disambiguation, n);
            if (!form.isEmpty()) {
                return TestPseudoLanguage::alter(form);
            }
        }
        return TestPseudoLanguage::alter(QString::fromUtf8(sourceText));
    }

    bool isEmpty() const override { return false; }
};

QPointer<QCoreApplication> s_pluralsInstalledIn;

void installEnglishPlurals() {
    QCoreApplication *app = QCoreApplication::instance();
    if (!app || s_pluralsInstalledIn == app || englishPlurals()->isEmpty()) {
        return;
    }
    if (QCoreApplication::installTranslator(englishPlurals())) {
        s_pluralsInstalledIn = app;
    }
}

QPointer<QTranslator> s_translator;
bool s_installedOnce = false;
bool s_excluded = false;   // on the exclusion list: never installed, also not by resume()

QString executableName() {
    return QFileInfo(QCoreApplication::applicationFilePath()).completeBaseName();
}

// The reason this executable is on the exclusion list, or an empty string.
QString exclusionReason() {
#ifdef MIDIEDITOR_PSEUDO_EXCLUSIONS
    QFile file(QString::fromUtf8(MIDIEDITOR_PSEUDO_EXCLUSIONS));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    const QString self = executableName();
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#'))) {
            continue;
        }
        const int sep = int(line.indexOf(QLatin1Char('|')));
        const QString name = (sep < 0 ? line : line.left(sep)).trimmed();
        if (name.compare(self, Qt::CaseInsensitive) == 0) {
            const QString reason = sep < 0 ? QString() : line.mid(sep + 1).trimmed();
            return reason.isEmpty() ? QStringLiteral("(no reason given)") : reason;
        }
    }
#endif
    return QString();
}

void installNow() {
    QCoreApplication *app = QCoreApplication::instance();
    if (!app || s_translator || s_excluded) {
        return;
    }
    if (!s_installedOnce) {
        s_installedOnce = true;
        const QString reason = exclusionReason();
        if (!reason.isEmpty()) {
            s_excluded = true;
            std::fprintf(stderr, "[pseudo language] NOT applied to %s: %s\n",
                         qPrintable(executableName()), reason.toUtf8().constData());
            std::fflush(stderr);
            return;
        }
        std::fprintf(stderr, "[pseudo language] installed in %s\n",
                     qPrintable(executableName()));
        std::fflush(stderr);
    }
    auto *translator = new PseudoTranslator(app);
    if (QCoreApplication::installTranslator(translator)) {
        s_translator = translator;
    } else {
        delete translator;
    }
}

void installAtStartUp() {
    installEnglishPlurals();
    if (TestPseudoLanguage::requested()) {
        installNow();
    }
}

#ifdef MIDIEDITOR_TEST_NO_APP
// The executable never makes an application object of its own, and without
// one Qt translates nothing. In the pseudo mode the helper makes one before
// main() runs and destroys it after main() returns.
struct ApplessApplication {
    QCoreApplication *app = nullptr;
    ApplessApplication() {
        if (!TestPseudoLanguage::requested() || QCoreApplication::instance()) {
            return;
        }
        static int argc = 1;
        static char arg0[] = "test";
        static char *argv[] = {arg0, nullptr};
        app = new QCoreApplication(argc, argv);
        installEnglishPlurals();
        installNow();
    }
    ~ApplessApplication() {
        delete app;
    }
};
#endif

} // namespace

Q_COREAPP_STARTUP_FUNCTION(installAtStartUp)

#ifdef MIDIEDITOR_TEST_NO_APP
static ApplessApplication s_applessApplication;
#endif

namespace TestPseudoLanguage {

const char *environmentVariable() {
    return "MIDIEDITOR_TEST_PSEUDO_LANGUAGE";
}

bool requested() {
    return qEnvironmentVariableIntValue(environmentVariable()) == 1;
}

bool active() {
    return !s_translator.isNull();
}

void suspend() {
    if (s_translator) {
        QCoreApplication::removeTranslator(s_translator);
        delete s_translator.data();
    }
}

void resume() {
    if (requested() && s_installedOnce) {
        installNow();
    }
}

QString alter(const QString &source) {
    QString out;
    out.reserve(source.size() + 2);
    out += kOpen;
    const int len = int(source.size());
    for (int i = 0; i < len; ++i) {
        const QChar c = source.at(i);
        // Placeholders: %1..%99, %L1, %n, %Ln stay as they are.
        if (c == QLatin1Char('%') && i + 1 < len) {
            int j = i + 1;
            if (source.at(j) == QLatin1Char('L') && j + 1 < len) {
                ++j;
            }
            if (source.at(j) == QLatin1Char('n') || source.at(j).isDigit()) {
                while (j + 1 < len && source.at(j).isDigit() && source.at(j + 1).isDigit()) {
                    ++j;
                }
                out += source.mid(i, j - i + 1);
                i = j;
                continue;
            }
        }
        // HTML tags and entities stay as they are.
        if (c == QLatin1Char('<')) {
            const int end = int(source.indexOf(QLatin1Char('>'), i));
            if (end > i) {
                out += source.mid(i, end - i + 1);
                i = end;
                continue;
            }
        }
        if (c == QLatin1Char('&')) {
            const int end = int(source.indexOf(QLatin1Char(';'), i));
            if (end > i && end - i <= 8) {
                bool entity = true;
                for (int k = i + 1; k < end; ++k) {
                    if (!source.at(k).isLetterOrNumber() && source.at(k) != QLatin1Char('#')) {
                        entity = false;
                        break;
                    }
                }
                if (entity) {
                    out += source.mid(i, end - i + 1);
                    i = end;
                    continue;
                }
            }
        }
        out += accented(c);
    }
    out += kClose;
    return out;
}

} // namespace TestPseudoLanguage
