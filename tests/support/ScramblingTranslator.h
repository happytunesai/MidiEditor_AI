/*
 * MidiEditor AI - test support
 *
 * A translator for the tests of the display bridge (Phase 54): ROT13 on the
 * letters of every text of every context, placeholders (%1, %L1, %n, %Ln) and
 * digits unchanged - not one English word of a translated sentence survives.
 * A test installs it around the call it checks: english() must still be the
 * English sentence (the AI, tool results, files, logs), display() the
 * scrambled one (the widget), and every decision the same as without it.
 *
 * Header-only: a test includes it without a new source in tests/CMakeLists.txt.
 * Installed after the pseudo language (when that run is on), it is the one Qt
 * asks first.
 */

#ifndef MIDIEDITOR_TEST_SCRAMBLING_TRANSLATOR_H
#define MIDIEDITOR_TEST_SCRAMBLING_TRANSLATOR_H

#include <QCoreApplication>
#include <QString>
#include <QTranslator>

class ScramblingTranslator : public QTranslator {
public:
    QString translate(const char *, const char *source, const char *, int) const override {
        if (!source || !*source)
            return QString();
        return scramble(QString::fromUtf8(source));
    }
    bool isEmpty() const override { return false; }

    /** What translate() returns for \a in. */
    static QString scramble(const QString &in) {
        QString out;
        out.reserve(in.size());
        for (int i = 0; i < in.size(); ++i) {
            const QChar c = in.at(i);
            if (c == QLatin1Char('%') && i + 1 < in.size()) {
                out += c;
                int j = i + 1;
                // %n, %1..%99, %L1 and %Ln stay as they are
                if (in.at(j) == QLatin1Char('L'))
                    out += in.at(j++);
                if (j < in.size() && in.at(j) == QLatin1Char('n'))
                    out += in.at(j++);
                while (j < in.size() && in.at(j).isDigit())
                    out += in.at(j++);
                i = j - 1;
                continue;
            }
            const ushort u = c.unicode();
            if (u >= 'a' && u <= 'z')
                out += QChar(ushort('a' + (u - 'a' + 13) % 26));
            else if (u >= 'A' && u <= 'Z')
                out += QChar(ushort('A' + (u - 'A' + 13) % 26));
            else
                out += c;
        }
        return out;
    }
};

/** Installs a ScramblingTranslator for its lifetime. */
class ScopedScrambling {
public:
    ScopedScrambling() { _installed = QCoreApplication::installTranslator(&_translator); }
    ~ScopedScrambling() {
        if (_installed)
            QCoreApplication::removeTranslator(&_translator);
    }
    bool installed() const { return _installed; }

private:
    ScramblingTranslator _translator;
    bool _installed = false;
};

#endif // MIDIEDITOR_TEST_SCRAMBLING_TRANSLATOR_H
