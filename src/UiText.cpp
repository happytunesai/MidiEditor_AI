/*
 * MidiEditor AI
 *
 * UiText - see UiText.h.
 */

#include "UiText.h"

#include <QCoreApplication>
#include <QDebug>
#include <QList>
#include <QLocale>
#include <QMutex>
#include <QPointer>
#include <QSharedData>
#include <QTranslator>

struct UiTextValue {
    enum Type { String, Text, Integer, Unsigned, Real };
    Type type = String;
    QString string;
    UiText text;
    qlonglong integer = 0;
    qulonglong unsignedInteger = 0;
    double real = 0.0;
    char format = 'g';
    int precision = -1;
};

class UiTextData : public QSharedData {
public:
    QByteArray context;
    QByteArray source;
    QByteArray disambiguation;
    bool hasDisambiguation = false;
    QString verbatimText;
    bool verbatim = false;
    int count = -1;
    int maxLength = -1;
    UiErrorKind kind = UiErrorKind::None;
    int httpStatus = 0;
    QList<UiTextValue> values;
};

namespace {

// %n / %Ln -> the count (QCoreApplication::translate does the same for the
// translated text; english() does it here without any translator).
QString replaceCount(const QString &text, int n, const QLocale &locale) {
    if (n < 0) {
        return text;
    }
    QString out;
    out.reserve(text.size() + 8);
    const int len = int(text.size());
    for (int i = 0; i < len; ++i) {
        const QChar c = text.at(i);
        if (c == QLatin1Char('%') && i + 1 < len) {
            if (text.at(i + 1) == QLatin1Char('n')) {
                out += QString::number(n);
                ++i;
                continue;
            }
            if (text.at(i + 1) == QLatin1Char('L') && i + 2 < len
                && text.at(i + 2) == QLatin1Char('n')) {
                out += locale.toString(n);
                i += 2;
                continue;
            }
        }
        out += c;
    }
    return out;
}

} // namespace

QString uiErrorKindName(UiErrorKind kind) {
    switch (kind) {
    case UiErrorKind::None: return QStringLiteral("none");
    case UiErrorKind::Timeout: return QStringLiteral("timeout");
    case UiErrorKind::EmptyAnswer: return QStringLiteral("empty_answer");
    case UiErrorKind::Truncated: return QStringLiteral("truncated");
    case UiErrorKind::ToolCallCutOff: return QStringLiteral("tool_call_cut_off");
    case UiErrorKind::MalformedToolCall: return QStringLiteral("malformed_tool_call");
    case UiErrorKind::Network: return QStringLiteral("network");
    case UiErrorKind::HttpStatus: return QStringLiteral("http_status");
    case UiErrorKind::Quota: return QStringLiteral("quota");
    case UiErrorKind::RefusedAttachment: return QStringLiteral("refused_attachment");
    case UiErrorKind::PlanError: return QStringLiteral("plan_error");
    case UiErrorKind::Cancelled: return QStringLiteral("cancelled");
    case UiErrorKind::Other: return QStringLiteral("other");
    }
    return QStringLiteral("other");
}

UiText::UiText() = default;
UiText::UiText(const UiText &other) = default;
UiText::UiText(UiText &&other) noexcept = default;
UiText &UiText::operator=(const UiText &other) = default;
UiText &UiText::operator=(UiText &&other) noexcept = default;
UiText::~UiText() = default;

UiText UiText::translate(const char *context, const char *sourceText,
                         const char *disambiguation, int n) {
    UiText t;
    t.d = new UiTextData;
    t.d->context = QByteArray(context ? context : "");
    t.d->source = QByteArray(sourceText ? sourceText : "");
    if (disambiguation) {
        t.d->disambiguation = QByteArray(disambiguation);
        t.d->hasDisambiguation = true;
    }
    t.d->count = n;
    return t;
}

UiText UiText::verbatim(const QString &text) {
    UiText t;
    t.d = new UiTextData;
    t.d->verbatim = true;
    t.d->verbatimText = text;
    return t;
}

UiText UiText::withValue(const UiTextValue &value) const {
    UiText t(*this);
    if (!t.d) {
        // arg() on an empty message: nothing to substitute into.
        return t;
    }
    if (t.d->verbatim) {
        return t;
    }
    t.d->values.append(value);
    return t;
}

UiText UiText::arg(const QString &value) const {
    UiTextValue v;
    v.type = UiTextValue::String;
    v.string = value;
    return withValue(v);
}

UiText UiText::arg(const UiText &value) const {
    UiTextValue v;
    v.type = UiTextValue::Text;
    v.text = value;
    return withValue(v);
}

UiText UiText::arg(int value) const { return arg(qlonglong(value)); }
UiText UiText::arg(long value) const { return arg(qlonglong(value)); }
UiText UiText::arg(uint value) const { return arg(qulonglong(value)); }
UiText UiText::arg(ulong value) const { return arg(qulonglong(value)); }

UiText UiText::arg(qlonglong value) const {
    UiTextValue v;
    v.type = UiTextValue::Integer;
    v.integer = value;
    return withValue(v);
}

UiText UiText::arg(qulonglong value) const {
    UiTextValue v;
    v.type = UiTextValue::Unsigned;
    v.unsignedInteger = value;
    return withValue(v);
}

UiText UiText::arg(double value, char format, int precision) const {
    UiTextValue v;
    v.type = UiTextValue::Real;
    v.real = value;
    v.format = format;
    v.precision = precision;
    return withValue(v);
}

UiText UiText::withKind(UiErrorKind kind, int httpStatus) const {
    UiText t(*this);
    if (!t.d) {
        t.d = new UiTextData;
    }
    t.d->kind = kind;
    t.d->httpStatus = (kind == UiErrorKind::HttpStatus) ? httpStatus : 0;
    return t;
}

