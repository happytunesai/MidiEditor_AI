#include "ChatGptAccountCard.h"

#include "../ai/AiProviderIds.h"
#include "../ai/ChatGptAuth.h"
#include "../ai/ChatGptCredentials.h"
#include "../ai/ModelListCache.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDialog>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QUrl>
#include <QVBoxLayout>

namespace {
const char *kWelcomeShownKey = "AI/chatgpt/welcome_shown";
const char *kAmber = "#b36b00";
const char *kRed = "#c62828";
const char *kGray = "gray";

QPushButton *makeButton(const QString &text, QWidget *parent)
{
    auto *b = new QPushButton(text, parent);
    // Inside the settings dialog Enter means OK; a sign-in or sign-out must
    // never be the button that Enter happens to press.
    b->setAutoDefault(false);
    b->setDefault(false);
    return b;
}

QLabel *makeLabel(QWidget *parent, bool small = false)
{
    auto *l = new QLabel(parent);
    l->setWordWrap(true);
    l->setTextFormat(Qt::PlainText);
    if (small)
        l->setStyleSheet(QStringLiteral("color: gray; font-size: 11px;"));
    return l;
}
} // namespace

ChatGptAccountCard::ChatGptAccountCard(QSettings *settings, QWidget *parent)
    : QFrame(parent), _settings(settings), _auth(ChatGptAuth::instance())
{
    setFrameShape(QFrame::StyledPanel);
    setFrameShadow(QFrame::Plain);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 8, 10, 8);
    root->setSpacing(4);

    _titleLabel = new QLabel(tr("<b>ChatGPT account</b>"), this);
    _titleLabel->setTextFormat(Qt::RichText);
    root->addWidget(_titleLabel);

    _descLabel = makeLabel(this);
    root->addWidget(_descLabel);

    _identityLabel = makeLabel(this);
    root->addWidget(_identityLabel);

    _planAccessLabel = makeLabel(this);
    root->addWidget(_planAccessLabel);

    _pausedLabel = makeLabel(this);
    _pausedLabel->setStyleSheet(QStringLiteral("color: %1;").arg(QLatin1String(kAmber)));
    root->addWidget(_pausedLabel);

    _modelsLabel = new QLabel(this);
    _modelsLabel->setWordWrap(true);
    _modelsLabel->setTextFormat(Qt::RichText);
    connect(_modelsLabel, &QLabel::linkActivated, this,
            [this](const QString &) { emit refreshModelsRequested(); });
    root->addWidget(_modelsLabel);

    _usageLabel = makeLabel(this);
    root->addWidget(_usageLabel);

    _usageNote = makeLabel(this, /*small*/ true);
    // No usage or limit data exists for apps; say what these numbers are, and
    // name the one limit OpenAI documents instead of estimating anything.
    _usageNote->setText(
        tr("Counted by MidiEditor AI on this computer only - not your plan's limit or "
           "what is left of it. On ChatGPT Plus, a five-hour limit is shared across all "
           "apps that use your plan."));
    root->addWidget(_usageNote);

    _manageLink = new QLabel(this);
    _manageLink->setTextFormat(Qt::RichText);
    _manageLink->setOpenExternalLinks(true);
    _manageLink->setText(QStringLiteral("<a href=\"%1\">%2</a>")
                             .arg(ChatGpt::manageUsageUrl(), tr("Manage usage")));
    _manageLink->setToolTip(tr("Opens your ChatGPT usage settings in the browser."));
    root->addWidget(_manageLink);

    _reopenLink = new QLabel(this);
    _reopenLink->setTextFormat(Qt::RichText);
    _reopenLink->setText(QStringLiteral("<a href=\"reopen\">%1</a>")
                             .arg(tr("Open the sign-in page again")));
    connect(_reopenLink, &QLabel::linkActivated, this, [this](const QString &) {
        // The user closed the browser tab: open the pending attempt's page
        // again. Its listener is still waiting, so nothing restarts.
        if (_auth)
            _auth->reopenSignInPage();
    });
    root->addWidget(_reopenLink);

    auto *buttons = new QHBoxLayout();
    buttons->setContentsMargins(0, 4, 0, 0);
    buttons->setSpacing(6);
    // Text label only, same size as the other buttons: OpenAI's guidelines ask
    // for comparable prominence, and the official mark needs approved assets.
    _continueButton = makeButton(tr("Continue with ChatGPT"), this);
    _cancelButton = makeButton(tr("Cancel"), this);
    _signInAgainButton = makeButton(tr("Sign in again"), this);
    _grantButton = makeButton(tr("Grant access"), this);
    _grantButton->setToolTip(tr("Sign in once more and allow MidiEditor AI to use your plan."));
    _tryPlanAgainButton = makeButton(tr("Try plan again"), this);
    _tryPlanAgainButton->setToolTip(
        tr("MidiPilot paused plan requests when the usage limit was reached.\n"
           "Resume them now - the next request tells whether usage is available again."));
    _useApiKeyButton = makeButton(tr("Use API key instead"), this);
    _useApiKeyButton->setToolTip(
        tr("Switch the OpenAI entry to your API key. Requests are then billed to your\n"
           "OpenAI API account. Takes effect when you press OK."));
    _anotherAccountButton = makeButton(tr("Use another account"), this);
    _signOutButton = makeButton(tr("Sign out"), this);
    for (QPushButton *b : {_continueButton, _cancelButton, _signInAgainButton, _grantButton,
                           _tryPlanAgainButton, _useApiKeyButton, _anotherAccountButton,
                           _signOutButton})
        buttons->addWidget(b);
    buttons->addStretch(1);
    root->addLayout(buttons);

    _memoryOnlyNote = makeLabel(this, /*small*/ true);
    // Where there is no protected token store, the sign-in lives in memory
    // only, and the user should know that before relying on it.
    if (!ChatGptAuth::keepsSignInAcrossRestarts()) {
        _memoryOnlyNote->setText(
            tr("On this system the sign-in is kept only in memory: you'll sign in again "
               "after restarting MidiEditor AI."));
    }
    root->addWidget(_memoryOnlyNote);

    _noteLabel = makeLabel(this);
    root->addWidget(_noteLabel);

    connect(_continueButton, &QPushButton::clicked, this,
            [this]() { startSignIn(false, false); });
    connect(_signInAgainButton, &QPushButton::clicked, this,
            [this]() { startSignIn(false, false); });
    connect(_grantButton, &QPushButton::clicked, this,
            [this]() { startSignIn(/*forceConsent*/ true, false); });
    connect(_anotherAccountButton, &QPushButton::clicked, this,
            [this]() { startSignIn(false, /*anotherAccount*/ true); });
    connect(_cancelButton, &QPushButton::clicked, this, [this]() {
        if (_auth)
            _auth->cancelSignIn();
        setNote(tr("Sign-in cancelled."), QLatin1String(kGray));
        refresh();
    });
    connect(_tryPlanAgainButton, &QPushButton::clicked, this, [this]() {
        if (!_auth)
            return;
        ChatGpt::CredentialProvider *cp = _auth.data();
        cp->setPlanPaused(false);
        setNote(tr("Plan requests resumed."), QLatin1String(kGray));
        refresh();
    });
    connect(_useApiKeyButton, &QPushButton::clicked, this,
            [this]() { emit useApiKeyRequested(); });
    connect(_signOutButton, &QPushButton::clicked, this,
            &ChatGptAccountCard::onSignOutClicked);

    if (_auth) {
        connect(_auth.data(), &ChatGptAuth::stateChanged, this, [this]() { refresh(); });
        connect(_auth.data(), &ChatGptAuth::usageChanged, this, [this]() { refresh(); });
        connect(_auth.data(), &ChatGptAuth::planEvent, this, [this]() { refresh(); });
        connect(_auth.data(), &ChatGptAuth::modelsRefreshed, this, [this]() { refresh(); });
        connect(_auth.data(), &ChatGptAuth::warning, this, [this](const QString &message) {
            if (!message.isEmpty())
                setNote(message, QLatin1String(kAmber));
        });
        connect(_auth.data(), &ChatGptAuth::signInFailed, this,
                [this](const QString &message) {
                    setNote(message.isEmpty() ? tr("Sign-in did not complete.") : message,
                            QLatin1String(kRed));
                    refresh();
                });
        connect(_auth.data(), &ChatGptAuth::signedIn, this, [this]() {
            setNote(QString(), QLatin1String(kGray));
            refresh();
            // No model fetch here: ChatGptAuth loads the plan's list itself
            // after a sign-in and announces it with modelsRefreshed().
            // Deferred: signedIn is emitted from inside ChatGptAuth's network
            // handling, and the welcome dialog runs a nested event loop that
            // must not re-enter it. The card is the context, so nothing runs
            // if the settings dialog closed in between.
            QMetaObject::invokeMethod(this, [this]() {
                showWelcomeIfFirstTime(window(), _settings);
            }, Qt::QueuedConnection);
        });
        connect(_auth.data(), &ChatGptAuth::signedOut, this, [this](bool revokeConfirmed) {
            setNote(revokeConfirmed
                        ? tr("Signed out.")
                        : tr("Signed out on this computer. To be sure, disconnect "
                             "MidiEditor AI in your ChatGPT settings."),
                    revokeConfirmed ? QLatin1String(kGray) : QLatin1String(kAmber));
            refresh();
        });
    }

    refresh();
}

