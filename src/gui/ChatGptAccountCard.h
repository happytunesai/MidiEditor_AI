#ifndef CHATGPTACCOUNTCARD_H
#define CHATGPTACCOUNTCARD_H

#include <QFrame>
#include <QPointer>
#include <QString>

class QLabel;
class QPushButton;
class QSettings;
class ChatGptAuth;

/**
 * \class ChatGptAccountCard
 *
 * \brief The ChatGPT account in the MidiPilot AI settings ("ChatGPT plan" mode
 *        of the OpenAI entry).
 *
 * Shows only what really exists for an app using the plan: the account name,
 * the e-mail address when it is verified, whether plan usage was granted, the
 * model list loaded from the plan, this app's OWN request and token counts
 * (counted locally, never presented as a plan limit) and the documented
 * "Manage usage" link. OpenAI offers apps no usage, limit or plan-type data,
 * so nothing like that is shown or estimated.
 *
 * Card actions take effect immediately - signing in or out is not part of the
 * staged settings that OK commits, the same as the MCP server toggle. Tokens
 * are never shown, logged or copied here; the card only talks to ChatGptAuth.
 */
class ChatGptAccountCard : public QFrame {
    Q_OBJECT
public:
    explicit ChatGptAccountCard(QSettings *settings, QWidget *parent = nullptr);

    /** The button the user most likely wants next in the current state
     *  ("Continue with ChatGPT", "Sign in again", ...). Used to put the focus
     *  on the card when another part of the app sends the user here. */
    QWidget *primaryActionWidget() const;

    /** First successful sign-in only (AI/chatgpt/welcome_shown): OpenAI's
     *  welcome text "You're using your ChatGPT plan". Returns true when it was
     *  shown now. Public and static so any place that completes a sign-in can
     *  call it; the flag makes repeated calls harmless. */
    static bool showWelcomeIfFirstTime(QWidget *parent, QSettings *settings);

    /** "N requests, M tokens" - this app's local counts. Pure, for tests. */
    static QString usageText(qint64 requests, qint64 tokens);

public slots:
    /** Re-read the account state and repaint every line. */
    void refresh();

signals:
    /** The user asked to (re)load the plan's model list. The settings page
     *  owns the fetch; after a sign-in ChatGptAuth loads it by itself. */
    void refreshModelsRequested();
    /** The user picked the explicit API-key alternative (plan limit reached,
     *  account not eligible, sign-in expired). Never done silently. */
    void useApiKeyRequested();

private:
    void startSignIn(bool forceConsent, bool anotherAccount);
    void onSignOutClicked();
    void setNote(const QString &text, const QString &color);

    QSettings *_settings = nullptr;
    QPointer<ChatGptAuth> _auth;

    QLabel *_titleLabel = nullptr;
    QLabel *_descLabel = nullptr;
    QLabel *_identityLabel = nullptr;
    QLabel *_planAccessLabel = nullptr;
    QLabel *_pausedLabel = nullptr;
    QLabel *_modelsLabel = nullptr;
    QLabel *_usageLabel = nullptr;
    QLabel *_usageNote = nullptr;
    QLabel *_manageLink = nullptr;
    QLabel *_reopenLink = nullptr;
    QLabel *_memoryOnlyNote = nullptr;
    QLabel *_noteLabel = nullptr;   ///< last outcome (sign-in failed, signed out)

    QPushButton *_continueButton = nullptr;
    QPushButton *_cancelButton = nullptr;
    QPushButton *_signInAgainButton = nullptr;
    QPushButton *_grantButton = nullptr;
    QPushButton *_tryPlanAgainButton = nullptr;
    QPushButton *_useApiKeyButton = nullptr;
    QPushButton *_anotherAccountButton = nullptr;
    QPushButton *_signOutButton = nullptr;
};

#endif // CHATGPTACCOUNTCARD_H
