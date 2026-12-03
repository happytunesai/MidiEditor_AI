/*
 * MidiEditor AI
 *
 * UiText - a message with two renderings (Phase 54, the display bridge).
 *
 * The rules of the bridge:
 *
 *   1. The mechanics know English and codes only. Logic, files, settings, the
 *      wire, logs and everything the AI reads use english(); only the widget
 *      that puts the text on the screen calls display().
 *   2. A text is translated in the last step before the screen. A shown text
 *      (display(), tr(), a widget's text, a combo box's currentText()) never
 *      travels back into logic, a file, a setting, the wire or a prompt.
 *      Lists keep their identifier in item data; errors carry a UiErrorKind.
 *   3. Decisions are made on codes (kind(), httpStatus(), enums of the
 *      producer), never on the wording - a missing or wrong translation can
 *      then only change what is displayed.
 *
 * How to make one:
 *
 *   UiText::translate("Context", "Could not open %1.").arg(fileName)
 *   UiText::translate("Context", "%n file(s) written.", nullptr, count)
 *   UiText::translate("Context", "Timed out.").withKind(UiErrorKind::Timeout)
 *   UiText::verbatim(providerMessage)     // external text without a template
 *
 * translate() has the signature of QCoreApplication::translate(), so lupdate
 * puts the template into the catalog under that context; the context is the
 * class name the text belonged to before, so existing translations stay
 * valid. Nothing is translated when the message is made.
 *
 * Values: arg() stores a value for the next %1..%99 (strictly by number: the
 * first arg() is %1, the second %2). Plain strings are inserted unchanged -
 * a "%1" inside a file name is never touched, because all placeholders are
 * replaced in one pass. A UiText as a value is rendered in the same language
 * as its parent. Numbers: %1 is plain, %L1 is locale-formatted (display():
 * QLocale(); english(): the C locale). %n / %Ln is the count given to
 * translate().
 *
 * Plurals: a text with a count is ONE template with %n - "%n note(s)" with
 * translate(context, source, nullptr, count) - never a choice between two
 * texts. english() takes the English singular or plural form ("1 note",
 * "2 notes") from the forms built into the executable (EnglishPlurals below),
 * whatever language is installed; display() asks the installed languages,
 * which fall back to the same English forms.
 *
 * There is no conversion to QString on purpose: every use site has to choose
 * english() or display(), and the compiler finds the sites that have not.
 *
 * The type is a cheap, implicitly shared value; it can be copied across
 * threads and sent through queued signals (registered as a metatype).
 * display() may be called on any thread.
 */

#ifndef UITEXT_H_
#define UITEXT_H_

#include <QMetaType>
#include <QSharedDataPointer>
#include <QString>

class QCoreApplication;
class QDebug;
class QTranslator;

/**
 * The kind of an error message (D2 of the REV-I18N map): what code decides
 * on instead of the wording. None for a message that is not an error.
 * HttpStatus carries the status number in UiText::httpStatus().
 */
enum class UiErrorKind : quint8 {
    None = 0,
    Timeout,           ///< nothing came back in time
    EmptyAnswer,       ///< an answer without content
    Truncated,         ///< cut off at the token limit (max tokens)
    ToolCallCutOff,    ///< a tool call that was cut off or cannot be parsed
    MalformedToolCall, ///< the API rejected a tool call of the model as malformed
    Network,           ///< connection or transport failure
    HttpStatus,        ///< an HTTP error status (see UiText::httpStatus())
    Quota,             ///< quota, rate or usage limit reached
    RefusedAttachment, ///< the provider refused an attachment
    PlanError,         ///< a plan/subscription account error
    Cancelled,         ///< cancelled by the user or by the program
    Other,             ///< an error of no particular kind
};

/** A stable ASCII identifier of \a kind ("timeout", "http_status", ...) for
 *  logs, tests and machine-readable results. Never shown as a sentence. */
QString uiErrorKindName(UiErrorKind kind);

class UiTextData;
struct UiTextValue;

class UiText {
public:
    /** An empty message: isEmpty(), both renderings empty. */
    UiText();
    UiText(const UiText &other);
    UiText(UiText &&other) noexcept;
    UiText &operator=(const UiText &other);
    UiText &operator=(UiText &&other) noexcept;
    ~UiText();