QWidget *ChatGptAccountCard::primaryActionWidget() const
{
    for (QPushButton *b : {_continueButton, _signInAgainButton, _grantButton,
                           _tryPlanAgainButton, _cancelButton, _signOutButton}) {
        if (b && !b->isHidden() && b->isEnabled())
            return b;
    }
    return const_cast<ChatGptAccountCard *>(this);
}

QString ChatGptAccountCard::usageText(qint64 requests, qint64 tokens)
{
    // the plural form is chosen by an int; the figure itself is shown whole
    const auto formOf = [](qint64 n) { return int(qBound(qint64(0), n, qint64(INT_MAX))); };
    const QLocale shown;
    const QString req = tr("%1 request(s)", nullptr, formOf(requests)).arg(shown.toString(requests));
    const QString tok = tr("%1 token(s)", nullptr, formOf(tokens)).arg(shown.toString(tokens));
    return tr("%1, %2").arg(req, tok);
}

void ChatGptAccountCard::setNote(const QString &text, const QString &color)
{
    _noteLabel->setText(text);
    _noteLabel->setStyleSheet(QStringLiteral("color: %1;").arg(color));
    _noteLabel->setVisible(!text.isEmpty());
}

void ChatGptAccountCard::startSignIn(bool forceConsent, bool anotherAccount)
{
    if (!_auth)
        return;
    setNote(QString(), QLatin1String(kGray));
    _auth->signIn(forceConsent, anotherAccount);
    refresh();
}