UiText UiText::left(int maxLength) const {
    UiText t(*this);
    if (!t.d) {
        return t;
    }
    t.d->maxLength = maxLength < 0 ? -1 : maxLength;
    return t;
}

QString UiText::render(bool forDisplay) const {
    if (!d) {
        return QString();
    }
    const auto capped = [this](const QString &text) {
        return (d->maxLength >= 0 && text.size() > d->maxLength) ? text.left(d->maxLength) : text;
    };
    if (d->verbatim) {
        return capped(d->verbatimText);
    }
    if (d->source.isEmpty()) {
        return QString();
    }

    const QLocale locale = forDisplay ? QLocale() : QLocale::c();
    const char *disambiguation = d->hasDisambiguation ? d->disambiguation.constData() : nullptr;
    QString templ;
    if (forDisplay) {
        templ = QCoreApplication::translate(d->context.constData(), d->source.constData(),
                                            disambiguation, d->count);
    } else {
        // English: the source, or for a text with a count the English
        // singular/plural form built into the executable - read directly, not
        // through the application, so an installed language never shows here.
        QString english;
        if (d->count >= 0) {
            english = EnglishPlurals::translator()->translate(
                d->context.constData(), d->source.constData(), disambiguation, d->count);
        }
        templ = replaceCount(english.isEmpty() ? QString::fromUtf8(d->source) : english,
                             d->count, locale);
    }
    if (d->values.isEmpty()) {
        return capped(templ);
    }

    // One pass over the template: every %N / %LN is replaced by value N, and
    // the inserted text is never scanned again.
    QString out;
    out.reserve(templ.size() + 32);
    const int len = int(templ.size());
    for (int i = 0; i < len; ++i) {
        const QChar c = templ.at(i);
        if (c != QLatin1Char('%') || i + 1 >= len) {
            out += c;
            continue;
        }
        int j = i + 1;
        bool localized = false;
        if (templ.at(j) == QLatin1Char('L')) {
            localized = true;
            ++j;
        }
        int number = 0;
        int digits = 0;
        while (j < len && digits < 2 && templ.at(j).isDigit()) {
            number = number * 10 + templ.at(j).digitValue();
            ++j;
            ++digits;
        }
        if (digits == 0 || number < 1 || number > d->values.size()) {
            out += c;
            continue;
        }
        const UiTextValue &v = d->values.at(number - 1);
        switch (v.type) {
        case UiTextValue::String:
            out += v.string;
            break;
        case UiTextValue::Text:
            out += v.text.render(forDisplay);
            break;
        case UiTextValue::Integer:
            out += localized ? locale.toString(v.integer) : QString::number(v.integer);
            break;
        case UiTextValue::Unsigned:
            out += localized ? locale.toString(v.unsignedInteger)
                             : QString::number(v.unsignedInteger);
            break;
        case UiTextValue::Real:
            out += localized ? locale.toString(v.real, v.format, v.precision)
                             : QString::number(v.real, v.format, v.precision);
            break;
        }
        i = j - 1;
    }
    return capped(out);
}

QString UiText::english() const {
    return render(false);
}

QString UiText::display() const {
    return render(true);
}

bool UiText::isEmpty() const {
    if (!d) {
        return true;
    }
    return d->verbatim ? d->verbatimText.isEmpty() : d->source.isEmpty();
}

UiErrorKind UiText::kind() const {
    return d ? d->kind : UiErrorKind::None;
}

int UiText::httpStatus() const {
    return d ? d->httpStatus : 0;
}

int UiText::count() const {
    return d ? d->count : -1;
}

bool UiText::isVerbatim() const {
    return d && d->verbatim;
}

QString UiText::context() const {
    return (d && !d->verbatim) ? QString::fromUtf8(d->context) : QString();
}

QString UiText::sourceText() const {
    if (!d) {
        return QString();
    }
    return d->verbatim ? d->verbatimText : QString::fromUtf8(d->source);
}

bool UiText::operator==(const UiText &other) const {
    return kind() == other.kind() && httpStatus() == other.httpStatus()
           && english() == other.english();
}

QDebug operator<<(QDebug debug, const UiText &text) {
    QDebugStateSaver saver(debug);
    debug.noquote() << text.english();
    return debug;
}

namespace {
void registerUiTextMetaType() {
    qRegisterMetaType<UiText>("UiText");
}
} // namespace
Q_COREAPP_STARTUP_FUNCTION(registerUiTextMetaType)

namespace EnglishPlurals {

QString resourcePath() {
    return QStringLiteral(":/i18n/english_plurals.qm");
}

QTranslator *translator() {
    // Made on first use and never deleted: english() may run on any thread
    // and during shutdown. QTranslator::translate() only reads.
    static QTranslator *const s_translator = []() {
        auto *t = new QTranslator;
        // Empty delimiters and suffix: exactly this file. A failed load leaves
        // the translator empty (available() is false).
        const bool loaded = t->load(resourcePath(), QString(), QStringLiteral(""), QStringLiteral(""));
        Q_UNUSED(loaded);
        return t;
    }();
    return s_translator;
}

bool available() {
    return !translator()->isEmpty();
}

bool install(QCoreApplication *app) {
    static QMutex s_mutex;
    static QPointer<QCoreApplication> s_installedIn;
    if (!app || !available()) {
        return false;
    }
    QMutexLocker lock(&s_mutex);
    if (s_installedIn == app) {
        return true;
    }
    if (!QCoreApplication::installTranslator(translator())) {
        return false;
    }
    s_installedIn = app;
    return true;
}

} // namespace EnglishPlurals