    /** A message from an English template that lupdate extracts. The
     *  arguments are those of QCoreApplication::translate(); \a n >= 0 is the
     *  count for %n and selects the plural form. The strings are copied. */
    static UiText translate(const char *context, const char *sourceText,
                            const char *disambiguation = nullptr, int n = -1);

    /** A text that is already final and has no template - e.g. a provider's
     *  own error message or a name. english() and display() both return it
     *  unchanged; arg() has no effect on it. */
    static UiText verbatim(const QString &text);

    /** Value for the next placeholder: a plain string (inserted unchanged). */
    UiText arg(const QString &value) const;
    /** Value for the next placeholder: a message, rendered in the parent's
     *  language. */
    UiText arg(const UiText &value) const;
    UiText arg(int value) const;
    UiText arg(uint value) const;
    UiText arg(long value) const;
    UiText arg(ulong value) const;
    UiText arg(qlonglong value) const;
    UiText arg(qulonglong value) const;
    /** \a format and \a precision as in QString::number(double, char, int). */
    UiText arg(double value, char format = 'g', int precision = -1) const;

    /** A copy with the error kind (and, for HttpStatus, the status). */
    UiText withKind(UiErrorKind kind, int httpStatus = 0) const;

    /** A copy whose renderings are cut to at most \a maxLength characters -
     *  english() and display() each on its own, after the values are in (the
     *  length cap of a status line that quotes an error). A negative value
     *  removes the cap. */
    UiText left(int maxLength) const;

    /** The English sentence, independent of any installed translator: for
     *  the AI, files, logs, the wire, comparisons in tests. */
    QString english() const;

    /** The sentence in the interface language at the moment of the call
     *  (QCoreApplication::translate), English where no translation exists.
     *  For widgets only. */
    QString display() const;

    /** True for a message without a template or text. */
    bool isEmpty() const;

    UiErrorKind kind() const;
    /** The HTTP status for UiErrorKind::HttpStatus, else 0. */
    int httpStatus() const;
    /** The count given to translate(), or -1. */
    int count() const;
    /** True for a message made with verbatim(). */
    bool isVerbatim() const;
    /** The translation context ("" for verbatim and empty messages). */
    QString context() const;
    /** The English template as written in the source (the verbatim text for
     *  verbatim messages). */
    QString sourceText() const;

    /** Equal when the English renderings, the kinds and the HTTP statuses are
     *  equal - what a test or a de-duplication should compare. */
    bool operator==(const UiText &other) const;
    bool operator!=(const UiText &other) const { return !(*this == other); }

private:
    QString render(bool forDisplay) const;
    UiText withValue(const UiTextValue &value) const;

    QSharedDataPointer<UiTextData> d;
};

/** Writes english() - log lines stay English. */
QDebug operator<<(QDebug debug, const UiText &text);

/**
 * The English plural forms built into the executable (Phase 54).
 *
 * A source text with %n is written once ("%n note(s)"); its English singular
 * and plural ("%n note" / "%n notes") are in translations/english_plurals.ts,
 * compiled by the build and embedded as the Qt resource resourcePath() (CMake
 * target MidiEditorEnglishPlurals, linked by the editor and by every test).
 *
 *   - UiText::english() reads the forms from translator() directly, never
 *     through QCoreApplication, so it is English whatever language is in use.
 *   - install() puts the same translator into the application below every
 *     translator installed later: English users read "1 note" / "2 notes",
 *     and a language without the text falls back to correct English.
 *
 * Without the resource (a build without Qt's lrelease) the forms are missing:
 * translator() is then empty and texts read as their source.
 */
namespace EnglishPlurals {

/** ":/i18n/english_plurals.qm" */
QString resourcePath();

/** The translator with the English forms (loaded once, never deleted, safe
 *  to read from any thread). Never null; empty when the resource is missing. */
QTranslator *translator();

/** True when the forms are built in and loaded. */
bool available();

/** Installs translator() into \a app once (later calls do nothing). Call it
 *  before installing a language, so the language is asked first. */
bool install(QCoreApplication *app);

} // namespace EnglishPlurals

Q_DECLARE_METATYPE(UiText)

#endif // UITEXT_H_