void ChatGptAccountCard::onSignOutClicked()
{
    if (!_auth)
        return;
    if (QMessageBox::question(
            this, tr("Sign out of ChatGPT"),
            tr("Sign out of your ChatGPT account?\n\n"
               "MidiPilot stops using your ChatGPT plan, the sign-in is revoked and "
               "removed from this computer. Your OpenAI API key is not affected."),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No)
        != QMessageBox::Yes) {
        return;
    }
    setNote(tr("Signing out..."), QLatin1String(kGray));
    _signOutButton->setEnabled(false);
    _auth->signOut();
}

void ChatGptAccountCard::refresh()
{
    const QList<QWidget *> stateful{
        _identityLabel, _planAccessLabel, _pausedLabel, _modelsLabel, _usageLabel,
        _usageNote, _manageLink, _reopenLink, _continueButton, _cancelButton,
        _signInAgainButton, _grantButton, _tryPlanAgainButton, _useApiKeyButton,
        _anotherAccountButton, _signOutButton};
    for (QWidget *w : stateful)
        w->setVisible(false);
    _signOutButton->setEnabled(true);
    _memoryOnlyNote->setVisible(!_memoryOnlyNote->text().isEmpty());
    _noteLabel->setVisible(!_noteLabel->text().isEmpty());

    if (!_auth || !ChatGptAuth::platformSupported()) {
        _descLabel->setText(
            tr("Signing in with ChatGPT is not available on this system: it needs the "
               "system's signature check for OpenAI's sign-in, which this platform does "
               "not provide. Use an OpenAI API key instead."));
        _descLabel->setStyleSheet(QString());
        _useApiKeyButton->setVisible(true);
        _memoryOnlyNote->setVisible(false);
        return;
    }

    const ChatGptAuth::State state = _auth->state();
    const ChatGptAuth::Account acc = _auth->account();
    ChatGpt::CredentialProvider *cp = _auth.data();
    _descLabel->setStyleSheet(QString());

    switch (state) {
    case ChatGptAuth::State::SignedOut:
        _descLabel->setText(
            tr("Use your ChatGPT plan instead of an API key. Eligible usage counts toward "
               "your plan."));
        _continueButton->setVisible(true);
        return;

    case ChatGptAuth::State::SigningIn:
        _descLabel->setText(
            tr("Waiting for your browser... Finish signing in on the ChatGPT page, then "
               "return here."));
        _cancelButton->setVisible(true);
        _reopenLink->setVisible(true);
        return;

    case ChatGptAuth::State::ReauthRequired:
        _descLabel->setText(
            tr("Your ChatGPT sign-in has expired or was disconnected. Sign in again to "
               "keep using your plan, or use your OpenAI API key."));
        _descLabel->setStyleSheet(QStringLiteral("color: %1;").arg(QLatin1String(kAmber)));
        _signInAgainButton->setVisible(true);
        _useApiKeyButton->setVisible(true);
        return;

    case ChatGptAuth::State::NotEligible:
        _descLabel->setText(
            tr("This ChatGPT account or workspace can't use its plan in MidiEditor AI. "
               "Check your plan, or ask your workspace admin - or use your OpenAI API key "
               "instead."));
        _descLabel->setStyleSheet(QStringLiteral("color: %1;").arg(QLatin1String(kAmber)));
        _anotherAccountButton->setVisible(true);
        _useApiKeyButton->setVisible(true);
        _signOutButton->setVisible(true);
        return;

    case ChatGptAuth::State::SignedIn:
        break;
    }

    // --- signed in -------------------------------------------------------
    _descLabel->setText(tr("Signed in with ChatGPT. MidiPilot uses your ChatGPT plan."));

    // Identity only. The e-mail address counts only when OpenAI marks it as
    // verified - an unverified address would just be a claim.
    QString who = acc.name.trimmed();
    if (acc.emailVerified && !acc.email.trimmed().isEmpty())
        who = who.isEmpty() ? acc.email.trimmed()
                            : tr("%1 (%2)").arg(who, acc.email.trimmed());
    if (who.isEmpty())
        who = tr("Signed-in ChatGPT account");
    _identityLabel->setText(who);
    _identityLabel->setVisible(true);

    if (acc.planScope) {
        _planAccessLabel->setText(tr("Plan usage: granted"));
        _planAccessLabel->setStyleSheet(QString());
    } else {
        _planAccessLabel->setText(
            tr("Plan usage: not granted - MidiPilot can't use your plan until you allow it."));
        _planAccessLabel->setStyleSheet(QStringLiteral("color: %1;").arg(QLatin1String(kAmber)));
        _grantButton->setVisible(true);
    }
    _planAccessLabel->setVisible(true);

    if (cp->planPaused()) {
        _pausedLabel->setText(
            tr("The usage available to MidiEditor AI on your plan is used up for now. "
               "Manage usage in your ChatGPT settings, try the plan again later, or use "
               "your OpenAI API key."));
        _pausedLabel->setVisible(true);
        _tryPlanAgainButton->setVisible(true);
        _useApiKeyButton->setVisible(true);
    }

    // The model list comes from the plan (GET /v1/models), never from a
    // built-in list - only its size and age are summarised here.
    {
        const QString scope = AiProviderIds::chatGpt();
        const int count = ModelListCache::models(scope).size();
        const QDateTime ts = ModelListCache::lastFetched(scope);
        QString text;
        if (count <= 0 || !ts.isValid()) {
            text = tr("Models: not loaded yet - <a href=\"refresh\">Load from your plan</a>");
        } else {
            const qint64 days = ts.daysTo(QDateTime::currentDateTimeUtc());
            const QString rel = days <= 0 ? tr("today")
                                : days == 1 ? tr("yesterday")
                                            : tr("%n day(s) ago", nullptr, int(days));
            text = tr("Models: %1 from your ChatGPT plan, updated %2 - "
                      "<a href=\"refresh\">Refresh</a>")
                       .arg(count)
                       .arg(rel);
        }
        _modelsLabel->setText(text);
        _modelsLabel->setVisible(true);
    }

    const auto today = _auth->usageToday();
    const auto week = _auth->usageThisWeek();
    _usageLabel->setText(
        tr("Used by MidiEditor AI today: %1. This week: %2.")
            .arg(usageText(today.requests, today.inputTokens + today.outputTokens),
                 usageText(week.requests, week.inputTokens + week.outputTokens)));
    _usageLabel->setVisible(true);
    _usageNote->setVisible(true);
    _manageLink->setVisible(true);
    _anotherAccountButton->setVisible(true);
    _signOutButton->setVisible(true);
}

bool ChatGptAccountCard::showWelcomeIfFirstTime(QWidget *parent, QSettings *settings)
{
    if (!settings || settings->value(QLatin1String(kWelcomeShownKey), false).toBool())
        return false;
    // Set before showing: a crash or a second sign-in while the dialog is open
    // must not show it twice.
    settings->setValue(QLatin1String(kWelcomeShownKey), true);

    QDialog dlg(parent);
    dlg.setWindowTitle(tr("ChatGPT plan"));
    auto *lay = new QVBoxLayout(&dlg);
    // OpenAI's own wording from its sign-in guidelines, kept verbatim.
    auto *heading = new QLabel(
        QStringLiteral("<b>%1</b>").arg(tr("You're using your ChatGPT plan")), &dlg);
    heading->setTextFormat(Qt::RichText);
    lay->addWidget(heading);
    auto *body = new QLabel(tr("Eligible usage in this app uses your ChatGPT plan. "
                                        "Manage usage in your ChatGPT settings."),
                            &dlg);
    body->setWordWrap(true);
    lay->addWidget(body);
    auto *link = new QLabel(QStringLiteral("<a href=\"%1\">%2</a>")
                                .arg(ChatGpt::manageUsageUrl(), tr("Manage usage")),
                            &dlg);
    link->setTextFormat(Qt::RichText);
    link->setOpenExternalLinks(true);
    lay->addWidget(link);
    auto *row = new QHBoxLayout();
    row->addStretch(1);
    auto *ok = new QPushButton(tr("Got it"), &dlg);
    ok->setDefault(true);
    QObject::connect(ok, &QPushButton::clicked, &dlg, &QDialog::accept);
    row->addWidget(ok);
    lay->addLayout(row);
    dlg.setMinimumWidth(380);
    dlg.exec();
    return true;
}
