#include "MidiPilotWidget.h"
#ifdef MIDIEDITOR_GENERATOR_ENABLED
#include "../generator/CreatorTools.h"
#include "../generator/GeneratorService.h"
#include "../generator/GeneratorTools.h"
#endif

#include "../AppPaths.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>
#include <QScrollArea>
#include <QScrollBar>
#include <QSplitter>
#include <QPainter>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextEdit>
#include <QFrame>
#include <QTime>
#include <QTimer>
#include <QPointer>
#include <QSharedPointer>
#include <QSet>
#include <QSettings>
#include <QKeyEvent>
#include <QComboBox>
#include <QApplication>
#include <QRandomGenerator>
#include <QCheckBox>
#include <QMessageBox>
#include <QMenu>
#include <QDialog>
#include <QLineEdit>
#include <QScreen>
#include <QDateTime>
#include <QClipboard>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QInputDialog>
#include <QBuffer>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QImage>
#include <QImageReader>
#include <QLocale>
#include <QMimeData>
#include <QPixmap>
#include <QToolButton>
#include <QUrl>
#include <QDesktopServices>
#include <QStandardItemModel>

#include <cmath>
#include <algorithm>
#include <functional>

#include "MainWindow.h"
#include "Appearance.h"
#include "../ai/AiClient.h"
#include "../ai/AgentRunner.h"
#include "../ai/EditorContext.h"
#include "../ai/EventKindFilter.h"
#include "../ai/ToolDefinitions.h"
#include "../ai/MidiEventSerializer.h"
#include "../ai/ConversationStore.h"
#include "../ai/ModelFavorites.h"
#include "../ai/ModelListCache.h"
#include "../ai/ModelListFetcher.h"
#include "../ai/PromptProfileStore.h"
#include "../ai/TaskInstructions.h"
#include "../ai/ProviderProfileStore.h"
#include "../ai/AiProviderIds.h"
#include "../ai/ChatGptAuth.h"
#include "../ai/ChatGptCredentials.h"
#include "../ai/HuggingFace.h"
#include "MidiPilotAuthHelpers.h"
#include "ChatGptAccountCard.h"
#include "PromptProfilesDialog.h"
#include "../tool/Selection.h"
#include "../tool/NewNoteTool.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiChannel.h"
#ifdef MIDIEDITOR_COLLAB_ENABLED
#include "../collab/CollabService.h"
#include "../collab/MidiDiff.h"
#include "../collab/MidiSnapshot.h"
#include "../collab/PrBundle.h"
#include "collab/PrReviewDialog.h"
#endif
#include "../midi/MidiTrack.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../protocol/Protocol.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/ControlChangeEvent.h"

// Build a concise musical summary of created events so the model
// can compose coherent follow-up tracks (key, register, rhythm).
namespace {
// Switching documents keeps the API log (it used to be emptied): a song build opens
// its tab in the middle of the work, and the plan request that led to it must still
// be there when something about the plan is looked into. Past this size the log is
// moved aside as one older file, so it cannot grow without bound either.
constexpr qint64 kApiLogMaxBytes = 8 * 1024 * 1024;

void rotateApiLogBySize() {
    const QString path = AppPaths::dataFilePath(QStringLiteral("midipilot_api.log"));
    const QFileInfo info(path);
    if (!info.exists() || info.size() <= kApiLogMaxBytes) {
        return;
    }
    const QString older = path + QStringLiteral(".1");
    QFile::remove(older);
    if (!QFile::rename(path, older)) {
        // held open elsewhere: it cannot be moved, and emptying it is what kept it small before
        AiClient::clearLog();
    }
}

// Qt::UserRole holds the PROVIDER ID on every footer provider-combo entry,
// including the stored-profile entries (which carry "custom"). The profile
// name lives here instead, so it can never leak into AI/provider or a request.
constexpr int kProviderProfileRole = Qt::UserRole + 1;

// Default endpoints of the built-in providers. Switching provider in the footer
// writes one of these into AI/api_base_url, so a base URL equal to one of them
// is NOT something the user configured - see hasAdHocCustomEndpoint().
const QMap<QString, QString> &builtInBaseUrls() {
    static const QMap<QString, QString> urls = {
        {QStringLiteral("openai"),     QStringLiteral("https://api.openai.com/v1")},
        // Plan requests ignore the configured base URL (ChatGpt::apiBaseUrl()); the
        // entry keeps AI/api_base_url on OpenAI's own endpoint so nothing reads a
        // stale custom URL as "configured" while the plan is active.
        {QStringLiteral("chatgpt"),    ChatGpt::apiBaseUrl()},
        {QStringLiteral("openrouter"), QStringLiteral("https://openrouter.ai/api/v1")},
        {QStringLiteral("gemini"),     QStringLiteral("https://generativelanguage.googleapis.com/v1beta/openai")},
        {QStringLiteral("anthropic"),  QStringLiteral("https://api.anthropic.com/v1")},
        {HuggingFace::providerId(),    HuggingFace::apiBaseUrl()},
        {QStringLiteral("ollama"),     QStringLiteral("http://localhost:11434/v1")},
    };
    return urls;
}
// Label of a FIXED provider entry. One place, so the entry the listing builds
// and the one the selection fallback inserts (\ref
// MidiPilotWidget::syncProviderComboSelection) can never read differently for
// the same provider id.
QString fixedProviderLabel(const QString &providerId) {
    // One "OpenAI" entry for both auth modes; the footer's auth combo tells them apart.
    if (providerId == QLatin1String("openai"))     return QStringLiteral("OpenAI");
    if (AiProviderIds::isChatGpt(providerId))      return QStringLiteral("OpenAI");
    if (providerId == QLatin1String("openrouter")) return QStringLiteral("OpenRouter");
    if (providerId == QLatin1String("gemini"))     return QStringLiteral("Gemini");
    if (providerId == QLatin1String("anthropic"))  return QStringLiteral("Claude");
    if (HuggingFace::isProvider(providerId))       return HuggingFace::displayName();
    // Shown only (the id is in the item data); the words of the settings page.
    if (providerId == QLatin1String("ollama"))
        return QCoreApplication::translate("AiSettingsWidget", "Ollama (local)");
    if (providerId == QLatin1String("custom"))
        return QCoreApplication::translate("AiSettingsWidget", "Custom");
    return providerId;
}
// Endpoint URLs differing only in a trailing slash are the same endpoint. The
// comparison itself lives in ProviderProfileStore (sameUrl /
// shouldOfferAdHocCustomEntry), so the store and this footer cannot disagree
// about which stored profile a live URL is.
} // namespace

static QJsonObject buildMusicalSummary(const QList<MidiEvent *> &events) {
    QJsonObject summary;
    int noteCount = 0, ccCount = 0, progChange = -1;
    int minNote = 128, maxNote = -1;
    int minTick = INT_MAX, maxTick = 0;
    int minDur = INT_MAX, maxDur = 0;
    QSet<int> pitchClasses;

    for (MidiEvent *ev : events) {
        int t = ev->midiTime();
        if (t < minTick) minTick = t;
        if (t > maxTick) maxTick = t;

        if (auto *on = dynamic_cast<NoteOnEvent *>(ev)) {
            noteCount++;
            int n = on->note();
            if (n < minNote) minNote = n;
            if (n > maxNote) maxNote = n;
            pitchClasses.insert(n % 12);
            if (OffEvent *off = on->offEvent()) {
                int dur = off->midiTime() - t;
                if (dur > 0) {
                    if (dur < minDur) minDur = dur;
                    if (dur > maxDur) maxDur = dur;
                }
            }
        } else if (dynamic_cast<ControlChangeEvent *>(ev)) {
            ccCount++;
        } else if (auto *pc = dynamic_cast<ProgChangeEvent *>(ev)) {
            progChange = pc->program();
        }
    }

    static const char *noteNames[] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
    auto noteName = [](int midi) -> QString {
        return QString("%1%2").arg(noteNames[midi % 12]).arg(midi / 12 - 1);
    };

    summary["noteCount"] = noteCount;
    if (noteCount > 0) {
        summary["noteRange"] = noteName(minNote) + "-" + noteName(maxNote);
        summary["tickRange"] = QString("%1-%2").arg(minTick).arg(maxTick);
        QList<int> pcList(pitchClasses.begin(), pitchClasses.end());
        std::sort(pcList.begin(), pcList.end());
        QJsonArray pcArr;
        for (int pc : pcList) pcArr.append(QString(noteNames[pc]));
        summary["pitchClasses"] = pcArr;
        if (maxDur > 0)
            summary["durationRange"] = QString("%1-%2 ticks").arg(minDur).arg(maxDur);
    }
    if (ccCount > 0) summary["ccCount"] = ccCount;
    if (progChange >= 0) summary["gmProgram"] = progChange;

    return summary;
}

// ============================================================
// Splitter with a grip mark on its handle (chat / Agent Steps divider)
// ============================================================
// A bare QSplitterHandle is an unmarked strip; three dots in the middle tell
// the eye that the divider can be dragged (owner request 2026-09-07).
class GripSplitterHandle : public QSplitterHandle {
public:
    using QSplitterHandle::QSplitterHandle;

protected:
    void paintEvent(QPaintEvent *event) override {
        QSplitterHandle::paintEvent(event);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(Appearance::shouldUseDarkMode() ? "#8C8C8C" : "#767676"));
        const QPointF centre(width() / 2.0, height() / 2.0);
        const qreal radius = 1.5;
        const qreal gap = 6.0;
        for (int i = -1; i <= 1; ++i) {
            const QPointF dot = orientation() == Qt::Vertical
                ? QPointF(centre.x() + i * gap, centre.y())
                : QPointF(centre.x(), centre.y() + i * gap);
            p.drawEllipse(dot, radius, radius);
        }
    }
};

class GripSplitter : public QSplitter {
public:
    using QSplitter::QSplitter;

protected:
    QSplitterHandle *createHandle() override {
        return new GripSplitterHandle(orientation(), this);
    }
};

// ============================================================
// Collapsible Agent Steps Widget (displayed in chat area)
// ============================================================
class AgentStepsWidget : public QWidget {
public:
    AgentStepsWidget(QWidget *parent = nullptr) : QWidget(parent) {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(8, 6, 8, 6);
        layout->setSpacing(0);

        bool dark = Appearance::shouldUseDarkMode();

        // Header with collapse/expand toggle
        _headerBtn = new QPushButton(this);
        _headerBtn->setFlat(true);
        _headerBtn->setCursor(Qt::PointingHandCursor);
        _headerBtn->setStyleSheet(
            QString("text-align: left; font-weight: bold; font-size: 12px; "
                    "padding: 4px 2px; color: %1;")
                .arg(dark ? "#BBB" : "#555"));
        connect(_headerBtn, &QPushButton::clicked, this, [this]() {
            _collapsed = !_collapsed;
            _stepsScroll->setVisible(!_collapsed);
            updateHeader();
            notifyContentChanged(); // the pane shrinks to the header / grows back
        });
        layout->addWidget(_headerBtn);

        // Steps container inside a scroll area. While the run is live this
        // widget sits in the steps pane of MidiPilotWidget's chat splitter,
        // OUTSIDE the chat scroll: a long agent run (90+ steps) would
        // otherwise demand more height than the window has and shove the
        // input bar - and half the editor - off screen. The pane's height is
        // decided by MidiPilotWidget::syncStepsPanelHeight() (content height
        // up to a cap the user can drag); long runs scroll in here, and
        // markActive() keeps the running step in view. Once the card moves
        // into the chat history it caps itself (setHistoryMode()).
        _stepsContainer = new QWidget;
        _stepsLayout = new QVBoxLayout(_stepsContainer);
        _stepsLayout->setContentsMargins(4, 2, 0, 4);
        _stepsLayout->setSpacing(1);
        // Trailing stretch: the pane can be dragged taller than the list, and
        // widgetResizable makes the container fill the viewport - without the
        // stretch the layout spread the extra height between the step rows
        // ("Ziehharmonika", owner 2026-09-07). Steps are inserted before it.
        _stepsLayout->addStretch(1);

        _stepsScroll = new QScrollArea(this);
        _stepsScroll->setWidgetResizable(true);
        _stepsScroll->setFrameShape(QFrame::NoFrame);
        _stepsScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        // Shrink to the content while it is small; the pane / history cap
        // bounds it when it is not.
        _stepsScroll->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
        // Keep the card's rounded background visible through the scroll area.
        _stepsScroll->setStyleSheet(
            "QScrollArea { background: transparent; }");
        _stepsScroll->viewport()->setAutoFillBackground(false);
        _stepsContainer->setAutoFillBackground(false);
        _stepsScroll->setWidget(_stepsContainer);
        layout->addWidget(_stepsScroll);

        setStyleSheet(
            QString("AgentStepsWidget { background-color: %1; "
                    "border-radius: 8px; margin-right: 40px; }")
                .arg(dark ? "#2A2A2A" : "#F5F5F0"));

        updateHeader();
    }

    void addStep(int step, const QString &label) {
        if (_stepLabels.contains(step)) return;  // Already planned
        bool dark = Appearance::shouldUseDarkMode();
        QLabel *lbl = new QLabel(
            QString("\xE2\x8F\xB3 %1").arg(label), _stepsContainer);  // ⏳
        // The label text comes from the model (tool names, track names): a
        // name that looks like markup must show as written.
        lbl->setTextFormat(Qt::PlainText);
        lbl->setStyleSheet(
            QString("color: %1; font-size: 11px; padding: 1px 2px;")
                .arg(dark ? "#CC9944" : "#CC7700"));
        _stepsLayout->insertWidget(_stepsLayout->count() - 1, lbl); // before the stretch
        _stepLabels[step] = lbl;
        _stepNames[step] = label;
        _totalSteps++;
        updateHeader();
        notifyContentChanged();
    }

    /** Height the card wants: header plus, unless collapsed, the full step
     *  list. The steps pane grows to this up to its cap. */
    int preferredHeight() const {
        return headerHeight()
             + (_collapsed ? 0 : _stepsContainer->sizeHint().height() + 2);
    }

    /** Header row plus the card's own top/bottom margins. */
    int headerHeight() const {
        return _headerBtn->sizeHint().height() + 12;
    }

    bool collapsed() const { return _collapsed; }

    /** The card leaves the live pane for the chat history: bound the list
     *  height again so a 90-step run does not stretch the history. */
    void setHistoryMode() {
        _stepsScroll->setMaximumHeight(kHistoryMaxHeight);
        contentChanged = nullptr;
    }

    /** Called after every change of the card's content height (steps added,
     *  collapsed / expanded). No Q_OBJECT in this file-local class, so the
     *  owner wires a callback instead of a signal. */
    std::function<void()> contentChanged;

    static constexpr int kHistoryMaxHeight = 220;

    void planSteps(int firstStep, const QStringList &labels) {
        for (int i = 0; i < labels.size(); ++i) {
            addStep(firstStep + i, labels[i]);
        }
    }

    // v2.4.0 cross-tab: a step planned before a switch_document in the same
    // tool batch was labeled for the OLD document; the label the runner sends
    // when the step starts wins, so the panel names the document the step
    // really ran in (review R231-16). markActive() re-renders the text.
    void relabelStep(int step, const QString &label) {
        if (!_stepLabels.contains(step) || _stepNames.value(step) == label) return;
        _stepNames[step] = label;
        _stepLabels[step]->setText(QString("\xE2\x8F\xB3 %1").arg(label));  // ⏳
    }

    void markActive(int step) {
        if (!_stepLabels.contains(step)) return;
        bool dark = Appearance::shouldUseDarkMode();
        QLabel *label = _stepLabels[step];
        QString name = _stepNames[step];
        label->setText(QString("\xF0\x9F\x94\x84 %1").arg(name));  // 🔄
        label->setStyleSheet(
            QString("color: %1; font-weight: bold; font-size: 11px; padding: 1px 2px;")
                .arg(dark ? "#55AAFF" : "#0066CC"));
        // The running step can sit below the fold - follow it. But a step
        // planned a moment ago has no geometry until the layout has run, and
        // ensureWidgetVisible() on such a label scrolled to (0,0), i.e. the
        // TOP: every new step threw the list back to step 1 (owner report
        // 2026-09-07). Let the pane resize and the layout settle first, then
        // scroll on the next event-loop pass.
        notifyContentChanged();
        QPointer<QLabel> target(label);
        QTimer::singleShot(0, this, [this, target]() {
            if (target) {
                _stepsScroll->ensureWidgetVisible(target, 0, 12);
            }
        });
    }

    void completeStep(int step, bool success, bool recoverable = false,
                      bool awaitsUser = false) {
        if (!_stepLabels.contains(step)) return;
        bool dark = Appearance::shouldUseDarkMode();
        QLabel *label = _stepLabels[step];
        QString name = _stepNames[step];
        if (awaitsUser) {
            // save_document asked "overwrite or copy?" and wrote nothing: a
            // green check read as "saved" right above the agent's question.
            label->setText(QString::fromUtf8("\xE2\x9D\x93 ")  // ❓
                           + QCoreApplication::translate("MidiPilotWidget", "%1 - waiting for your answer", "agent step").arg(name));
            label->setStyleSheet(
                QString("color: %1; font-size: 11px; padding: 1px 2px;")
                    .arg(dark ? "#CC9944" : "#CC7700"));
        } else if (success) {
            label->setText(QString("\xE2\x9C\x85 %1").arg(name));  // ✅
            label->setStyleSheet(
                QString("color: %1; font-size: 11px; padding: 1px 2px;")
                    .arg(dark ? "#66CC77" : "#2D8C3C"));
        } else if (recoverable) {
            label->setText(QString::fromUtf8("\xE2\x9A\xA0 ")  // ⚠
                           + QCoreApplication::translate("MidiPilotWidget", "%1 - retrying", "agent step").arg(name));
            label->setStyleSheet(
                QString("color: %1; font-size: 11px; padding: 1px 2px;")
                    .arg(dark ? "#CC9944" : "#CC7700"));
        } else {
            label->setText(QString::fromUtf8("\xE2\x9D\x8C ")  // ❌
                           + QCoreApplication::translate("MidiPilotWidget", "%1 - failed", "agent step").arg(name));
            label->setStyleSheet(
                QString("color: %1; font-size: 11px; padding: 1px 2px;")
                    .arg(dark ? "#FF6666" : "#CC3333"));
        }
        _completedSteps++;
        updateHeader();
    }

    void setFinished(bool success) {
        _finished = true;
        _finishSuccess = success;
        updateHeader();
    }

private:
    void notifyContentChanged() {
        if (contentChanged) {
            contentChanged();
        }
    }

    void updateHeader() {
        QString arrow = _collapsed
            ? QString("\xE2\x96\xB6")    // ▶
            : QString("\xE2\x96\xBC");   // ▼
        QString status;
        if (_finished) {
            status = _finishSuccess
                ? QString("\xE2\x9C\x85")   // ✅
                : QString("\xE2\x9A\xA0");  // ⚠
        }
        if (_totalSteps == 0) {
            _headerBtn->setText(arrow + QLatin1Char(' ') + QCoreApplication::translate("MidiPilotWidget", "Agent Steps"));
        } else {
            //: header of the Agent Steps pane: %1 steps done of %2
            _headerBtn->setText(QStringLiteral("%1 %2 ").arg(arrow, status)
                                + QCoreApplication::translate("MidiPilotWidget", "Steps (%1/%2)").arg(_completedSteps).arg(_totalSteps));
        }
    }

    QPushButton *_headerBtn;
    QWidget *_stepsContainer;
    QScrollArea *_stepsScroll;
    QVBoxLayout *_stepsLayout;
    QMap<int, QLabel*> _stepLabels;
    QMap<int, QString> _stepNames;
    int _totalSteps = 0;
    int _completedSteps = 0;
    bool _collapsed = false;
    bool _finished = false;
    bool _finishSuccess = false;
};

MidiPilotWidget::MidiPilotWidget(MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent), _mainWindow(mainWindow), _file(nullptr),
      _isAgentRunning(false), _agentStepsWidget(nullptr),
      _agentDockArea(nullptr), _streamBubble(nullptr),
      _streamIsJson(false),
      _simpleRetryCount(0), _simpleMaxRetries(3),
      _thoughtLabel(nullptr), _thoughtCursorTimer(nullptr),
      _thoughtCursorOn(true), _thoughtCursorFrame(0),
      _turnStartMs(0), _turnStreamed(false) {

    _client = new AiClient(this);
    _agentRunner = new AgentRunner(_client, this);
    _profileStore = new PromptProfileStore(this);

    _saveTimer = new QTimer(this);
    _saveTimer->setSingleShot(true);
    _saveTimer->setInterval(2000);
    connect(_saveTimer, &QTimer::timeout, this, &MidiPilotWidget::doSaveConversation);

    setupUi();

    connect(_client, &AiClient::responseReceived, this, &MidiPilotWidget::onResponseReceived);
    connect(_client, &AiClient::errorOccurred, this, &MidiPilotWidget::onErrorOccurred);
    connect(_client, &AiClient::retrying, this, [this](const UiText &msg) {
        addChatBubble("system", msg.display());
    });
    connect(_client, &AiClient::streamDelta, this, &MidiPilotWidget::onStreamDelta);
    connect(_client, &AiClient::streamFinished, this, &MidiPilotWidget::onStreamFinished);
    // ChatGPT plan: limit / eligibility / sign-in events of THIS panel's client.
    // Song Builder and the settings probe run their own clients - their events
    // update the indicator through ChatGptAuth below, but never put a banner here.
    connect(_client, &AiClient::planEvent, this, &MidiPilotWidget::onPlanEvent);

    if (ChatGptAuth *auth = ChatGptAuth::instance()) {
        // Signing out wipes the tokens at once: a request still running on the
        // plan is stopped here first, so it cannot surface as a confusing error.
        connect(auth, &ChatGptAuth::aboutToSignOut, this, [this]() {
            if (!_client || !AiProviderIds::isChatGpt(_client->provider()))
                return;
            const bool running = _isAgentRunning || _simpleRetryPending || _client->isBusy()
                                 || (_agentRunner && _agentRunner->isRunning());
            if (!running)
                return;
            abortActiveRequest();
            addChatBubble(QStringLiteral("system"),
                          tr("The running request was stopped because you signed out of ChatGPT."));
        });
        // Card actions in Settings (sign in, sign out, grant access) take effect
        // immediately, without an OK - follow them here. The connection itself is
        // unchanged, so during a run only the indicator moves; the setup prompt
        // follows when the run ends.
        connect(auth, &ChatGptAuth::stateChanged, this, [this]() {
            updateBillingIndicator();
            syncOpenAiAuthCombo();
            if (!_client)
                return;
            if (MidiPilotAuth::shouldDeferConnectionReload(
                    _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
                    _simpleRetryPending)) {
                _pendingConnectionReload = true;
                return;
            }
            setupSetupPrompt();
        });
        connect(auth, &ChatGptAuth::planEvent, this, [this]() { updateBillingIndicator(); });
        // OpenAI's one-time welcome after the first sign-in. The account card shows
        // it while Settings is open; a sign-in finished in the browser after
        // Settings was closed lands here. Queued, so the modal does not run inside
        // ChatGptAuth's signal; the helper sets its flag first, so a second call
        // from the card is a no-op.
        connect(auth, &ChatGptAuth::signedIn, this, [this]() {
            QTimer::singleShot(0, this, [this]() {
                auto settingsPtr = AppPaths::settings();
                ChatGptAccountCard::showWelcomeIfFirstTime(window(), settingsPtr.get());
            });
        });
        connect(auth, &ChatGptAuth::modelsRefreshed, this, &MidiPilotWidget::onPlanModelsRefreshed);
    }

    // Agent-mode live text streaming. Reuses _streamBubble — most agent
    // round-trips return tool_calls only (no text), so in practice the
    // bubble only fills up during the final summarising round. The bubble
    // is removed in onAgentFinished / onAgentError before the proper final
    // assistant bubble is rendered.
    connect(_client, &AiClient::streamAssistantTextDelta, this,
            [this](const QString &text) {
        if (!_isAgentRunning) return;
        if (!_streamBubble) {
            bool dark = Appearance::shouldUseDarkMode();
            _streamBubble = new QLabel(_chatContainer);
            _streamBubble->setWordWrap(true);
            // Render assistant streaming as Markdown so **bold**, *italics*,
            // `code`, fenced blocks and bullet lists appear formatted instead
            // of as raw asterisks. QLabel re-parses on every setText() call so
            // incremental streaming updates render correctly.
            _streamBubble->setTextFormat(Qt::MarkdownText);
            _streamBubble->setStyleSheet(
                QString("background-color: %1; color: %2; padding: 10px 14px; "
                        "border-radius: 12px; font-size: 13px; margin-right: 40px;")
                    .arg(dark ? "#2A2A2A" : "#F5F5F0",
                         dark ? "#DDD" : "#333"));
            _chatLayout->addWidget(_streamBubble);
        }
        _streamBubble->setText(_streamBubble->text() + text);
        _turnStreamed = true;
        QTimer::singleShot(10, this, [this]() {
            _chatScroll->verticalScrollBar()->setValue(
                _chatScroll->verticalScrollBar()->maximum());
        });
    });

    // Live "thought" / reasoning streaming. Rendered as gray italic text
    // inline in the chat (NOT a speech bubble) with a rotating spinner
    // ("thinking" animation) while new chunks keep arriving. Persists in
    // chat history after the agent finishes — only the pointer is reset
    // on the next user send so the next request gets a fresh label.
    _thoughtCursorTimer = new QTimer(this);
    _thoughtCursorTimer->setInterval(120); // ~8 fps for smooth rotation
    _thoughtCursorFrame = 0;
    connect(_thoughtCursorTimer, &QTimer::timeout, this, [this]() {
        if (!_thoughtLabel) return;
        // Braille spinner: smoother than ASCII | / - \ and renders well in Qt.
        static const QStringList kFrames = {
            QStringLiteral("⠋"), QStringLiteral("⠙"), QStringLiteral("⠹"), QStringLiteral("⠸"),
            QStringLiteral("⠼"), QStringLiteral("⠴"), QStringLiteral("⠦"), QStringLiteral("⠧"),
            QStringLiteral("⠇"), QStringLiteral("⠏")
        };
        _thoughtCursorFrame = (_thoughtCursorFrame + 1) % kFrames.size();
        _thoughtLabel->setText(_thoughtBaseText
                               + QStringLiteral(" ")
                               + kFrames.at(_thoughtCursorFrame));
    });

    connect(_client, &AiClient::streamReasoningDelta, this,
            [this](const QString &text) {
        if (text.isEmpty()) return;
        if (!_thoughtLabel) {
            bool dark = Appearance::shouldUseDarkMode();
            _thoughtLabel = new QLabel(_chatContainer);
            _thoughtLabel->setWordWrap(true);
            // Render reasoning text as Markdown so the model's section
            // headers like **Planning chord measures** do not leak as raw
            // asterisks. The trailing braille spinner glyph is harmless to
            // the Markdown parser.
            _thoughtLabel->setTextFormat(Qt::MarkdownText);
            // Dark mode used to be #888 on near-black which was barely
            // readable. Bump to #C8C8C8 text + #707070 border for a clear
            // "secondary text" contrast that still reads as italic/quiet.
            _thoughtLabel->setStyleSheet(
                QString("background: transparent; color: %1; "
                        "font-style: italic; font-size: 12px; "
                        "padding: 4px 8px; margin: 2px 40px 2px 8px; "
                        "border-left: 2px solid %2;")
                    .arg(dark ? "#C8C8C8" : "#666",
                         dark ? "#707070" : "#CCC"));
            _thoughtBaseText = QStringLiteral("💭 ");
            _chatLayout->addWidget(_thoughtLabel);
            _thoughtCursorOn = true;
            _thoughtCursorFrame = 0;
            _thoughtCursorTimer->start();
        }
        _thoughtBaseText += text;
        _turnReasoning += text;
        _turnStreamed = true;
        _thoughtCursorOn = true;
        _thoughtLabel->setText(_thoughtBaseText + QStringLiteral(" ⠋"));
        QTimer::singleShot(10, this, [this]() {
            _chatScroll->verticalScrollBar()->setValue(
                _chatScroll->verticalScrollBar()->maximum());
        });
    });
    connect(_agentRunner, &AgentRunner::stepsPlanned, this, &MidiPilotWidget::onAgentStepsPlanned);
    connect(_agentRunner, &AgentRunner::stepStarted, this, &MidiPilotWidget::onAgentStepStarted);
    connect(_agentRunner, &AgentRunner::stepCompleted, this, &MidiPilotWidget::onAgentStepCompleted);
    connect(_agentRunner, &AgentRunner::finished, this, &MidiPilotWidget::onAgentFinished);
    connect(_agentRunner, &AgentRunner::errorOccurred, this, &MidiPilotWidget::onAgentError);
    connect(_agentRunner, &AgentRunner::stepLimitReached, this, &MidiPilotWidget::onAgentStepLimitReached);
    connect(_agentRunner, &AgentRunner::agentRetrying, this,
            [this](int attempt, int maxAttempts, const AiError &reason) {
        // Surface self-healing retries to the user as a system bubble so
        // the chat doesn't look frozen while the agent recovers.
        QString shortReason = reason.message.display();
        if (shortReason.length() > 160) shortReason = shortReason.left(157) + QStringLiteral("...");
        //: %1 = attempt, %2 = most attempts, %3 = the error
        addChatBubble(QStringLiteral("system"),
                      QString::fromUtf8("\u26A0 ")
                          + tr("Agent self-healing retry %1/%2: %3")
                                .arg(QString::number(attempt), QString::number(maxAttempts), shortReason));
        setStatus(tr("Retrying (%1/%2)...").arg(attempt).arg(maxAttempts), "busy");
    });
    connect(_agentRunner, &AgentRunner::tokenUsageUpdated, this, [this](int pt, int ct, int /*tt*/) {
        _lastPromptTokens = pt;
        _lastCompletionTokens = ct;
        _totalPromptTokens += pt;
        _totalCompletionTokens += ct;
        updateTokenLabel();
    });
}

// Phase 52: data a paste or drop carries as attachments - local files, or a
// picture WITHOUT text. Text wins over a picture: Word and browsers put a
// rendered bitmap of copied text on the clipboard too, and pasting a
// paragraph must still paste the paragraph.
static bool mimeCarriesAttachments(const QMimeData *mime) {
    if (!mime)
        return false;
    if (mime->hasUrls()) {
        for (const QUrl &url : mime->urls()) {
            if (url.isLocalFile())
                return true;
        }
    }
    return mime->hasImage() && mime->text().trimmed().isEmpty();
}

// Helper: QTextEdit that sends on Enter, newline on Shift+Enter
class ChatInputEdit : public QTextEdit {
public:
    ChatInputEdit(QWidget *parent = nullptr) : QTextEdit(parent) {}
    std::function<void()> onSend;
    /// Phase 52: pasted or dropped files / pictures become attachments.
    std::function<bool(const QMimeData *)> onAttachMime;
    /// Phase 52: the paperclip follows the field's enabled state.
    std::function<void(bool)> onEnabledChanged;
protected:
    void keyPressEvent(QKeyEvent *e) override {
        if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
            if (e->modifiers() & Qt::ShiftModifier) {
                QTextEdit::keyPressEvent(e);
            } else {
                e->accept();
                if (onSend) onSend();
            }
        } else {
            QTextEdit::keyPressEvent(e);
        }
    }
    bool canInsertFromMimeData(const QMimeData *source) const override {
        if (onAttachMime && mimeCarriesAttachments(source))
            return true;
        return QTextEdit::canInsertFromMimeData(source);
    }
    void insertFromMimeData(const QMimeData *source) override {
        if (onAttachMime && mimeCarriesAttachments(source) && onAttachMime(source))
            return;
        QTextEdit::insertFromMimeData(source);
    }
    void changeEvent(QEvent *e) override {
        QTextEdit::changeEvent(e);
        if (e->type() == QEvent::EnabledChange && onEnabledChanged)
            onEnabledChanged(isEnabled());
    }
};

// Phase 56: the task list. Its last entry opens a dialog, and a task changes
// every later request - so neither the wheel nor an arrow key steps through it:
// the keys open the list, where Enter chooses.
class TaskCombo : public QComboBox {
public:
    using QComboBox::QComboBox;
protected:
    void wheelEvent(QWheelEvent *e) override { e->ignore(); }
    void keyPressEvent(QKeyEvent *e) override {
        switch (e->key()) {
        case Qt::Key_Up:
        case Qt::Key_Down:
        case Qt::Key_PageUp:
        case Qt::Key_PageDown:
        case Qt::Key_Home:
        case Qt::Key_End:
            showPopup();
            return;
        default:
            break;
        }
        if (!e->text().trimmed().isEmpty() && e->text().at(0).isPrint()) {
            e->ignore(); // the search by letters would choose at once
            return;
        }
        QComboBox::keyPressEvent(e);
    }
};

void MidiPilotWidget::setupUi() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(6, 6, 6, 6);
    mainLayout->setSpacing(4);

    // === Context Bar (top, compact) ===
    _contextLabel = new QLabel(tr("No file loaded"), this);
    _contextLabel->setStyleSheet("font-size: 11px; color: gray; padding: 2px 4px;");
    _contextLabel->setWordWrap(true);
    mainLayout->addWidget(_contextLabel);

    // === Chat Area + anchored "Agent Steps" pane, in a vertical splitter ===
    // The AgentStepsWidget lives in the lower splitter pane instead of inside
    // _chatLayout so it stays pinned at the bottom of the chat area while the
    // thoughts/messages scroll above it - and, as a splitter child, its height
    // can be dragged (owner request 2026-09-07). syncStepsPanelHeight() grows
    // the pane with the content up to the dragged / remembered cap, which is
    // what the old fixed 220 px maximum did without the drag.
    _chatSplitter = new GripSplitter(Qt::Vertical, this);
    _chatSplitter->setChildrenCollapsible(false);
    _chatSplitter->setHandleWidth(7); // room for the grip dots

    _chatScroll = new QScrollArea(_chatSplitter);
    _chatScroll->setWidgetResizable(true);
    _chatScroll->setFrameShape(QFrame::NoFrame);

    _chatContainer = new QWidget(_chatScroll);
    _chatLayout = new QVBoxLayout(_chatContainer);
    _chatLayout->setContentsMargins(4, 4, 4, 4);
    _chatLayout->setSpacing(8);
    _chatLayout->addStretch();

    _chatScroll->setWidget(_chatContainer);
    _chatSplitter->addWidget(_chatScroll);

    _agentDockArea = new QWidget(_chatSplitter);
    QVBoxLayout *dockLayout = new QVBoxLayout(_agentDockArea);
    dockLayout->setContentsMargins(4, 0, 4, 0);
    dockLayout->setSpacing(0);
    _agentDockArea->setVisible(false);
    _chatSplitter->addWidget(_agentDockArea);
    _chatSplitter->setStretchFactor(0, 1);
    _chatSplitter->setStretchFactor(1, 0);
    mainLayout->addWidget(_chatSplitter, 1);

    _stepsPanelCap = qMax(60, AppPaths::settings()
                              ->value(QStringLiteral("MidiPilot/agent_steps_height"), 220).toInt());
    connect(_chatSplitter, &QSplitter::splitterMoved, this, [this](int, int) {
        // Dragged by hand: that height is the new cap, kept across runs and
        // sessions. Only while the pane is up - a hidden pane reports 0.
        if (!_agentDockArea || !_agentDockArea->isVisible() || !_chatSplitter) {
            return;
        }
        const int h = _chatSplitter->sizes().value(1);
        if (h > 0) {
            _stepsPanelCap = h;
            AppPaths::settings()->setValue(QStringLiteral("MidiPilot/agent_steps_height"), h);
        }
    });

    // === Setup Prompt (shown when no API key, replaces the chat area) ===
    // Takes _chatScroll's place in mainLayout via the same stretch=1, so the
    // welcome panel occupies the vertical area that chat would have — input
    // frame and status bar stay pinned at the bottom of the panel instead
    // of floating in the middle. Inner stretches centre the title/desc/
    // button within the available height.
    _setupWidget = new QWidget(this);
    QVBoxLayout *setupLayout = new QVBoxLayout(_setupWidget);
    setupLayout->setContentsMargins(12, 12, 12, 12);
    setupLayout->setSpacing(8);
    setupLayout->addStretch(1);

    QLabel *setupTitle = new QLabel(tr("Welcome to MidiPilot"), _setupWidget);
    setupTitle->setStyleSheet("font-size: 14px; font-weight: bold;");
    setupTitle->setAlignment(Qt::AlignCenter);
    setupLayout->addWidget(setupTitle);

    // The text follows the connection (setupSetupPrompt): the ChatGPT plan needs a
    // sign-in, not a key.
    QLabel *setupDesc = new QLabel(
        tr("Enter your API key in Settings to get started.\n"
           "MidiPilot can analyze, transform, and generate MIDI events."),
        _setupWidget);
    setupDesc->setWordWrap(true);
    setupDesc->setAlignment(Qt::AlignCenter);
    setupDesc->setStyleSheet("color: gray;");
    setupLayout->addWidget(setupDesc);
    _setupDescLabel = setupDesc;

    QPushButton *openSettings = new QPushButton(tr("Open Settings"), _setupWidget);
    openSettings->setMinimumWidth(150);  // a translated text may need more
    connect(openSettings, &QPushButton::clicked, this, [this]() {
        // On the plan, land on the account card - that is what is missing.
        if (_client && AiProviderIds::isChatGpt(_client->provider()))
            openSettingsForOpenAiAuth(true);
        else
            onSettingsClicked();
    });
    setupLayout->addWidget(openSettings, 0, Qt::AlignCenter);

    setupLayout->addStretch(1);

    mainLayout->addWidget(_setupWidget, 1);

    // === Input Area (multi-line, with buttons) ===
    QFrame *inputFrame = new QFrame(this);
    inputFrame->setFrameShape(QFrame::StyledPanel);
    QVBoxLayout *inputOuterLayout = new QVBoxLayout(inputFrame);
    inputOuterLayout->setContentsMargins(4, 4, 4, 4);
    inputOuterLayout->setSpacing(4);

    // Phase 52: attachment chips above the input - one chip per file, in a
    // row that scrolls sideways in a narrow panel. Hidden while empty.
    _attachmentBar = new QWidget(inputFrame);
    QHBoxLayout *attachmentBarLayout = new QHBoxLayout(_attachmentBar);
    attachmentBarLayout->setContentsMargins(0, 0, 0, 0);
    attachmentBarLayout->setSpacing(6);
    QScrollArea *chipScroll = new QScrollArea(_attachmentBar);
    chipScroll->setFrameShape(QFrame::NoFrame);
    chipScroll->setWidgetResizable(true);
    chipScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    chipScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    chipScroll->setFixedHeight(40);
    QWidget *chipHost = new QWidget(chipScroll);
    _attachmentChips = new QHBoxLayout(chipHost);
    _attachmentChips->setContentsMargins(0, 0, 0, 0);
    _attachmentChips->setSpacing(4);
    _attachmentChips->addStretch();
    chipScroll->setWidget(chipHost);
    attachmentBarLayout->addWidget(chipScroll, 1);
    _attachmentInfo = new QLabel(_attachmentBar);
    _attachmentInfo->setStyleSheet("font-size: 10px; color: #888;");
    attachmentBarLayout->addWidget(_attachmentInfo);
    _attachmentBar->setVisible(false);
    inputOuterLayout->addWidget(_attachmentBar);

    ChatInputEdit *inputEdit = new ChatInputEdit(this);
    inputEdit->setPlaceholderText(tr("Ask MidiPilot... (Enter to send, Shift+Enter for newline)"));
    inputEdit->setMinimumHeight(60);
    inputEdit->setMaximumHeight(120);
    inputEdit->setAcceptRichText(false);
    inputEdit->setTabChangesFocus(true);
    // Phase 52: Ctrl+V of a screenshot or of copied files, and drops onto
    // the field, become attachments; plain text pastes as before.
    inputEdit->onAttachMime = [this](const QMimeData *mime) { return attachFromMimeData(mime); };
    inputEdit->onEnabledChanged = [this](bool enabled) {
        if (_attachButton)
            _attachButton->setEnabled(enabled);
    };
    _inputField = inputEdit;
    inputOuterLayout->addWidget(_inputField);

    // Buttons row inside input frame
    QHBoxLayout *inputBtnLayout = new QHBoxLayout();
    inputBtnLayout->setContentsMargins(0, 0, 0, 0);
    inputBtnLayout->setSpacing(4);

    // Phase 52: attach files - images, PDFs, text and other files.
    _attachButton = new QPushButton(this);
    _attachButton->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/attach.png"));
    _attachButton->setIconSize(QSize(18, 18));
    _attachButton->setFixedSize(28, 28);
    _attachButton->setToolTip(tr("Attach files - pictures, PDFs, text files and more\n"
                                 "(you can also drop them on the panel or paste a screenshot)"));
    _attachButton->setFlat(true);
    connect(_attachButton, &QPushButton::clicked, this, &MidiPilotWidget::onAttachClicked);
    _attachButton->setEnabled(_inputField->isEnabled());
    inputBtnLayout->addWidget(_attachButton);
    setAcceptDrops(true);

    QPushButton *newChatBtn = new QPushButton(this);
    newChatBtn->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/new_chat.png"));
    newChatBtn->setIconSize(QSize(18, 18));
    newChatBtn->setFixedSize(28, 28);
    newChatBtn->setToolTip(tr("New Chat — clear current conversation"));
    newChatBtn->setFlat(true);
    connect(newChatBtn, &QPushButton::clicked, this, &MidiPilotWidget::onNewChat);
    inputBtnLayout->addWidget(newChatBtn);

    QPushButton *historyBtn = new QPushButton(this);
    historyBtn->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/history.png"));
    historyBtn->setIconSize(QSize(18, 18));
    historyBtn->setFixedSize(28, 28);
    historyBtn->setToolTip(tr("Conversation history"));
    historyBtn->setFlat(true);
    connect(historyBtn, &QPushButton::clicked, this, &MidiPilotWidget::showHistoryMenu);
    inputBtnLayout->addWidget(historyBtn);

    // Mode selector (Simple / Agent / Creator)
    _modeCombo = new QComboBox(this);
    _modeCombo->addItem(tr("Simple"), "simple");
    _modeCombo->addItem(tr("Agent"), "agent");
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // the MIDI model writes the notes, the language model steers it, the user picks
    _modeCombo->addItem(tr("Creator"), "creator");
#endif

    // Compile-time gate for the experimental "Agent (PR)" mode (Phase 9.3).
    // Disabled by default for end-user builds — the apply-then-review UX
    // overlaps with Protocol undo (Ctrl+Z), which already reverts an entire
    // agent run in one step, so the extra dialog adds noise without benefit
    // for most users. The downstream code path (snapshot before agent run,
    // diff via MidiDiff::compute, PrReviewDialog in ReviewApplied mode) is
    // intentionally left compiled in so a developer can flip this to 1 and
    // rebuild for re-evaluation without re-implementing anything. Not a
    // runtime toggle — there's no UI for it, and no QSettings hook.
#define MIDIPILOT_EXPERIMENTAL_AGENT_PR 0

#if defined(MIDIEDITOR_COLLAB_ENABLED) && MIDIPILOT_EXPERIMENTAL_AGENT_PR
    _modeCombo->addItem(tr("Agent (PR)"), "agent_pr");
#endif

    _modeCombo->setToolTip(tr("Simple: single-shot edits\n"
                              "Agent: multi-step autonomous editing\n"
                              "Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you "
                              "listen to the variants and keep one"));
    _modeCombo->setFixedHeight(28);
    auto modeSettingsPtr = AppPaths::settings();
    QSettings &modeSettings = *modeSettingsPtr;
    int modeIdx = _modeCombo->findData(modeSettings.value("AI/mode", "simple").toString());
    if (modeIdx >= 0) _modeCombo->setCurrentIndex(modeIdx);
    connect(_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MidiPilotWidget::onModeChanged);
    inputBtnLayout->addWidget(_modeCombo);

    // Phase 56: the task - standing instructions for a recurring job. Not
    // locked during a run: a change applies from the next message on.
    _taskCombo = new TaskCombo(this);
    _taskCombo->setFixedHeight(28);
    // As wide as its text where there is room, down to a few letters where
    // there is not: the panel must not get wider for it.
    _taskCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    _taskCombo->setMinimumContentsLength(2);
    _taskCombo->setMaximumWidth(180);
    _taskCombo->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    refillTaskCombo();
    connect(_taskCombo, QOverload<int>::of(&QComboBox::activated), this, &MidiPilotWidget::onTaskActivated);
    connect(PromptProfileNotifier::instance(), &PromptProfileNotifier::profilesChanged,
            this, &MidiPilotWidget::refillTaskCombo);
    // Wherever the task was chosen (here or on the settings page)
    connect(PromptProfileNotifier::instance(), &PromptProfileNotifier::taskChosen, this, [this]() {
        refillTaskCombo();
        if (_profileStore->chosenTask().taskFfxivMode)
            setFfxivMode(true); // leaving the task does not turn it off
    });
    inputBtnLayout->addWidget(_taskCombo);

    _tokenLabel = new QLabel(this);
    _tokenLabel->setStyleSheet("font-size: 10px; color: #888;");
    _tokenLabel->setToolTip(tr("Token usage: last request | session total\n"
                               "Scissors icon (✂) = output token limit active"));
    _lastPromptTokens = 0;
    _lastCompletionTokens = 0;
    _totalPromptTokens = 0;
    _totalCompletionTokens = 0;
    inputBtnLayout->addWidget(_tokenLabel);

    inputBtnLayout->addStretch();

    _sendButton = new QPushButton(this);
    _sendButton->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/play.png"));
    _sendButton->setIconSize(QSize(18, 18));
    _sendButton->setFixedSize(28, 28);
    _sendButton->setToolTip(tr("Send"));
    _sendButton->setFlat(true);
    connect(_sendButton, &QPushButton::clicked, this, &MidiPilotWidget::onSendMessage);
    inputBtnLayout->addWidget(_sendButton);

    _stopButton = new QPushButton(this);
    _stopButton->setIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/tool/stop.png"));
    _stopButton->setIconSize(QSize(18, 18));
    _stopButton->setFixedSize(28, 28);
    _stopButton->setToolTip(tr("Stop Agent"));
    _stopButton->setFlat(true);
    _stopButton->setVisible(false);
    connect(_stopButton, &QPushButton::clicked, this, [this]() {
        // Works for both agent and simple mode (BUG-MIDIPILOT-001).
        abortActiveRequest();
    });
    inputBtnLayout->addWidget(_stopButton);

    inputOuterLayout->addLayout(inputBtnLayout);

    // Wire up Enter-to-send
    inputEdit->onSend = [this]() { onSendMessage(); };

    mainLayout->addWidget(inputFrame);

    // === Status Bar (above footer, prominent) ===
    _statusBar = new QFrame(this);
    _statusBar->setFrameShape(QFrame::NoFrame);
    _statusBar->setStyleSheet(
        "QFrame { background-color: #E8F5E9; border-radius: 6px; }");
    QHBoxLayout *statusLayout = new QHBoxLayout(_statusBar);
    statusLayout->setContentsMargins(10, 5, 10, 5);
    statusLayout->setSpacing(6);

    _statusDots = new QLabel(this);
    _statusDots->setFixedWidth(28);
    _statusDots->setStyleSheet("font-size: 13px; color: #4CAF50;");
    _statusDots->setText(QString::fromUtf8("\u25CF")); // ●
    statusLayout->addWidget(_statusDots);

    _statusLabel = new QLabel(tr("Ready"), this);
    _statusLabel->setStyleSheet(
        "font-weight: bold; font-size: 12px; color: #2E7D32;");
    statusLayout->addWidget(_statusLabel);
    statusLayout->addStretch();

    _dotPhase = 0;
    _msgPhase = 0;
    _statusTimer = new QTimer(this);
    _statusTimer->setInterval(400);
    connect(_statusTimer, &QTimer::timeout, this, [this]() {
        static const char *dotFrames[] = {
            "\u25CF \u25CB \u25CB",  // ● ○ ○
            "\u25CB \u25CF \u25CB",  // ○ ● ○
            "\u25CB \u25CB \u25CF",  // ○ ○ ●
            "\u25CB \u25CF \u25CB"   // ○ ● ○
        };
        _dotPhase = (_dotPhase + 1) % 4;
        _statusDots->setText(QString::fromUtf8(dotFrames[_dotPhase]));

        // Cycle fun status messages every ~10 seconds (every 25th tick at 400ms)
        if (_dotPhase == 0 && (_msgPhase % 6) == 0) {
            static const char *msgs[] = {
                // Classic music production
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Counting notes..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Analyzing chord progressions..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Tuning virtual instruments..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Checking harmony..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Crunching MIDI data..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Polishing melodies..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Transposing stuff..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Quantizing to the grid..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Calculating optimal velocity..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Arranging voices..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Warming up the synths..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Double-checking the time signature..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Choosing the perfect octave..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Resolving dissonances..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Fine-tuning dynamics..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Mixing channels..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Balancing frequencies..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Aligning staccatos..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Calibrating the sustain pedal..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Stacking harmonics..."),
                // Vibes & attitude
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Adding musical rizz..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Making it slap..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Adding groove..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Vibing with the tempo..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Generating fresh bars..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Dropping the beat..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Cooking up a masterpiece..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Sprinkling reverb..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Rolling out the red carpet for notes..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Turning it up to eleven..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Making the bass go brrrr..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Yeeting bad notes..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Adding extra sauce..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Putting the lit in polyphonic literature..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Achieving maximum bop..."),
                // Historical & classical
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Composing like it's 1791..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Channeling inner Mozart..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Consulting the music theory gods..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Summoning the ghost of Beethoven..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Asking Bach for permission..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Borrowing Chopin's left hand..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Debussy would be proud..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Vivaldi called, he wants his tempo back..."),
                // Nerdy & meta
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Defragmenting the MIDI bus..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Reticulating musical splines..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Converting feelings to hex..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Compiling emotions into bytecode..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Running notes through the algorithm..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Optimizing semibreve throughput..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Garbage-collecting unused rests..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Allocating memory for vibes..."),
                // Absurd & funny
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Teaching the AI to feel rhythm..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Bribing the metronome..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Negotiating with middle C..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Convincing the sharps to be natural..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Apologizing to the neighbors..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Hiding the wrong notes..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Pretending to know music theory..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Googling what a fermata is..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Telling the rests to be patient..."),
                QT_TRANSLATE_NOOP("MidiPilotWidget", "Feeding the MIDI hamster...")
            };
            constexpr int msgCount = sizeof(msgs) / sizeof(msgs[0]);
            // Pick a random message instead of sequential
            int idx = QRandomGenerator::global()->bounded(msgCount);
            _statusLabel->setText(tr(msgs[idx]));
        }
        if (_dotPhase == 0) _msgPhase++;
    });

    mainLayout->addWidget(_statusBar);

    // === Footer (model, settings — below status) ===
    QFrame *footerFrame = new QFrame(this);
    footerFrame->setFrameShape(QFrame::NoFrame);
    QHBoxLayout *footerLayout = new QHBoxLayout(footerFrame);
    footerLayout->setContentsMargins(4, 2, 4, 2);
    footerLayout->setSpacing(6);

    _ffxivCheck = new QCheckBox("FFXIV", this);
    _ffxivCheck->setToolTip(tr("Enable FFXIV Bard Performance mode — constrains output to game rules\n"
                               "(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)"));
    _ffxivCheck->setStyleSheet("font-size: 11px;");
    _ffxivCheck->setChecked(AppPaths::settings()->value("AI/ffxiv_mode", false).toBool());
    connect(_ffxivCheck, &QCheckBox::toggled, this, [this](bool checked) {
        AppPaths::settings()->setValue("AI/ffxiv_mode", checked);
        // Phase 46: the FFXIV tool bundle appears/disappears with the mode -
        // whoever exposes tools (the MCP server) must be able to tell its
        // clients (notifications/tools/list_changed). MainWindow wires this
        // to McpServer::broadcastToolsChanged.
        emit ffxivModeChanged(checked);
    });
    footerLayout->addWidget(_ffxivCheck);

    footerLayout->addStretch();

    // Always visible: who pays for the next request. The plan and the API key are
    // both OpenAI, so the provider name alone cannot say it. Filled by
    // updateBillingIndicator() (setupSetupPrompt, provider/auth switches, sign-in
    // state and plan events). Links are internal and handled here, never opened
    // as given.
    _billingLabel = new QLabel(this);
    _billingLabel->setTextFormat(Qt::RichText);
    _billingLabel->setOpenExternalLinks(false);
    _billingLabel->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
    _billingLabel->setStyleSheet("font-size: 11px; color: #888;");
    connect(_billingLabel, &QLabel::linkActivated, this, &MidiPilotWidget::onBillingLinkActivated);
    footerLayout->addWidget(_billingLabel);

    // Phase 50: the provider combo is the SINGLE connection picker. Below a
    // separator it lists every saved custom provider profile (a stored endpoint:
    // provider + base URL + key + model) as a first-class entry, so switching to
    // one feels like switching provider. There used to be a second combo just
    // for the profiles; one control cannot disagree with itself, and it showed
    // the same name twice. Prompt Profiles (gear menu) are a different thing
    // entirely: they bind system prompts to models.
    _providerCombo = new QComboBox(this);
    _providerCombo->setFixedHeight(20);
    _providerCombo->setStyleSheet("font-size: 11px;");
    _providerCombo->setSizeAdjustPolicy(
        QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _providerCombo->setMinimumContentsLength(8);
    // The footer is starting up, so there is no local selection state yet: this
    // is one of the two moments where it may be derived, and it is derived from
    // the validated hint alone (never by scanning the profiles for one that
    // fits the live endpoint).
    deriveProfileIntentFromHint();
    // Builds the entries themselves: the built-in providers, the ad-hoc
    // "Custom" entry (only while a custom endpoint is configured or active) and
    // the saved profiles - then points the combo at the selected connection.
    populateProviderProfiles();
    connect(_providerCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MidiPilotWidget::onProviderComboChanged);
    footerLayout->addWidget(_providerCombo);

    // The OpenAI entry's auth mode. Both modes can be configured at once (the key
    // waits in AI/api_key/openai while the plan is active); a pick applies to the
    // next request and is locked while one runs (setConnectionControlsEnabled).
    _openAiAuthCombo = new QComboBox(this);
    _openAiAuthCombo->addItem(tr("ChatGPT plan"), AiProviderIds::planMode());
    _openAiAuthCombo->addItem(tr("API key"), AiProviderIds::apiKeyMode());
    _openAiAuthCombo->setFixedHeight(20);
    _openAiAuthCombo->setStyleSheet("font-size: 11px;");
    _openAiAuthCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    _openAiAuthCombo->setToolTip(tr("How MidiPilot pays for OpenAI requests: your ChatGPT plan "
                                    "(sign in with ChatGPT in Settings) or your OpenAI API key.\n"
                                    "Applies to your next request."));
    if (!ChatGptAuth::platformSupported()) {
        // No ID-token verifier on this system: the plan cannot be signed in to.
        if (auto *model = qobject_cast<QStandardItemModel *>(_openAiAuthCombo->model())) {
            if (QStandardItem *planItem = model->item(0)) {
                planItem->setEnabled(false);
                planItem->setToolTip(tr("The ChatGPT plan is not available on this system."));
            }
        }
    }
    connect(_openAiAuthCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MidiPilotWidget::onOpenAiAuthComboChanged);
    footerLayout->addWidget(_openAiAuthCombo);
    syncOpenAiAuthCombo();

    _modelCombo = new QComboBox(this);
    populateFooterModels();
    // Read-only: the model is chosen from the list, not typed. An editable combo
    // let users overwrite the displayed label (which since the size badges is
    // "name (8.0B, 9.6 GB)", not the model id) and that text could then be sent
    // as a bogus model name. Custom model names are entered in Settings instead.
    // Long labels elide with "..." (the size badge drops first, the name stays);
    // the full text is in the dropdown and the tooltip.
    _modelCombo->setEditable(false);
    _modelCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _modelCombo->setMinimumContentsLength(8);
    _modelCombo->setFixedHeight(20);
    _modelCombo->setStyleSheet("font-size: 11px;");
    selectFooterModel(_client->model());
    connect(_modelCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MidiPilotWidget::onModelComboChanged);
    footerLayout->addWidget(_modelCombo);

    _refreshModelsButton = new QPushButton(this);
    _refreshModelsButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    _refreshModelsButton->setIconSize(QSize(14, 14));
    _refreshModelsButton->setToolTip(tr("Refresh model list from provider"));
    _refreshModelsButton->setFixedSize(22, 20);
    connect(_refreshModelsButton, &QPushButton::clicked, this, &MidiPilotWidget::onRefreshModels);
    footerLayout->addWidget(_refreshModelsButton);

    _effortCombo = new QComboBox(this);
    // Short words for the narrow footer; the item data is the effort id.
    const QString thought = QString::fromUtf8("\xF0\x9F\x92\xAD ");
    _effortCombo->addItem(thought + tr("off", "reasoning effort, short"), "none");
    _effortCombo->addItem(thought + tr("low", "reasoning effort, short"), "low");
    _effortCombo->addItem(thought + tr("med", "reasoning effort, short for medium"), "medium");
    _effortCombo->addItem(thought + tr("high", "reasoning effort, short"), "high");
    _effortCombo->addItem(thought + tr("xhigh", "reasoning effort, short for extra high"), "xhigh");
    _effortCombo->addItem(thought + tr("max", "reasoning effort, short for maximum"), "max"); // gpt-6; others get xhigh
    _effortCombo->setFixedHeight(20);
    _effortCombo->setStyleSheet("font-size: 11px;");
    int effortIdx = _effortCombo->findData(_client->reasoningEffort());
    if (effortIdx >= 0) _effortCombo->setCurrentIndex(effortIdx);
    _effortCombo->setVisible(_client->takesReasoningEffort());
    connect(_effortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MidiPilotWidget::onEffortComboChanged);
    footerLayout->addWidget(_effortCombo);

    QPushButton *settingsBtn = new QPushButton(QChar(0x2699), this); // ⚙
    settingsBtn->setFixedSize(20, 20);
    settingsBtn->setToolTip(tr("Settings"));
    settingsBtn->setFlat(true);
    settingsBtn->setStyleSheet("font-size: 14px;");
    QMenu *settingsMenu = new QMenu(settingsBtn);
    settingsMenu->addAction(tr("MidiPilot Settings..."), this, &MidiPilotWidget::onSettingsClicked);
    settingsMenu->addSeparator();
    settingsMenu->addAction(tr("Prompt Profiles\u2026"), this, [this]() {
        PromptProfilesDialog dlg(_profileStore, this);
        dlg.exec();
    });
    // Phase 50: store the CONNECTION (provider, base URL, key, model) under a
    // name without opening the settings dialog; it then appears in the footer's
    // provider combo. Different thing from the entry above, hence the explicit
    // wording.
    settingsMenu->addAction(tr("Save connection as provider profile\u2026"), this, [this]() {
        // A profile is an endpoint plus a key; a signed-in account is neither, and
        // the store refuses it. Say so instead of a generic failure.
        if (AiProviderIds::isChatGpt(_client->provider())) {
            setStatus(tr("A ChatGPT sign-in can't be saved as a provider profile."), "red");
            return;
        }
        // The profile the footer is SELECTED on - not one the live endpoint
        // happens to equal, which on a fixed provider entry would offer to
        // overwrite a profile the user deliberately stepped off.
        const QString selected = validatedProfileIntent();
        const QString suggestion =
            selected.isEmpty() ? _client->provider() : selected;
        bool ok = false;
        QString name = QInputDialog::getText(
            this, tr("Save provider profile"),
            tr("Name for this endpoint (provider, base URL, API key and model):"),
            QLineEdit::Normal, suggestion, &ok);
        if (!ok)
            return;
        name = ProviderProfileStore::normalizeName(name);
        if (name.isEmpty())
            return;
        if (ProviderProfileStore::exists(name)
            && QMessageBox::question(
                   this, tr("Save provider profile"),
                   tr("A provider profile named \"%1\" already exists. Overwrite it?").arg(name))
                   != QMessageBox::Yes) {
            return;
        }
        ProviderProfileStore::Profile p;
        p.name = name;
        p.provider = _client->provider();
        p.baseUrl = _client->apiBaseUrl();
        p.model = _client->model();
        // Read before the save: saving is what stops this endpoint from being
        // the ad-hoc one.
        const QString adHocBefore =
            AppPaths::settings()
                ->value(ProviderProfileStore::adHocCustomBaseUrlKey())
                .toString();
        if (!ProviderProfileStore::save(
                p, AppPaths::settings()->value(QStringLiteral("AI/api_key")).toString())) {
            setStatus(tr("Could not store the provider profile."), "red");
            return;
        }
        ProviderProfileStore::setActiveProfileHint(name);
        // Same migration the settings page performs: the endpoint has a name
        // now, so its ad-hoc leftovers (remembered URL, AI/api_key/custom, the
        // shared "custom" model list and favourites) move into the profile
        // instead of staying behind as a second, stale copy of this server.
        ProviderProfileStore::migrateAdHocStateIntoProfile(name, adHocBefore);
        // Naming the live connection selects it: the footer is on that profile
        // from here on, and so is the settings page when it opens next.
        _selectedProviderProfile = name;
        // A custom endpoint that had no profile lived in the shared ad-hoc
        // "custom" model-list / favourites scope and now owns its own. Refill
        // the footer list so the scope that is in force from here on is the one
        // on screen - the saved model itself stays selected.
        {
            const QString keepModel = _client->model();
            _modelCombo->blockSignals(true);
            populateFooterModels();
            selectFooterModel(keepModel);
            _modelCombo->blockSignals(false);
        }
        populateProviderProfiles();
        // One control now, so the freshly saved profile has to BE the entry on
        // screen. populateProviderProfiles() re-derives the selection from the
        // live settings and normally lands here already; select it explicitly
        // so saving is never a no-op on screen.
        const int savedIdx = _providerCombo
                                 ? _providerCombo->findData(name, kProviderProfileRole)
                                 : -1;
        if (savedIdx >= 0 && savedIdx != _providerCombo->currentIndex()) {
            const bool comboBlocked = _providerCombo->blockSignals(true);
            _providerCombo->setCurrentIndex(savedIdx);
            _providerCombo->blockSignals(comboBlocked);
        }
        setStatus(tr("Provider profile saved: %1").arg(name), "green");
    });
    settingsMenu->addSeparator();
    // TOOLS-INCAPABLE-EXPIRY: manual escape hatch from the Agent-mode
    // pre-flight refusal in sendCurrentPrompt(). The flag also expires on its
    // own after AiClient::toolsIncapableExpiryDays(), but a user who knows the
    // model can call tools should not have to wait for that.
    settingsMenu->addAction(tr("Retry tool support for this model"), this, [this]() {
        const QString model = _client->model();
        _client->clearToolsIncapableFlag(_client->provider(), model);
        setStatus(model.isEmpty()
                      ? tr("Tool support flag cleared")
                      : tr("Tool support will be retried for %1").arg(model),
                  "green");
    });
    settingsMenu->addSeparator();
    settingsMenu->addAction(tr("Save AI preset for this file..."), this, &MidiPilotWidget::savePresetForFile);
    connect(settingsBtn, &QPushButton::clicked, settingsBtn, [settingsBtn, settingsMenu]() {
        settingsMenu->exec(settingsBtn->mapToGlobal(QPoint(0, -settingsMenu->sizeHint().height())));
    });
    footerLayout->addWidget(settingsBtn);

    mainLayout->addWidget(footerFrame);

    // Initial state
    setupSetupPrompt();
}

bool MidiPilotWidget::isConfigured() const {
    return _client && _client->isConfigured();
}

void MidiPilotWidget::setupSetupPrompt() {
    bool configured = _client->isConfigured();
    _setupWidget->setVisible(!configured);
    _chatScroll->setVisible(configured);
    // Phase 9.9c §15.2: in a Show-mode session as a viewer, the input
    // stays disabled regardless of the AI-configuration state — only
    // the presenter is allowed to drive MidiPilot. The chat scroll
    // stays visible so the viewer can read the presenter's AI walk-
    // through in real time.
    _inputField->setEnabled(configured && !_showModeLocked);
    _sendButton->setEnabled(configured && !_showModeLocked);

    if (configured) {
        setStatus(tr("Ready"), "green");
        // Sync provider combo with current settings (a stored custom profile
        // that matches the live endpoint shows its own entry, not "Custom").
        syncProviderComboSelection();
        // Re-populate model list for current provider (block signals to avoid
        // onModelComboChanged firing during clear/addItem and overwriting
        // the model the user just chose in Settings)
        _modelCombo->blockSignals(true);
        populateFooterModels();
        // Sync model combo with the model from settings
        selectFooterModel(_client->model());
        _modelCombo->blockSignals(false);
        // Show effort combo only for reasoning models
        _effortCombo->setVisible(_client->takesReasoningEffort());
        int effortIdx = _effortCombo->findData(_client->reasoningEffort());
        if (effortIdx >= 0) _effortCombo->setCurrentIndex(effortIdx);
    } else if (AiProviderIds::isChatGpt(_client->provider())) {
        // The plan needs a sign-in (and a model from the plan's list), not a key -
        // "Not configured" would send the user looking for a key field.
        ChatGptAuth *auth = ChatGptAuth::instance();
        QString status;
        QString desc;
        if (!ChatGptAuth::platformSupported()) {
            status = tr("ChatGPT plan not available on this system");
            desc = tr("The ChatGPT plan can't be used on this system.\n"
                      "Switch the OpenAI entry to \"API key\", or pick another provider.");
        } else if (!auth || !auth->isSignedIn()) {
            status = tr("Sign in with ChatGPT in Settings");
            desc = tr("Sign in with ChatGPT in Settings to use your ChatGPT plan.\n"
                      "MidiPilot can analyze, transform, and generate MIDI events.");
        } else if (!auth->hasPlanScope()) {
            status = tr("Grant plan access in Settings");
            desc = tr("Your ChatGPT sign-in doesn't allow plan usage yet.\n"
                      "Open Settings and choose Grant access on the account card.");
        } else if (auth->state() == ChatGptAuth::State::NotEligible) {
            status = tr("ChatGPT plan not available for this account");
            desc = tr("This ChatGPT account or workspace can't use its plan in MidiEditor AI.\n"
                      "Switch the OpenAI entry to \"API key\", or sign in with another account.");
        } else {
            status = tr("Load your plan's models");
            desc = tr("Click the refresh button next to the model list to load the models "
                      "of your ChatGPT plan, then pick one.");
        }
        // Not "busy": that kind runs the busy animation, whose rotating
        // messages would replace this hint after a second or two.
        setStatus(status, "red");
        if (_setupDescLabel)
            _setupDescLabel->setText(desc);
        // The footer is the way out of this state: keep it on the plan entry.
        syncProviderComboSelection();
        _modelCombo->blockSignals(true);
        populateFooterModels();
        selectFooterModel(_client->model());
        _modelCombo->blockSignals(false);
    } else {
        setStatus(tr("Not configured"), "notice");
    }
    // The FFXIV checkbox follows the setting whether or not a provider is
    // configured (the settings page has the last word on it). The setting is
    // already right, so the toggled handler does not write it back; a real
    // change is still announced, so MCP clients refresh their tool list.
    const bool ffxivMode = AppPaths::settings()->value("AI/ffxiv_mode", false).toBool();
    if (_ffxivCheck && _ffxivCheck->isChecked() != ffxivMode) {
        {
            const QSignalBlocker block(_ffxivCheck);
            _ffxivCheck->setChecked(ffxivMode);
        }
        emit ffxivModeChanged(ffxivMode);
    }
    if (configured || !AiProviderIds::isChatGpt(_client->provider())) {
        if (_setupDescLabel)
            _setupDescLabel->setText(tr("Enter your API key in Settings to get started.\n"
                                        "MidiPilot can analyze, transform, and generate MIDI events."));
    }

    // Phase 50: profiles may have been created, edited or deleted in the
    // settings dialog that just closed - and a custom base URL may have been
    // configured there, which is what decides whether the plain "Custom" entry
    // is listed. Refill the provider combo and re-derive its selection.
    populateProviderProfiles();
    updateBillingIndicator();
}

void MidiPilotWidget::populateFooterModels() {
    _modelCombo->clear();
    QString provider = _client->provider();

    auto addModel = [this, &provider](const QString &label, const QString &id) {
        QString itemLabel = label.isEmpty() ? id : label;
        const bool simpleBlocked = AiClient::streamingBlockedForSession(provider, id, false);
        const bool agentBlocked  = AiClient::streamingBlockedForSession(provider, id, true);
        if (simpleBlocked || agentBlocked) {
            QString tip;
            if (simpleBlocked && agentBlocked) {
                itemLabel = tr("⚠ %1 (Simple+Agent)").arg(itemLabel);
                tip = tr("Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.");
            } else if (simpleBlocked) {
                itemLabel = tr("⚠ %1 (Simple)").arg(itemLabel);
                tip = tr("Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.");
            } else {
                itemLabel = tr("⚠ %1 (Agent)").arg(itemLabel);
                tip = tr("Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.");
            }
            _modelCombo->addItem(itemLabel, id);
            _modelCombo->setItemData(_modelCombo->count() - 1, tip, Qt::ToolTipRole);
        } else {
            _modelCombo->addItem(itemLabel, id);
        }
    };

    // Phase 26: prefer cached entries from <userdata>/midipilot_models.json
    // Phase 26.1: ModelFavorites filters non-LLM models out and, if the user
    // has selected favourites, restricts the visible set to those.
    // Phase 50 follow-up: keyed by endpoint scope, so the footer follows the
    // active custom provider profile instead of one shared "custom" bucket.
    const QString scope = ProviderProfileStore::modelScopeId(
        provider, _client->apiBaseUrl(), _client->apiKey());
    QJsonArray cached = ModelListCache::models(scope);
    QJsonArray visible = ModelFavorites::visibleModels(scope, cached);
    if (!visible.isEmpty()) {
        for (const QJsonValue &v : visible) {
            QJsonObject m = v.toObject();
            QString id = m.value(QStringLiteral("id")).toString();
            QString display = m.value(QStringLiteral("displayName")).toString();
            if (id.isEmpty())
                continue;
            addModel(display, id);
        }
        return;
    }

    // Fallback: built-in hardcoded list
    if (provider == "openrouter") {
        addModel("openai/gpt-5.4", "openai/gpt-5.4");
        addModel("openai/gpt-4.1", "openai/gpt-4.1");
        addModel("anthropic/claude-sonnet-4", "anthropic/claude-sonnet-4");
        addModel("google/gemini-2.5-pro", "google/gemini-2.5-pro");
        addModel("google/gemini-2.5-flash", "google/gemini-2.5-flash");
    } else if (provider == "gemini") {
        addModel("gemini-2.5-flash", "gemini-2.5-flash");
        addModel("gemini-2.5-flash-lite", "gemini-2.5-flash-lite");
        addModel("gemini-2.5-pro", "gemini-2.5-pro");
        addModel("gemini-3-flash", "gemini-3-flash-preview");
        addModel("gemini-3.1-flash-lite", "gemini-3.1-flash-lite-preview");
        addModel("gemini-3.1-pro", "gemini-3.1-pro-preview");
    } else if (provider == "anthropic") {
        addModel("Claude Opus 5.5", "claude-opus-5-5");
        addModel("Claude Sonnet 5.5", "claude-sonnet-5-5");
        addModel("Claude Haiku 5.5", "claude-haiku-5-5");
        addModel("Claude Fable 5.2", "claude-fable-5-2");
    } else if (HuggingFace::isProvider(provider)) {
        for (const QString &id : HuggingFace::builtInModels())
            addModel(id, id);
    } else if (provider == "ollama") {
        // Local models live on the Ollama server — no useful hardcoded list.
        // The combo is editable and the refresh button fetches /v1/models.
        addModel(tr("(click ↻ to load installed models)"), "");
    } else if (AiProviderIds::isChatGpt(provider)) {
        // The plan's models come only from the signed-in account (models with
        // visibility "list"); a hardcoded list would offer models the plan may not
        // include. The configured model is re-added by selectFooterModel().
        addModel(chatGptPlanReady() ? tr("(click ↻ to load your plan's models)")
                                    : tr("(sign in to load your plan's models)"),
                 "");
    } else if (provider == "custom") {
        // A user-defined endpoint has no knowable catalogue. Offering OpenAI's
        // model ids here (as this branch used to) invited picking a model the
        // server has never heard of; the settings page shows a placeholder for
        // Custom too. The configured model is re-added by selectFooterModel().
        addModel(tr("(click ↻ to load this endpoint's models)"), "");
    } else {
        // OpenAI — show the built-in OpenAI models
        addModel("gpt-4o-mini", "gpt-4o-mini");
        addModel("gpt-4o", "gpt-4o");
        addModel("gpt-4.1-nano", "gpt-4.1-nano");
        addModel("gpt-4.1-mini", "gpt-4.1-mini");
        addModel("gpt-4.1", "gpt-4.1");
        addModel("gpt-5", "gpt-5");
        addModel("gpt-5-mini", "gpt-5-mini");
        addModel("gpt-5.4", "gpt-5.4");
        addModel("gpt-5.4-mini", "gpt-5.4-mini");
        addModel("gpt-5.4-nano", "gpt-5.4-nano");
        addModel("o4-mini", "o4-mini");
    }
}

void MidiPilotWidget::onRefreshModels()
{
    QString provider = _client->provider();

    // The plan's list is fetched by the sign-in itself (it holds the access token;
    // the token never passes through this panel). The answer arrives through
    // ChatGptAuth::modelsRefreshed -> onPlanModelsRefreshed.
    if (AiProviderIds::isChatGpt(provider)) {
        ChatGptAuth *auth = ChatGptAuth::instance();
        if (!auth || !chatGptPlanReady()) {
            setStatus(tr("Sign in with ChatGPT in Settings first."), "notice");
            return;
        }
        if (_refreshModelsButton)
            _refreshModelsButton->setEnabled(false);
        setStatus(tr("Fetching your plan's models\xE2\x80\xA6"), "gray");
        auth->refreshModels();
        return;
    }

    QString apiKey = _client->apiKey();
    QString baseUrl = _client->apiBaseUrl();

    // No endpoint, nothing to ask. The scope is empty for ad-hoc Custom without
    // a base URL; fetching there would file another server's answer under a
    // scope this state does not read anyway.
    const QString scope =
        ProviderProfileStore::modelScopeId(provider, baseUrl, apiKey);
    if (scope.isEmpty()) {
        setStatus(tr("Set the endpoint's base URL in MidiPilot Settings first."),
                  "notice");
        return;
    }

    if (_refreshModelsButton)
        _refreshModelsButton->setEnabled(false);
    setStatus(tr("Fetching models from %1\xE2\x80\xA6").arg(provider), "gray");

    auto *fetcher = new ModelListFetcher(this);
    connect(fetcher, &ModelListFetcher::finished,
            this, &MidiPilotWidget::onModelsFetched);
    connect(fetcher, &ModelListFetcher::failed,
            this, &MidiPilotWidget::onModelsFetchFailed);
    // File the result under the active endpoint's scope, not the bare provider.
    fetcher->fetch(provider, apiKey, baseUrl, scope);
}

void MidiPilotWidget::onModelsFetched(const QString &scope, const QJsonArray &models)
{
    ModelListCache::store(scope, models);
    if (_refreshModelsButton)
        _refreshModelsButton->setEnabled(true);

    const QString activeScope = ProviderProfileStore::modelScopeId(
        _client->provider(), _client->apiBaseUrl(), _client->apiKey());
    if (activeScope == scope) {
        // Preserve the selected model id (currentData), not the label text —
        // the label now carries a size badge, so matching on text would fail.
        QString currentId = _modelCombo->currentData().toString();
        if (currentId.isEmpty()) currentId = _client->model();
        populateFooterModels();
        selectFooterModel(currentId);
        // The new list may say that the model takes reasoning levels.
        _effortCombo->setVisible(_client->takesReasoningEffort());
    }
    setStatus(tr("Models updated (%n entry(ies))", nullptr, int(models.size())), "green");
}

void MidiPilotWidget::onModelsFetchFailed(const QString &scope, const QString &error)
{
    Q_UNUSED(scope);
    if (_refreshModelsButton)
        _refreshModelsButton->setEnabled(true);
    setStatus(tr("Model refresh failed: %1").arg(error), "red");
}

void MidiPilotWidget::refreshContext() {
    if (!_file) {
        _contextLabel->setText(tr("No file loaded"));
        return;
    }

    QJsonObject state = EditorContext::captureState(_file, _mainWindow->matrixWidget());

    int track = state["activeTrack"].toObject()["index"].toInt(-1);
    QString trackName = state["activeTrack"].toObject()["name"].toString();
    int channel = state["activeChannel"].toInt(-1);
    int measure = state["currentMeasure"].toObject()["number"].toInt(0);

    QList<MidiEvent *> sel = Selection::instance()->selectedEvents();

    QStringList parts;
    if (track >= 0) {
        parts << tr("Track %1").arg(track);
        if (!trackName.isEmpty())
            parts << QString("(%1)").arg(trackName);
    }
    if (channel >= 0)
        parts << tr("Ch %1", "channel, short").arg(channel);
    if (measure > 0)
        parts << tr("Measure %1").arg(measure);
    if (!sel.isEmpty())
        //: number of selected events
        parts << tr("%n selected", nullptr, int(sel.size()));

    _contextLabel->setText(parts.join(" | "));
}

void MidiPilotWidget::focusInput() {
    _inputField->setFocus();
}

bool MidiPilotWidget::submitPrompt(const QString &text) {
    if (!_inputField || text.trimmed().isEmpty()) return false;
    // Same lock the send button honours: a Show-mode viewer must not be able
    // to drive the presenter's MidiPilot through a context menu.
    if (_showModeLocked) return false;
    // Route through the input field + sendCurrentPrompt so every guard and the
    // whole context capture stay in ONE place. Park the user's half-written
    // draft first and put it back afterwards - on success the send path clears
    // the field, on refusal our prompt would sit there instead.
    // ANALYZE-LATCH-001: the verdict comes from the send path itself (true only
    // when the request really reached _client / _agentRunner). It must NOT be
    // inferred from the field being empty: the agent-mode "model has no tool
    // support" refusal used to run after the clear(), so a request that was
    // never sent reported "accepted" and left the playability workbench
    // waiting for a reply that could not arrive.
    const QString draft = _inputField->toPlainText();
    _inputField->setPlainText(text);
    // Phase 52: the user's pending attachment chips stay with the draft.
    const bool accepted = sendCurrentPrompt(/*withAttachments=*/false);
    _inputField->setPlainText(draft);
    QTextCursor c = _inputField->textCursor();
    c.movePosition(QTextCursor::End);
    _inputField->setTextCursor(c);
    return accepted;
}

void MidiPilotWidget::onFileChanged(MidiFile *f) {
    _file = f;
#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Drop any pending PR-mode snapshot — it was captured against the
    // old file's events. Diffing it against the new file would produce
    // garbage (every event "added", every old event "removed"). Per
    // BUG-COLLAB-009.
    _prModeSnapshotBefore = QJsonArray();
    _prModeUserMessage.clear();
#endif
    refreshContext();
    rotateApiLogBySize();
    if (_file) {
        loadPresetForFile(_file->path());
    } else {
        _customFileInstructions.clear();
    }
}

void MidiPilotWidget::syncStepsPanelHeight() {
    if (!_chatSplitter || !_agentDockArea || !_agentDockArea->isVisible()
        || !_agentStepsWidget) {
        return;
    }
    auto *sw = static_cast<AgentStepsWidget *>(_agentStepsWidget);
    const QList<int> sizes = _chatSplitter->sizes();
    if (sizes.size() < 2) {
        return;
    }
    const int total = sizes.at(0) + sizes.at(1);
    if (total <= 0) {
        return; // not laid out yet - the next step added syncs again
    }
    // Content height up to the cap (the user's dragged height), header only
    // while collapsed, and the chat keeps at least a few lines of room.
    int wanted = sw->preferredHeight();
    if (!sw->collapsed()) {
        wanted = qMin(wanted, _stepsPanelCap);
    }
    const int floor = sw->headerHeight();
    const int ceiling = qMax(floor, total - 120);
    wanted = qBound(floor, wanted, ceiling);
    if (wanted == sizes.at(1)) {
        return;
    }
    _chatSplitter->setSizes({total - wanted, wanted});
}

bool MidiPilotWidget::prepareCreatorPrompt(const QString &draft, const QString &hint) {
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    const int creator = _modeCombo->findData(QStringLiteral("creator"));
    // A Show-mode viewer cannot send, and a simple-mode retry waiting on its
    // backoff is a request in flight: the mode switch below would stop it.
    if (creator < 0 || !isConfigured() || _showModeLocked || _simpleRetryPending
        || _client->isBusy() || (_agentRunner && _agentRunner->isRunning())) {
        return false;
    }
    const int previousMode = _modeCombo->currentIndex();
    if (previousMode != creator) {
        _modeCombo->setCurrentIndex(creator); // a chat of the other mode starts anew (asked first)
        if (!_conversationHistory.isEmpty()) {
            // The user kept the chat: the Creator would go on in the other
            // mode's conversation. The mode stays what it was.
            const QSignalBlocker block(_modeCombo);
            _modeCombo->setCurrentIndex(previousMode);
            AppPaths::settings()->setValue(QStringLiteral("AI/mode"), currentMode());
            return false;
        }
    }
    if (!hint.isEmpty()) {
        addChatBubble(QStringLiteral("system"), hint);
    }
    // An unsent text in the input is the user's: kept behind the draft, not
    // replaced. Only an earlier draft of these entries that was not touched
    // since (or the draft part in front of what the user typed after it) is
    // replaced by the new one.
    static const char *kDraftProperty = "creatorDraft";
    const QString unsent = _inputField->toPlainText();
    const QString lastDraft = _inputField->property(kDraftProperty).toString();
    QString text = draft;
    if (!lastDraft.isEmpty() && unsent.startsWith(lastDraft)) {
        text += unsent.mid(lastDraft.size());
    } else if (!unsent.trimmed().isEmpty()) {
        text += unsent;
    }
    _inputField->setProperty(kDraftProperty, draft);
    _inputField->setPlainText(text);
    QTextCursor cursor = _inputField->textCursor();
    cursor.movePosition(QTextCursor::End);
    _inputField->setTextCursor(cursor);
    focusInput();
    return true;
#else
    Q_UNUSED(draft);
    Q_UNUSED(hint);
    return false;
#endif
}

void MidiPilotWidget::abortActiveRequest() {
    // Phase 28 (editor groups): release the pinned edit target immediately on any
    // abort (user Stop, or MainWindow aborting because the origin tab is closing).
    _runOriginFile = nullptr;
    // Invalidate any pending simple-mode self-healing retry: it captured the old
    // generation and bails when it no longer matches. Must run BEFORE the isBusy()
    // check below, because during the retry backoff window the client is NOT busy
    // (the failed reply already finished) - so the old code never stopped it.
    _requestGeneration++;

    if (_isAgentRunning && _agentRunner) {
        // AgentRunner::cancel() aborts the reply AND emits errorOccurred,
        // which lands in onAgentError → _isAgentRunning=false + UI reset.
        _agentRunner->cancel();
        return;
    }

    // Simple mode. Reset when there is something to stop: an in-flight request OR
    // a pending retry waiting on the backoff timer (client not busy in that window).
    const bool hadSimpleWork = (_client && _client->isBusy()) || _simpleRetryPending;
    if (_client && _client->isBusy()) {
        // AiClient::cancelRequest() is intentionally silent (no errorOccurred) so
        // AgentRunner avoids a double signal — so we reset the simple-mode UI here.
        _client->cancelRequest();
    }
    if (hadSimpleWork) {
        _simpleRetryPending = false;
        _isAgentRunning = false;
        _simpleRetryCount = 0;
        _lastSimpleMessage = QJsonValue(QJsonValue::Undefined);
        setStatus(tr("Stopped"), "gray");
        // Phase 9.9c §15.2: respect the show-mode lock when re-enabling input.
        bool inputEnabled = !_showModeLocked;
        _inputField->setEnabled(inputEnabled);
        _sendButton->setEnabled(inputEnabled);
        setConnectionControlsEnabled(true);
        _sendButton->setVisible(true);
        _stopButton->setVisible(false);
        // ANALYZE-LATCH-001: a Stop is a terminal outcome too. Simple mode gets
        // no signal from the client here - AiClient::cancelRequest() disconnects
        // the reply on purpose (AgentRunner relies on that silence) - so neither
        // responseReceived nor errorOccurred will fire. Tell the listeners that
        // latched on their own submitPrompt (the playability workbench, Stop /
        // New Chat / tab-close during an analysis), or they wait forever and
        // mis-attribute the NEXT unrelated reply as their answer. The agent
        // branch above returns early and covers itself via onAgentError.
        // No chat bubble: assistantReplied only feeds external listeners, and
        // the chat already carries the "Stopped" status line.
        emit assistantReplied(tr("MidiPilot request was stopped."));
        schedulePendingConnectionReload();
    }
}

void MidiPilotWidget::setConnectionControlsEnabled(bool enabled) {
    // The footer pickers re-point the SHARED AiClient (setModel / provider +
    // base URL + key). AgentRunner spins the event loop between steps, so a
    // mid-run change would send the remaining steps of the run to a different
    // model or endpoint with the accumulated tool_call history. Lock them for
    // the duration of a request instead. (FFXIV mode stays switchable - that
    // one is handled by applyFfxivModeChange on purpose.)
    if (_providerCombo) _providerCombo->setEnabled(enabled);
    // The auth mode decides the billing account: never switched mid-run.
    if (_openAiAuthCombo) _openAiAuthCombo->setEnabled(enabled);
    if (_modelCombo) _modelCombo->setEnabled(enabled);
    if (_refreshModelsButton) _refreshModelsButton->setEnabled(enabled);
    if (_effortCombo) _effortCombo->setEnabled(enabled);
    // The mode as well: a switch starts a new chat, which mid-request only
    // stops the request and leaves the old chat under the new mode.
    if (_modeCombo) _modeCombo->setEnabled(enabled);
}

void MidiPilotWidget::setShowModeLocked(bool locked) {
    if (_showModeLocked == locked) return;
    _showModeLocked = locked;
    if (locked) {
        // Cancel anything in flight — a viewer being mid-edit when the
        // hat transferred away from them should stop sending requests
        // immediately. abortActiveRequest is a no-op if nothing is
        // running, so we can call it unconditionally.
        abortActiveRequest();
        _placeholderBeforeShowLock = _inputField->placeholderText();
        _inputField->setPlaceholderText(
            tr("Show Mode: MidiPilot is locked. Ask the presenter to "
               "pass you the hat to drive the AI."));
        _inputField->setEnabled(false);
        _sendButton->setEnabled(false);
    } else {
        // Restore the post-config placeholder + enable state. Going
        // through setupSetupPrompt also rehydrates the configured /
        // unconfigured visibility, which is what we want — a viewer
        // who just got the hat sees the panel exactly as it would
        // appear in a non-Show session.
        _inputField->setPlaceholderText(_placeholderBeforeShowLock);
        _placeholderBeforeShowLock.clear();
        setupSetupPrompt();
    }
}

void MidiPilotWidget::onNewChat() {
    // Never clear history / delete chat-bubble widgets while a request is
    // in flight — the live agent / streaming callbacks still hold pointers
    // to _thoughtLabel, the streaming bubble and _agentStepsWidget. Deleting
    // them here is a use-after-free (BUG-MIDIPILOT-001). Abort first, bail,
    // let the user click New Chat again once it has settled.
    // A simple-mode retry waiting on its backoff timer counts as in flight too:
    // the client is NOT busy in that window, so without _simpleRetryPending the
    // clear below would run and the timer would then send into the fresh chat.
    if (_isAgentRunning || _simpleRetryPending || (_client && _client->isBusy())) {
        abortActiveRequest();
        setStatus(tr("Stopped the running request — click New Chat again to clear"),
                  "notice");
        return;
    }

    // Only ask for confirmation if there are messages in the chat
    if (!_conversationHistory.isEmpty()) {
        QMessageBox msgBox(this);
        msgBox.setIcon(QMessageBox::Question);
        msgBox.setWindowTitle(tr("New Chat"));
        msgBox.setText(tr("Start a new conversation?"));
        msgBox.setInformativeText(tr("This will clear the current chat history and token counters."));
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        if (msgBox.exec() != QMessageBox::Yes)
            return;
    }

    // Flush any pending save for the old conversation before clearing the ID.
    // The history must still be there: doSaveConversation() skips an empty
    // one, so clearing it first dropped a reply that arrived within the save
    // debounce (2 s) before New Chat.
    _saveTimer->stop();
    doSaveConversation();
    _conversationHistory = QJsonArray();
    _entries.clear();
    _conversationId.clear();
    _turns = QJsonArray();
    // Phase 52: image names belong to the conversation that is closed now.
    // Chips still waiting above the input stay - they are part of the draft.
    _attachmentImageNames.clear();
    AiClient::clearLog();

    // Reset token counters
    _lastPromptTokens = 0;
    _lastCompletionTokens = 0;
    _totalPromptTokens = 0;
    _totalCompletionTokens = 0;
    updateTokenLabel();

    // Remove all chat bubbles (keep the stretch at index 0)
    while (_chatLayout->count() > 1) {
        QLayoutItem *item = _chatLayout->takeAt(1);
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }
    // Null the streaming/thought widget pointers (deleted by the loop above)
    // and stop the cursor timer so a later stream delta can't dereference a
    // freed label (MP-02 use-after-free).
    _streamBubble = nullptr;
    _thoughtLabel = nullptr;
    if (_thoughtCursorTimer) _thoughtCursorTimer->stop();
}

void MidiPilotWidget::onSendMessage() {
    // Thin wrapper for the interactive entry points (Send button click,
    // Enter-to-send): they don't care about the verdict. Programmatic callers go
    // through submitPrompt, which needs it (ANALYZE-LATCH-001).
    sendCurrentPrompt();
}

// === Phase 52: attachments ==================================================
// Attaching is never gated by model (owner rule): a file the chosen model
// cannot read comes back as the provider's error. Limits per file and per
// message are ChatAttachments' (set against the providers' request limits).

void MidiPilotWidget::onAttachClicked()
{
    auto settings = AppPaths::settings();
    const QString dir = settings->value(QStringLiteral("MidiPilot/attach_dir")).toString();
    const QStringList files = QFileDialog::getOpenFileNames(
        this, tr("Attach files"), dir,
        tr("Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md "
           "*.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)"));
    if (files.isEmpty())
        return;
    settings->setValue(QStringLiteral("MidiPilot/attach_dir"),
                       QFileInfo(files.first()).absolutePath());
    addAttachmentFiles(files);
}

bool MidiPilotWidget::addAttachment(const ChatAttachments::Attachment &attachment, QString *error)
{
    // The same file twice (same content, same name) is kept once.
    for (const ChatAttachments::Attachment &pending : std::as_const(_pendingAttachments)) {
        if (pending.sha256 == attachment.sha256 && pending.fileName == attachment.fileName)
            return true;
    }
    QList<ChatAttachments::Attachment> next = _pendingAttachments;
    next.append(attachment);
    const QString limit = ChatAttachments::checkMessageLimits(next);
    if (!limit.isEmpty()) {
        *error = limit;
        return false;
    }
    _pendingAttachments.append(attachment);
    return true;
}

void MidiPilotWidget::addAttachmentFiles(const QStringList &paths)
{
    QStringList problems;
    for (const QString &path : paths) {
        const QFileInfo info(path);
        QString error;
        // Pictures the providers do not take directly (BMP, TIFF, ...) are
        // sent as PNG when Qt can read them.
        if (info.isFile()
            && ChatAttachments::kindForFileName(info.fileName()) == ChatAttachments::Kind::Binary) {
            QImageReader reader(path);
            if (reader.canRead()) {
                if (info.size() > 4 * ChatAttachments::kMaxFileBytes) {
                    problems << tr("\"%1\" is too large to attach.").arg(info.fileName());
                    continue;
                }
                const QImage image = reader.read();
                if (!image.isNull()) {
                    addAttachmentImage(image, info.completeBaseName() + QStringLiteral(".png"));
                    continue;
                }
            }
        }
        ChatAttachments::Attachment attachment;
        if (!ChatAttachments::fromFile(path, &attachment, &error)
            || !addAttachment(attachment, &error)) {
            problems << error;
        }
    }
    rebuildAttachmentBar();
    // File names concatenated, never .arg()-substituted.
    if (!problems.isEmpty()) {
        addChatBubble(QStringLiteral("system"),
                      QStringLiteral("\U0001F4CE ") + problems.join(QLatin1Char('\n')));
    }
}

void MidiPilotWidget::addAttachmentImage(const QImage &image, const QString &fileName)
{
    QByteArray bytes;
    QString name = fileName;
    {
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::WriteOnly);
        image.save(&buffer, "PNG");
    }
    if (bytes.size() > ChatAttachments::kMaxFileBytes) {
        // A very large screenshot: JPEG keeps a sheet readable well under the
        // limit. Flattened onto white first - JPEG has no transparency.
        QImage flat(image.size(), QImage::Format_RGB32);
        flat.fill(Qt::white);
        {
            QPainter painter(&flat);
            painter.drawImage(0, 0, image);
        }
        bytes.clear();
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::WriteOnly);
        flat.save(&buffer, "JPG", 90);
        name = QFileInfo(fileName).completeBaseName() + QStringLiteral(".jpg");
    }
    ChatAttachments::Attachment attachment;
    QString error;
    if (!ChatAttachments::fromBytes(name, bytes, &attachment, &error)
        || !addAttachment(attachment, &error)) {
        addChatBubble(QStringLiteral("system"), QStringLiteral("\U0001F4CE ") + error);
    }
    rebuildAttachmentBar();
}

bool MidiPilotWidget::attachFromMimeData(const QMimeData *mime)
{
    // Only while a message can be written: the input is disabled during a
    // request and for a Show-mode viewer.
    if (!mimeCarriesAttachments(mime) || _showModeLocked || !_inputField
        || !_inputField->isEnabled()) {
        return false;
    }
    QStringList files;
    for (const QUrl &url : mime->urls()) {
        if (url.isLocalFile())
            files << url.toLocalFile();
    }
    if (!files.isEmpty()) {
        addAttachmentFiles(files);
        return true;
    }
    const QImage image = qvariant_cast<QImage>(mime->imageData());
    if (image.isNull())
        return false;
    addAttachmentImage(image, QStringLiteral("pasted-image-")
                                  + QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss"))
                                  + QStringLiteral(".png"));
    return true;
}

void MidiPilotWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (mimeCarriesAttachments(event->mimeData()) && !_showModeLocked && _inputField
        && _inputField->isEnabled()) {
        event->acceptProposedAction();
        return;
    }
    QWidget::dragEnterEvent(event);
}

void MidiPilotWidget::dropEvent(QDropEvent *event)
{
    if (attachFromMimeData(event->mimeData())) {
        event->acceptProposedAction();
        return;
    }
    QWidget::dropEvent(event);
}

void MidiPilotWidget::rebuildAttachmentBar()
{
    if (!_attachmentBar || !_attachmentChips || !_attachmentInfo)
        return;
    // Drop the old chips; the trailing stretch stays the last item.
    while (_attachmentChips->count() > 1) {
        QLayoutItem *item = _attachmentChips->takeAt(0);
        if (QWidget *w = item->widget())
            w->deleteLater();
        delete item;
    }

    const bool dark = Appearance::shouldUseDarkMode();
    int tokens = 0;
    for (const ChatAttachments::Attachment &a : std::as_const(_pendingAttachments)) {
        tokens += ChatAttachments::estimateTokens(a);

        QFrame *chip = new QFrame(_attachmentChips->parentWidget());
        chip->setObjectName(QStringLiteral("attachmentChip"));
        chip->setStyleSheet(QStringLiteral("QFrame#attachmentChip { border: 1px solid %1; "
                                           "border-radius: 6px; background: %2; }")
                                .arg(dark ? QStringLiteral("#555555") : QStringLiteral("#C8C8C8"),
                                     dark ? QStringLiteral("#333333") : QStringLiteral("#F4F4F4")));
        QHBoxLayout *row = new QHBoxLayout(chip);
        row->setContentsMargins(4, 2, 2, 2);
        row->setSpacing(4);

        QLabel *icon = new QLabel(chip);
        QPixmap thumb;
        if (a.kind == ChatAttachments::Kind::Image && thumb.loadFromData(a.data)) {
            icon->setPixmap(thumb.scaled(28, 28, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else if (a.kind == ChatAttachments::Kind::Pdf) {
            icon->setText(QStringLiteral("\U0001F4C4"));
        } else if (a.kind == ChatAttachments::Kind::Text) {
            icon->setText(QStringLiteral("\U0001F4DD"));
        } else {
            icon->setText(QStringLiteral("\U0001F4CE"));
        }
        row->addWidget(icon);

        QLabel *name = new QLabel(chip);
        name->setText(name->fontMetrics().elidedText(a.fileName, Qt::ElideMiddle, 150));
        name->setToolTip(a.fileName + QStringLiteral(" - ")
                         + QLocale().formattedDataSize(a.data.size()));
        row->addWidget(name);

        QToolButton *remove = new QToolButton(chip);
        remove->setText(QStringLiteral("✕"));
        remove->setAutoRaise(true);
        remove->setToolTip(tr("Remove"));
        const QString sha = a.sha256;
        const QString fileName = a.fileName;
        connect(remove, &QToolButton::clicked, this, [this, sha, fileName]() {
            for (int i = 0; i < _pendingAttachments.size(); ++i) {
                if (_pendingAttachments.at(i).sha256 == sha
                    && _pendingAttachments.at(i).fileName == fileName) {
                    _pendingAttachments.removeAt(i);
                    break;
                }
            }
            // Deferred: the rebuild deletes the chip this button sits on.
            QTimer::singleShot(0, this, [this]() { rebuildAttachmentBar(); });
        });
        row->addWidget(remove);

        _attachmentChips->insertWidget(_attachmentChips->count() - 1, chip);
    }

    _attachmentBar->setVisible(!_pendingAttachments.isEmpty());
    _attachmentInfo->setText(tokens > 0
        ? tr("≈ %Ln token(s)", nullptr, tokens) : QString());
    _attachmentInfo->setToolTip(tr("Rough estimate for the attachments. In Agent mode the whole "
                                   "conversation, attachments included, is sent again with every "
                                   "step."));
}

bool MidiPilotWidget::sendCurrentPrompt(bool withAttachments) {
    QString text = _inputField->toPlainText().trimmed();
    // Phase 52: the chips go with the message; a message may be attachments
    // only ("what is on this sheet?" can be implied by the picture itself).
    const QList<ChatAttachments::Attachment> attachments =
        withAttachments ? _pendingAttachments : QList<ChatAttachments::Attachment>();
    if (text.isEmpty() && attachments.isEmpty())
        return false;

    if (!_client->isConfigured()) {
        setupSetupPrompt();
        return false;
    }

    // The two refusals below are notices: the request or run they refer to keeps
    // its own animation, they do not start one.
    if (_client->isBusy()) {
        setStatus(tr("Processing..."), "notice");
        return false;
    }

    // SUBMIT-REENTRY-001: during a multi-step agent run the CLIENT is
    // momentarily not busy between steps (AgentRunner spins processEvents
    // while executing tools), so isBusy() alone lets a submit through
    // mid-run - which appends a stray user message, orphans the live steps
    // widget and, via the refused second run's error path, unlocks the
    // input while the real run continues. Ask the RUNNER, not the flag:
    // _isAgentRunning can be stale, isRunning() cannot.
    if (_agentRunner && _agentRunner->isRunning()) {
        setStatus(tr("Agent running..."), "notice");
        return false;
    }

    // Agent-mode pre-flight capability check — if we previously observed that
    // the chosen model has no tool-calling support, don't even try (would just
    // return HTTP 404 again). Surface a friendly bubble and bail out cleanly.
    // ANALYZE-LATCH-001: this refusal deliberately runs BEFORE the clear()
    // below, so the user's draft stays in the box, no user bubble is appended
    // for a message that is never sent, and PR mode captures no snapshot for a
    // run that never starts. Neither currentMode() nor
    // toolsIncapableForCurrentModel() depends on anything computed further down.
    if ((currentMode() == "agent" || currentMode() == "agent_pr" || currentMode() == "creator") &&
        _client->toolsIncapableForCurrentModel()) {
        setStatus(tr("Model does not support tools"), "red");
        // A refusal from the Hugging Face model list has no expiry: it follows
        // the list, so it says that instead of the observation's days.
        if (_client->toolsRefusalFromModelList()) {
            addChatBubble(QStringLiteral("system"),
                tr("⚠ The Hugging Face model list reports no inference provider with tool calling "
                   "for the selected model, so it cannot be used in Agent mode.\n\n"
                   "Pick a different model, or switch this chat to Simple mode.\n\n"
                   "If you believe this model can call tools, choose "
                   "\"Retry tool support for this model\" in the ⚙ menu below. The check is "
                   "made again whenever the model list is refreshed."));
            return false;
        }
        addChatBubble(QStringLiteral("system"),
            tr("⚠ The selected model does not support tool calling and "
               "cannot be used in Agent mode.\n\n"
               "Pick a different model in Settings → AI (look for "
               "tool/function-calling support), or switch this chat "
               "to Simple mode.\n\n"
               "If you believe this model can call tools, choose "
               "\"Retry tool support for this model\" in the ⚙ menu below - "
               "the check is also repeated automatically after %n day(s).", nullptr,
               int(AiClient::toolsIncapableExpiryDays())));
        return false;
    }

#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // Creator mode exists to have the MIDI model write bars, and that is
    // refused during a live collaboration session (the variants placed for
    // listening would reach every peer as edits). Said here, before the
    // clear() below: the draft stays, and no request is spent on a run whose
    // only tool would refuse.
    if (currentMode() == QLatin1String("creator")) {
        const UiText refusal = GeneratorService::instance()->liveSessionRefusal();
        if (!refusal.isEmpty()) {
            setStatus(tr("Not during a live session"), "red");
            addChatBubble(QStringLiteral("system"), refusal.display());
            return false;
        }
    }
#endif

    _inputField->clear();

    // Phase 52: from here on the message is sent, so its attachments leave
    // the chip row. Image parts carry no file name - remember it by content
    // hash for the saved references and the reloaded bubble.
    QStringList attachmentNames;
    for (const ChatAttachments::Attachment &a : attachments) {
        attachmentNames << a.fileName;
        if (a.kind == ChatAttachments::Kind::Image)
            _attachmentImageNames.insert(a.sha256, a.fileName);
    }
    if (!attachments.isEmpty()) {
        _pendingAttachments.clear();
        rebuildAttachmentBar();
    }

    // Add user bubble (file names concatenated - never .arg() on them)
    QString bubbleText = text;
    if (!attachmentNames.isEmpty()) {
        if (!bubbleText.isEmpty())
            bubbleText += QLatin1Char('\n');
        bubbleText += QStringLiteral("\U0001F4CE ") + attachmentNames.join(QStringLiteral(", "));
    }
    addChatBubble("user", bubbleText);

    // Capture context and selected events
    QJsonObject editorState;
    QJsonArray selectedEvents;
    QJsonObject surroundingEvents;
    // Creator mode: the agent only chooses bars, channels and a temperature -
    // the MIDI model reads the notes itself, and write_passage takes the
    // selection and the cursor from the document. Every selected and
    // surrounding event in the message was thousands of tokens per turn that
    // nothing used, sent again with each step and each later turn; a summary
    // of the selection says all the agent decides by.
    QJsonObject selectionSummary;
    const bool creatorContext = currentMode() == QLatin1String("creator");
    if (_file && creatorContext) {
        editorState = EditorContext::captureState(_file, _mainWindow->matrixWidget());
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        selectionSummary = GeneratorTools::selectionSummary(_file);
#endif
    } else if (_file) {
        editorState = EditorContext::captureState(_file, _mainWindow->matrixWidget());
        QList<MidiEvent *> sel = Selection::instance()->selectedEvents();
        if (!sel.isEmpty()) {
            selectedEvents = MidiEventSerializer::serialize(sel, _file);
        }

        // Capture surrounding events (±N measures)
        auto settingsPtr = AppPaths::settings();
        QSettings &settings = *settingsPtr;
        int contextMeasures = settings.value("AI/context_measures", 5).toInt();
        if (contextMeasures > 0) {
            surroundingEvents = EditorContext::captureSurroundingEvents(
                _file, _file->cursorTick(), contextMeasures);

            // Token budget warning: rough estimate ~15 tokens per event
            int totalEvents = surroundingEvents["totalEventCount"].toInt(0);
            if (totalEvents > 500) {
                addChatBubble("system",
                    tr("Note: Sending %1 surrounding events (~%2 tokens). "
                       "Consider reducing the context range in Settings if responses are slow.")
                    .arg(totalEvents).arg(totalEvents * 15));
            }
        }
    }

    // Build the user message with context
    QJsonObject userPayload;
    userPayload["instruction"] = text;
    if (!editorState.isEmpty())
        userPayload["editorState"] = editorState;
    if (!selectedEvents.isEmpty())
        userPayload["selectedEvents"] = selectedEvents;
    if (!selectionSummary.isEmpty())
        userPayload["selection"] = selectionSummary;
    if (!surroundingEvents.isEmpty())
        userPayload["surroundingEvents"] = surroundingEvents;
    // Phase 52: the attached files by name, in part order - image parts carry
    // no name, so this is how the model can refer to "sheet2.png".
    if (!attachmentNames.isEmpty())
        userPayload["attachments"] = QJsonArray::fromStringList(attachmentNames);

    QString fullMessage = QJsonDocument(userPayload).toJson(QJsonDocument::Compact);
    // The message as it goes into the history: the JSON text alone, or with
    // attachments a content-part array (text first, then one part per file).
    const QJsonValue userContent = attachments.isEmpty()
        ? QJsonValue(fullMessage)
        : QJsonValue(ChatAttachments::chatContent(fullMessage, attachments));

    // Begin a fresh per-turn metadata record. resetTurnState() captures
    // the start timestamp, current model/provider/effort and clears the
    // reasoning + steps accumulators. The record is sealed by
    // finalizeTurn() in onAgentFinished/onAgentError or onResponseReceived.
    resetTurnState();

    // Store in conversation history
    ConversationEntry entry;
    entry.role = "user";
    entry.message = text;
    entry.context = editorState;
    entry.timestamp = QDateTime::currentDateTime();
    _entries.append(entry);

    // Add "thinking" indicator (Simple mode only; Agent uses steps widget)

    setStatus(tr("Processing..."), "busy");
    _inputField->setEnabled(false);
    _sendButton->setEnabled(false);
    setConnectionControlsEnabled(false);

    if (currentMode() == "agent" || currentMode() == "agent_pr" || currentMode() == "creator") {
        const bool creator = currentMode() == QLatin1String("creator");
#ifdef MIDIEDITOR_COLLAB_ENABLED
        // PR mode: capture a snapshot of the file before the agent makes
        // any changes. After the agent finishes, we'll diff against this
        // to build a PrReviewDialog so the user can pick which changes to
        // keep / revert.
        if (currentMode() == "agent_pr" && _file) {
            _prModeSnapshotBefore = MidiSnapshot::ofFile(_file);
            _prModeUserMessage = fullMessage;
        }
#endif
        // The tool-capability pre-flight for this mode already ran above, before
        // the input field was cleared (ANALYZE-LATCH-001).

        // Agent Mode: use AgentRunner with tool-calling loop
        // Add user message to history (AgentRunner reads it from there)
        QJsonObject userMsg;
        userMsg["role"] = "user";
        userMsg["content"] = userContent;
        _conversationHistory.append(userMsg);

        // Wrap all tool calls in a single undo action
        _isAgentRunning = true;
        // Phase 28 (editor groups): pin the document this run edits NOW, so that
        // switching tabs while the agent generates can't redirect the applied
        // edits to the wrong file (the apply path reads activeEditFile()).
        _requestGeneration++;
        // The bump orphans any pending simple-mode retry; clear its flag with it,
        // or a later idle Stop still takes the "had work" path and emits a
        // phantom terminal assistantReplied.
        _simpleRetryPending = false;
        _runOriginFile = _file;
        // v2.4.0 cross-tab: seed the run's document bookkeeping. The titles
        // feed the per-step undo records (which tab holds a step's undo) and
        // the run-end multi-document summary; rebindAgentRun() extends them
        // when the agent switches its bind to another tab.
        _runOriginDocTitle = documentTitleForFile(_file);
        _runCurrentDocTitle = _runOriginDocTitle;
        _runStartFile = _file;
        _runDocs.clear();
        if (_file)
            _runDocs.append(_file);
        _sendButton->setVisible(false);
        _stopButton->setVisible(true);

        // Reset the thought label pointer so the next streamReasoningDelta
        // creates a fresh label for THIS request. The previous request's
        // thought label stays in the chat layout as part of history.
        _thoughtLabel = nullptr;
        _thoughtBaseText.clear();
        _thoughtCursorOn = true;

        // Create collapsible steps widget — anchored at the bottom of the
        // chat area (in _agentDockArea) so it stays visible while thoughts
        // and messages scroll above it.
        AgentStepsWidget *stepsWidget = new AgentStepsWidget(_agentDockArea);
        _agentStepsWidget = stepsWidget;
        stepsWidget->contentChanged = [this]() { syncStepsPanelHeight(); };
        _agentDockArea->layout()->addWidget(stepsWidget);
        _agentDockArea->setVisible(true);
        syncStepsPanelHeight();

        _agentRunner->setCreatorMode(creator);
        TaskInstructions::PromptParts prompt;
        prompt.base = EditorContext::agentSystemPrompt();
        prompt.task = _profileStore->chosenTask();
        prompt.fileInstructions = _customFileInstructions;
        _agentRunner->setTaskActive(TaskInstructions::isActive(prompt.task));
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        if (creator) {
            // Creator mode: its own prompt and tools (reading + write_passage);
            // the editing profile, the FFXIV editing rules and the generator
            // guide of the Agent mode do not apply
            prompt.base = CreatorTools::guide();
            _agentRunner->setProfileDisallowsPitchBend(false);
        } else
#endif
        {
        // Phase 29: layer per-model prompt profile (e.g. GPT-5.5 Decisive)
        // on top. resolveForModel returns an empty profile when nothing
        // matches, in which case the base prompt stays unchanged. The base is
        // the already-customised editor prompt, so an append-mode profile
        // adds to the user's custom prompt.
        {
            const PromptProfile pp = _profileStore->resolveForModel(
                _client->provider(), _client->model());
            prompt.modelProfile = pp;
            // Phase 47: the profile can also strip the `pitch_bend` branch
            // from the tool schema for this model. Set unconditionally so a
            // profile change (or a model switch) takes effect on the very
            // next run instead of leaving the previous run's value behind.
            // resolveForModel returns a default-constructed profile when
            // nothing matches; its flag is false, but be explicit.
            _agentRunner->setProfileDisallowsPitchBend(
                !pp.id.isEmpty() && pp.disallowPitchBend);
        }
        if (ffxivMode()) {
            // Detect which optional sections the file needs
            bool hasDrums = false, hasGuitar = false;
            if (_file) {
                static const QStringList drumNames = {"Timpani","Bongo","Bass Drum","Snare Drum","Cymbal"};
                for (int i = 0; i < _file->numTracks(); i++) {
                    QString tn = _file->track(i)->name();
                    if (drumNames.contains(tn)) hasDrums = true;
                    if (tn.startsWith("ElectricGuitar")) hasGuitar = true;
                }
                // Also include if user message mentions them
                if (fullMessage.contains("drum", Qt::CaseInsensitive) ||
                    fullMessage.contains("percussion", Qt::CaseInsensitive))
                    hasDrums = true;
                if (fullMessage.contains("guitar", Qt::CaseInsensitive))
                    hasGuitar = true;
                // New/empty file: include everything
                if (_file->numTracks() <= 1) { hasDrums = true; hasGuitar = true; }
            }
            prompt.modeRules += EditorContext::ffxivContext(hasDrums, hasGuitar);
        }
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        // MidiCreator: the generator tools are in the schema while the user
        // lets AI clients use them. Only a short primer goes into the system
        // prompt - that prompt is sent with every step of every run, and the
        // whole guide in it cost several thousand tokens per step whatever
        // the request was. The agent reads the part it needs with
        // get_midicreator_guide (MCP clients: midi://midicreator-guide).
        // The primer is constant text after the rules, so the part before it
        // stays the same prefix for a provider's prompt cache.
        if (GeneratorService::aiToolsEnabled())
            prompt.modeRules += QStringLiteral("\n\n") + GeneratorTools::primer();
#endif
        } // not the Creator mode
        const QString agentPrompt = TaskInstructions::composePrompt(prompt);

        // Truncate history if approaching context window limit
        QJsonArray historyForApi = truncateHistory(_conversationHistory,
                                                    _client->contextWindowForModel(),
                                                    agentPrompt.length());

        _agentRunner->run(agentPrompt,
                          historyForApi, fullMessage, _file, this);
    } else {
        // Simple Mode: use streaming for incremental text display
        TaskInstructions::PromptParts prompt;
        prompt.base = EditorContext::systemPrompt();
        // Phase 29: per-model prompt profile layered on top.
        prompt.modelProfile = _profileStore->resolveForModel(_client->provider(), _client->model());
        prompt.task = _profileStore->chosenTask();
        prompt.fileInstructions = _customFileInstructions;
        prompt.answerForm = TaskInstructions::AnswerForm::SimpleJson;
        if (ffxivMode()) {
            // Low effort → compact prompt to save tokens
            if (_client->reasoningEffort() == QStringLiteral("low")) {
                prompt.modeRules = EditorContext::ffxivContextCompact();
            } else {
                bool hasDrums = false, hasGuitar = false;
                if (_file) {
                    static const QStringList drumNames = {"Timpani","Bongo","Bass Drum","Snare Drum","Cymbal"};
                    for (int i = 0; i < _file->numTracks(); i++) {
                        QString tn = _file->track(i)->name();
                        if (drumNames.contains(tn)) hasDrums = true;
                        if (tn.startsWith("ElectricGuitar")) hasGuitar = true;
                    }
                    if (fullMessage.contains("drum", Qt::CaseInsensitive) ||
                        fullMessage.contains("percussion", Qt::CaseInsensitive))
                        hasDrums = true;
                    if (fullMessage.contains("guitar", Qt::CaseInsensitive))
                        hasGuitar = true;
                    if (_file->numTracks() <= 1) { hasDrums = true; hasGuitar = true; }
                }
                prompt.modeRules = EditorContext::ffxivContext(hasDrums, hasGuitar);
            }
        }
        const QString simplePrompt = TaskInstructions::composePrompt(prompt);

        // Truncate history if approaching context window limit
        QJsonArray historyForApi = truncateHistory(_conversationHistory,
                                                    _client->contextWindowForModel(),
                                                    simplePrompt.length());

        // Phase 28 (editor groups): pin the edit target for simple mode too, so a
        // tab switch during the streaming request can't redirect the applied edit.
        // Bumping the generation invalidates any retry still pending from a prior
        // request so it can't fire after this new send - clear its flag here too,
        // the orphaned timer never reaches the line that would clear it.
        _requestGeneration++;
        _simpleRetryPending = false;
        _runOriginFile = _file;
        _client->sendStreamingRequest(simplePrompt,
                                       historyForApi, userContent);
        // Give simple mode a Stop affordance too — mirror the agent path's
        // send→stop button swap so a stalled streaming request is always
        // recoverable without resorting to New Chat (BUG-MIDIPILOT-001).
        _sendButton->setVisible(false);
        _stopButton->setVisible(true);
        // Stash for self-healing retry on transient errors.
        _lastSimpleSystemPrompt = simplePrompt;
        _lastSimpleHistory = historyForApi;
        _lastSimpleMessage = userContent;
        _simpleRetryCount = 0;
        auto _retrySettingsPtr = AppPaths::settings();
        QSettings &_retrySettings = *_retrySettingsPtr;
        _simpleMaxRetries = _retrySettings.value(QStringLiteral("AI/simple_max_retries"), 3).toInt();
        if (_simpleMaxRetries < 0) _simpleMaxRetries = 0;
        if (_simpleMaxRetries > 10) _simpleMaxRetries = 10;
        // Add user message to history AFTER constructing the request
        QJsonObject userMsg;
        userMsg["role"] = "user";
        userMsg["content"] = userContent;
        _conversationHistory.append(userMsg);
    }

    // Both branches above handed the request to _agentRunner / _client, so a
    // terminal signal (agentFinished/agentError, responseReceived/errorOccurred,
    // or the abort path's stopped notice) is guaranteed to follow. Only here may
    // a caller latch on assistantReplied (ANALYZE-LATCH-001).
    return true;
}

void MidiPilotWidget::endThought() {
    // The shown thoughts stay as history; the next answer gets its own label.
    if (_thoughtCursorTimer) _thoughtCursorTimer->stop();
    if (_thoughtLabel) _thoughtLabel->setText(_thoughtBaseText);
    _thoughtLabel = nullptr;
    _thoughtBaseText.clear();
}

void MidiPilotWidget::onResponseReceived(const QString &content, const QJsonObject &fullResponse) {
    // Agent mode routes AiClient signals through AgentRunner — ignore them
    // here. But cross-check the runner's REAL state: if _isAgentRunning is
    // stale-true (a terminal agent signal was missed) a genuine simple-mode
    // response would otherwise be swallowed forever, leaving the input
    // permanently disabled (BUG-MIDIPILOT-001). Recover from the stale flag.
    if (_isAgentRunning) {
        if (_agentRunner && _agentRunner->isRunning()) return;
        _isAgentRunning = false;  // stale — fall through and handle normally
    }

    endThought();

    // Successful response — reset the simple-mode self-healing retry counter.
    _simpleRetryCount = 0;
    _lastSimpleMessage = QJsonValue(QJsonValue::Undefined);

    // Phase 46: external listeners (the playability dialog mirrors the
    // answer to a check it submitted) get the final text of every reply.
    emit assistantReplied(content);

    // Extract token usage
    QJsonObject usage = fullResponse["usage"].toObject();
    if (!usage.isEmpty()) {
        _lastPromptTokens = usage["prompt_tokens"].toInt();
        _lastCompletionTokens = usage["completion_tokens"].toInt();
        _totalPromptTokens += _lastPromptTokens;
        _totalCompletionTokens += _lastCompletionTokens;
        updateTokenLabel();
    }

    setStatus(tr("Ready"), "green");
    // Phase 9.9c: respect the Show-mode viewer lock when re-enabling.
    _inputField->setEnabled(!_showModeLocked);
    _sendButton->setEnabled(!_showModeLocked);
    setConnectionControlsEnabled(true);
    // Restore the send/stop button swap from the simple-mode send path
    // (BUG-MIDIPILOT-001). No-op for agent mode (already handled there).
    _sendButton->setVisible(true);
    _stopButton->setVisible(false);

    // Append assistant message to conversation history
    QJsonObject assistantMsg;
    assistantMsg["role"] = "assistant";
    assistantMsg["content"] = content;
    _conversationHistory.append(assistantMsg);

    finalizeTurn(content, QStringLiteral("ok"));

    // Strip markdown JSON fencing if present (```json ... ```)
    QString cleaned = content.trimmed();
    if (cleaned.startsWith(QStringLiteral("```"))) {
        int firstNewline = cleaned.indexOf('\n');
        int lastFence = cleaned.lastIndexOf(QStringLiteral("```"));
        if (firstNewline >= 0 && lastFence > firstNewline) {
            cleaned = cleaned.mid(firstNewline + 1, lastFence - firstNewline - 1).trimmed();
        }
    }

    // Phase 28 (editor groups): simple mode applies the edit HERE, after a
    // possible tab switch. Pin the apply target to the document the request was
    // sent against (captured in _runOriginFile) for the duration of the dispatch,
    // then clear it so a later MCP/manual edit follows the live _file again.
    _applyTargetFile = _runOriginFile ? _runOriginFile : _file;

    // Try to parse as JSON action response
    QJsonDocument doc = QJsonDocument::fromJson(cleaned.toUtf8());
    if (doc.isObject()) {
        QJsonObject response = doc.object();

        // Multi-action support: { "actions": [...], "explanation": "..." }
        if (response.contains("actions") && response["actions"].isArray()) {
            QJsonArray actions = response["actions"].toArray();
            QString overallExplanation = response["explanation"].toString();
            QStringList stepResults;

            for (int i = 0; i < actions.size(); i++) {
                QJsonObject actionObj = actions[i].toObject();
                QString stepExplanation = actionObj["explanation"].toString();
                dispatchAction(actionObj, true);
                if (!stepExplanation.isEmpty()) {
                    stepResults << stepExplanation;
                }
            }

            // Show combined explanation
            QString displayText = overallExplanation;
            if (displayText.isEmpty() && !stepResults.isEmpty()) {
                displayText = stepResults.join("\n");
            } else if (!stepResults.isEmpty()) {
                displayText += "\n" + stepResults.join("\n");
            }
            addChatBubble("assistant", displayText.isEmpty() ? tr("Actions applied.") : displayText);

        } else if (response.contains("action")) {
            // Single action (existing behavior)
            QString action = response["action"].toString();
            QString explanation = response["explanation"].toString();
            QJsonObject result = dispatchAction(response, true);
            if (!result.isEmpty()) {
                if (action == "info") {
                    addChatBubble("assistant", explanation);
                } else if (action == "error") {
                    addChatBubble("assistant", tr("Error: %1").arg(explanation));
                } else {
                    addChatBubble("assistant", explanation.isEmpty() ? tr("Done.") : explanation);
                }
            } else {
                addChatBubble("assistant", content);
            }
        } else {
            // Fallback: treat as plain text
            addChatBubble("assistant", content);
        }
    } else {
        // JSON parse failed — might be truncated output
        if (content.length() > 500 && !content.trimmed().endsWith('}')) {
            addChatBubble("assistant",
                QString::fromUtf8("\xe2\x9a\xa0 ")
                    //: the bubble shows Markdown: keep the ** around the mode name
                    + tr("Response was truncated (output too large for Simple mode). "
                         "Switch to **Agent** mode for complex compositions — it handles "
                         "multi-step work like creating 8-track FFXIV songs."));
        } else {
            addChatBubble("assistant", content);
        }
    }
    // The simple-mode edit (if any) has been applied - release both the scoped
    // apply target and the request-origin pin.
    _applyTargetFile = nullptr;
    _runOriginFile = nullptr;

    // Store entry
    ConversationEntry entry;
    entry.role = "assistant";
    entry.message = content;
    entry.timestamp = QDateTime::currentDateTime();
    _entries.append(entry);

    scheduleSave();
    refreshContext();
    schedulePendingConnectionReload();
}

void MidiPilotWidget::onStreamDelta(const QString &text) {
    // Ignore during Agent mode
    if (_isAgentRunning) return;

    // On first delta, detect if the response is a JSON action so we can
    // render it in a subdued monospace "composing" bubble (vs. a regular
    // text bubble for natural-language replies). Either way we now show
    // live streaming feedback — matching agent-mode parity.
    if (!_streamBubble) {
        QString trimmed = text.trimmed();
        bool looksJson = trimmed.startsWith('{')
                      || trimmed.startsWith('[')
                      || trimmed.startsWith("```");
        _streamIsJson = looksJson;

        bool dark = Appearance::shouldUseDarkMode();
        _streamBubble = new QLabel(_chatContainer);
        _streamBubble->setWordWrap(true);
        // For non-JSON streamed text we want Markdown rendering. The JSON
        // branch below replaces the styling but keeps the format flag so the
        // raw payload is still shown verbatim if needed (it is hidden via
        // styling anyway and replaced on completion).
        _streamBubble->setTextFormat(looksJson ? Qt::PlainText : Qt::MarkdownText);
        if (looksJson) {
            // Subdued "preparing action" indicator — JSON payload is NOT
            // shown to the user; the parsed action result replaces this
            // bubble in onStreamFinished.
            _streamBubble->setStyleSheet(
                QString("background-color: %1; color: %2; padding: 6px 10px; "
                        "border-radius: 8px; font-size: 12px; margin-right: 40px; "
                        "font-style: italic; border-left: 2px solid %3;")
                    .arg(dark ? "#1E1E1E" : "#F0F0F0",
                         dark ? "#888"    : "#666",
                         dark ? "#444"    : "#CCC"));
            _streamBubble->setText(QStringLiteral("⚙ ") + tr("Composing actions…"));
        } else {
            _streamBubble->setStyleSheet(
                QString("background-color: %1; color: %2; padding: 10px 14px; "
                        "border-radius: 12px; font-size: 13px; margin-right: 40px;")
                    .arg(dark ? "#2A2A2A" : "#F5F5F0",
                         dark ? "#DDD" : "#333"));
        }
        _chatLayout->addWidget(_streamBubble);
    }

    if (!_streamBubble) return;

    if (_streamIsJson) {
        // JSON action mode — keep static "Composing actions…" indicator,
        // do NOT leak raw payload into the chat.
    } else {
        _streamBubble->setText(_streamBubble->text() + text);
    }

    // Auto-scroll to bottom
    QTimer::singleShot(10, this, [this]() {
        _chatScroll->verticalScrollBar()->setValue(
            _chatScroll->verticalScrollBar()->maximum());
    });
}

void MidiPilotWidget::onStreamFinished(const QString &fullContent, const QJsonObject &fullResponse) {
    if (_isAgentRunning) return;

    // Reset streaming state
    _streamIsJson = false;

    // Remove the streaming bubble — we'll replace it with a proper chat bubble
    if (_streamBubble) {
        _chatLayout->removeWidget(_streamBubble);
        _streamBubble->deleteLater();
        _streamBubble = nullptr;
    }

    // Delegate to the same response-processing logic as non-streamed responses
    onResponseReceived(fullContent, fullResponse);
}

void MidiPilotWidget::onErrorOccurred(const AiError &error) {
    // Same stale-flag guard as onResponseReceived (BUG-MIDIPILOT-001):
    // a missed terminal agent signal must not make a real simple-mode
    // error vanish, leaving the UI stuck in "Processing…".
    if (_isAgentRunning) {
        if (_agentRunner && _agentRunner->isRunning()) return;
        _isAgentRunning = false;  // stale — fall through and surface it
    }

    endThought();

    // Reset streaming state
    _streamIsJson = false;

    // Clean up streaming bubble if active
    if (_streamBubble) {
        _chatLayout->removeWidget(_streamBubble);
        _streamBubble->deleteLater();
        _streamBubble = nullptr;
    }

    // Self-healing retry for simple mode — the agent's classification by kind
    // (AiErrors::replayable): malformed/empty/token limit/network. We retry by
    // replaying the stashed request with exponential backoff. Not replayed: a
    // tool call that did not parse (TOOLJSON-500 - simple mode has no
    // corrective hint, so a replay reproduces it at the price of another full
    // generation) and a terminal error (a ChatGPT plan error, whose replay
    // would only spend more of the plan; AiClient already retried the
    // transient plan errors).
    const QString errorMessage = error.message.display();

    // A pending message is a string or (with attachments) a part array; a
    // default-constructed value is Null, a cleared one Undefined.
    const bool hasRetryMessage = _lastSimpleMessage.isString() || _lastSimpleMessage.isArray();
    if (hasRetryMessage
        && _simpleRetryCount < _simpleMaxRetries
        && AiErrors::replayable(error)) {
        _simpleRetryCount++;
        QString shortReason = errorMessage;
        if (shortReason.length() > 160) shortReason = shortReason.left(157) + QStringLiteral("...");
        //: %1 = attempt, %2 = most attempts, %3 = the error
        addChatBubble(QStringLiteral("system"),
                      QString::fromUtf8("\u26A0 ")
                          + tr("Self-healing retry %1/%2: %3")
                                .arg(QString::number(_simpleRetryCount), QString::number(_simpleMaxRetries),
                                     shortReason));
        setStatus(tr("Retrying (%1/%2)...").arg(_simpleRetryCount).arg(_simpleMaxRetries), "busy");

        // Remove the user message we appended on the original send so
        // the replay doesn't double-append it.
        if (!_conversationHistory.isEmpty()) {
            QJsonObject last = _conversationHistory.last().toObject();
            if (last.value(QStringLiteral("role")).toString() == QStringLiteral("user")
                && last.value(QStringLiteral("content")) == _lastSimpleMessage) {
                _conversationHistory.removeLast();
            }
        }

        int delayMs = qMin(4000, 500 * (1 << (_simpleRetryCount - 1)));
        QString sysP = _lastSimpleSystemPrompt;
        QJsonArray hist = _lastSimpleHistory;
        QJsonValue msg = _lastSimpleMessage;
        // Phase 28: pin the retry to this request's generation + origin document so
        // a Stop / tab-close / new send during the backoff invalidates it, and a tab
        // switch during the backoff still applies the edit to the origin document.
        const quint64 gen = _requestGeneration;
        MidiFile *origin = _runOriginFile;
        _simpleRetryPending = true;
        QTimer::singleShot(delayMs, this, [this, sysP, hist, msg, gen, origin]() {
            if (gen != _requestGeneration) {
                return; // aborted, superseded by a new send, or the origin tab was closed
            }
            _simpleRetryPending = false;
            _runOriginFile = origin; // re-pin (covers a tab switch during the backoff)
            _client->sendStreamingRequest(sysP, hist, msg);
            QJsonObject userMsg;
            userMsg["role"] = "user";
            userMsg["content"] = msg;
            _conversationHistory.append(userMsg);
        });
        return;
    }

    setStatus(tr("Error"), "red");
    // Phase 9.9c: respect the Show-mode viewer lock when re-enabling.
    _inputField->setEnabled(!_showModeLocked);
    _sendButton->setEnabled(!_showModeLocked);
    setConnectionControlsEnabled(true);
    // Restore send/stop swap (BUG-MIDIPILOT-001).
    _sendButton->setVisible(true);
    _stopButton->setVisible(false);

    QString surfaced = errorMessage;
    if (_simpleRetryCount > 0)
        surfaced = tr("%1 (after %n retry attempt(s))", nullptr, _simpleRetryCount).arg(errorMessage);
    addChatBubble("system", tr("Error: %1").arg(surfaced));
    dropRefusedAttachments(error);
    // ANALYZE-LATCH-001: listeners waiting for the turn's outcome (the
    // playability workbench) must hear the terminal error too, or they wait
    // forever and mis-attribute the NEXT unrelated reply as theirs.
    emit assistantReplied(tr("MidiPilot request failed: %1").arg(surfaced));
    _simpleRetryCount = 0;
    _lastSimpleMessage = QJsonValue(QJsonValue::Undefined);
    // Phase 28: release the request-origin pin symmetrically with the other
    // terminal handlers (onResponseReceived / onAgentFinished / onAgentError) so
    // isAgentRunningOn() doesn't keep reporting a phantom run after a dead request.
    _runOriginFile = nullptr;
    flushPendingPlanBanner();
    schedulePendingConnectionReload();
}

void MidiPilotWidget::onSettingsClicked() {
    // Both entry points (setup-prompt button, gear menu "MidiPilot Settings...")
    // ask for MidiPilot's settings by name - land on that page, not on Midi I/O.
    _mainWindow->openConfigOnMidiPilotTab();
}

void MidiPilotWidget::onSettingsChanged() {
    // The client is SHARED by the running request: reloading it now would send the
    // rest of an agent run (or a pending retry) to another model, endpoint or
    // billing account - ChatGPT plan vs API key included. The change is applied
    // when the request ends (schedulePendingConnectionReload in every terminal
    // handler). AgentRunner's own mid-run provider check stays as a backstop.
    if (MidiPilotAuth::shouldDeferConnectionReload(
            _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
            _simpleRetryPending)) {
        if (!_pendingConnectionReload) {
            _pendingConnectionReload = true;
            addChatBubble(QStringLiteral("system"),
                          tr("Connection change applies to your next request."));
        }
        return;
    }
    reloadConnectionNow();
}

void MidiPilotWidget::schedulePendingConnectionReload() {
    if (!_pendingConnectionReload)
        return;
    // Queued: a terminal handler can run while the runner still reports itself
    // running (its signal is emitted from inside the run); re-checked then.
    QTimer::singleShot(0, this, [this]() {
        if (!_pendingConnectionReload || !_client)
            return;
        if (MidiPilotAuth::shouldDeferConnectionReload(
                _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
                _simpleRetryPending)) {
            return; // a new request started in between; its end applies it
        }
        _pendingConnectionReload = false;
        reloadConnectionNow();
    });
}

void MidiPilotWidget::reloadConnectionNow() {
    _pendingConnectionReload = false;
    _client->reloadSettings();
    // The connection was changed somewhere else (the settings dialog, a file
    // preset, a profile applied from here): the footer's local selection state
    // no longer speaks for it, so this is the one runtime moment where it is
    // derived again - from the validated hint the other side wrote.
    deriveProfileIntentFromHint();
    setupSetupPrompt();
}

QString MidiPilotWidget::currentMode() const {
    return _modeCombo->currentData().toString();
}

bool MidiPilotWidget::ffxivMode() const {
    return _ffxivCheck->isChecked();
}

void MidiPilotWidget::refillTaskCombo() {
    const QSignalBlocker block(_taskCombo);
    const QString chosen = _profileStore->chosenTask().id;
    _taskCombo->clear();
    _taskCombo->addItem(tr("Task: None"), QString());
    const QList<PromptProfile> tasks = _profileStore->tasks();
    for (const PromptProfile &task : tasks) {
        const QString name = task.name.isEmpty() ? tr("(unnamed)") : task.name;
        _taskCombo->addItem(name, task.id);
        _taskCombo->setItemData(_taskCombo->count() - 1, name, Qt::ToolTipRole);
    }
    _taskCombo->insertSeparator(_taskCombo->count());
    _taskCombo->addItem(tr("Prompt Profiles…")); // no item data: opens the dialog
    _taskCombo->setCurrentIndex(qMax(0, _taskCombo->findData(chosen)));

    QString tip = tr("Task: instructions you write once for a recurring job. Choose one, and from then on\n"
                     "a short request is enough - MidiPilot and connected MCP clients know the rest.\n"
                     "Applies from the next message.");
    if (!chosen.isEmpty())
        tip = _taskCombo->currentText() + QStringLiteral("\n\n") + tip;
    _taskCombo->setToolTip(tip);
}

void MidiPilotWidget::onTaskActivated(int index) {
    const QVariant id = _taskCombo->itemData(index);
    if (id.isValid()) {
        _profileStore->setChosenTask(id.toString());
        return;
    }
    refillTaskCombo(); // the entry is no choice: show the current one again
    PromptProfilesDialog dlg(_profileStore, this);
    dlg.exec();
}

void MidiPilotWidget::setFfxivMode(bool enabled) {
    if (!_ffxivCheck) return;
    // setChecked only fires toggled() on an actual change; when the mode is
    // already right, settings and clients are in sync and nothing happens.
    _ffxivCheck->setChecked(enabled);
}

void MidiPilotWidget::updateTokenLabel() {
    int lastTotal = _lastPromptTokens + _lastCompletionTokens;
    int sessionTotal = _totalPromptTokens + _totalCompletionTokens;
    if (sessionTotal == 0) {
        _tokenLabel->clear();
    } else {
        QString limitStr;
        if (_client->maxTokensEnabled()) {
            int limit = _client->maxTokensLimit();
            limitStr = QString(" [%1%2]")
                .arg(limit >= 1000 ? QString::number(limit / 1000.0, 'f', 1) + "k"
                                   : QString::number(limit))
                .arg(QString::fromUtf8(" \xE2\x9C\x82")); // ✂
        }

        // Show context window usage
        int ctxWindow = _client->contextWindowForModel();
        QString ctxStr;
        if (ctxWindow > 0 && _lastPromptTokens > 0) {
            QString ctxLabel = ctxWindow >= 1000000
                ? QString::number(ctxWindow / 1000000.0, 'f', 0) + "M"
                : (ctxWindow >= 1000
                    ? QString::number(ctxWindow / 1000.0, 'f', 0) + "k"
                    : QString::number(ctxWindow));
            ctxStr = QStringLiteral(" / ") + ctxLabel;
        }

        _tokenLabel->setText(QString("%1 | %2%3%4%5")
            .arg(lastTotal)
            .arg(sessionTotal >= 1000 ? QString::number(sessionTotal / 1000.0, 'f', 1) + "k"
                                      : QString::number(sessionTotal))
            .arg(QString::fromUtf8(" \xF0\x9F\x94\xA5")) // 🔥
            .arg(ctxStr)
            .arg(limitStr));

        // Yellow warning when approaching context limit
        double ratio = static_cast<double>(_lastPromptTokens) / ctxWindow;
        if (ratio > 0.8)
            _tokenLabel->setStyleSheet("font-size: 10px; color: #CC9900; font-weight: bold;");
        else
            _tokenLabel->setStyleSheet("font-size: 10px; color: #888;");
    }
}

MidiFile *MidiPilotWidget::activeEditFile() const {
    // The apply target is set in a tight scope around each dispatch (see
    // setApplyTarget): the document the request was made against, even if the
    // user switched tabs mid-request. Outside an apply it is null, so edits fall
    // back to the live _file - this is what keeps a finished MidiPilot run from
    // hijacking a later MCP/manual edit.
    return _applyTargetFile ? _applyTargetFile : _file;
}

void MidiPilotWidget::setApplyTarget(MidiFile *f) {
    _applyTargetFile = f;
}

Selection *MidiPilotWidget::activeEditSelection() const {
    MidiFile *f = activeEditFile();
    Selection *s = f ? Selection::forFile(f) : nullptr;
    // Never null: outside a run forFile(_file) == instance(); during a run the
    // origin always has a retained selection. Fall back defensively.
    return s ? s : Selection::instance();
}

bool MidiPilotWidget::isAgentRunning() const {
    return _isAgentRunning;
}

bool MidiPilotWidget::isAgentRunningOn(MidiFile *f) const {
    // True if an in-flight request (agent or simple) was started against f -
    // or, v2.4.0, re-bound onto f by an intercepted switch_document
    // (rebindAgentRun moves _runOriginFile with the run's current target).
    return f && _runOriginFile == f;
}

MidiFile *MidiPilotWidget::documentFileByListIndex(int index) const {
    return _mainWindow ? _mainWindow->documentFileByListIndex(index) : nullptr;
}

QString MidiPilotWidget::documentTitleForFile(MidiFile *f) const {
    if (!_mainWindow || !f)
        return QString();
    // The list JSON carries titles but no pointers; resolve each listed index
    // back to its file via the SAME flattening and match on identity. Open
    // documents number in the tens at most, so the quadratic scan is fine.
    const QJsonArray docs = _mainWindow->listOpenDocumentsJson();
    for (const QJsonValue &v : docs) {
        const QJsonObject o = v.toObject();
        const int idx = o.value(QStringLiteral("index")).toInt(-1);
        if (idx >= 0 && _mainWindow->documentFileByListIndex(idx) == f)
            return o.value(QStringLiteral("title")).toString();
    }
    return QString();
}

void MidiPilotWidget::rebindAgentRun(MidiFile *target, const QString &title) {
    // Only a live agent run has a bind to move. AgentRunner's intercept is
    // the sole caller and runs strictly inside processToolCalls, but guard
    // anyway - a stray call outside a run must not plant a stale
    // _runOriginFile that would misdirect closeDocumentFile's abort check.
    if (!_isAgentRunning || !target)
        return;

    // The closed-mid-run guard now watches the NEW target: closing ITS tab
    // aborts the run (MainWindow::closeDocumentFile -> isAgentRunningOn),
    // while closing the ORIGINAL document no longer does - the run continues
    // on its current target and this panel-wide chat stays where it is.
    _runOriginFile = target;

    // Per-step undo bookkeeping: every step completed from now on records
    // this title (see onAgentStepCompleted) so the user can tell which tab's
    // Protocol holds a step's undo entry.
    _runCurrentDocTitle = title;
    if (!_runDocs.contains(target))
        _runDocs.append(target);

    // The unmissable, chat-visible announcement (same addChatBubble("system")
    // channel as TOOLFAIL-SILENT-001). Title CONCATENATED, never
    // .arg()-substituted - it comes from a file name and could contain '%N'.
    //: %1 = the title of the tab (twice)
    addChatBubble(QStringLiteral("system"),
                  QString::fromUtf8("\u21C4 ")
                      + tr("Switched to '%1' — the agent now reads and edits that tab. The view "
                           "stays here; from now on its edits (and their undo steps) are in '%1'.")
                            .arg(MainWindow::documentTitleDisplay(title))); // the tab bar's name of the English title
}

QStringList MidiPilotWidget::runDocumentLabels() const {
    // The titles as the tab bar shows them (the list titles are English);
    // empty stays empty: the document is not listed any more.
    QStringList titles;
    for (MidiFile *f : _runDocs) {
        const QString title = documentTitleForFile(f);
        titles << (title.isEmpty() ? QString() : MainWindow::documentTitleDisplay(title));
    }
    QStringList out;
    for (int i = 0; i < _runDocs.size(); ++i) {
        QString label = titles.at(i);
        if (label.isEmpty()) {
            // Not listed any more (closed between switch and summary; the
            // pointer was dropped by forgetDocument, never dereference it).
            out << tr("(closed document)");
            continue;
        }
        // The same title twice: add the folder so the two can be told apart.
        if (titles.count(label) > 1) {
            const QString path = _runDocs.at(i)->path();
            const QString dir = path.isEmpty() ? QString() : QFileInfo(path).dir().dirName();
            if (!dir.isEmpty())
                label += QStringLiteral(" (") + dir + QLatin1Char(')');
        }
        out << label;
    }
    return out;
}

void MidiPilotWidget::forgetDocument(MidiFile *f) {
    if (!f)
        return;
    _runDocs.removeAll(f);
    if (_runStartFile == f)
        _runStartFile = nullptr;
}

QJsonObject MidiPilotWidget::executeAction(const QJsonObject &actionObj) {
    return dispatchAction(actionObj, false);
}

void MidiPilotWidget::onModeChanged(int index) {
    Q_UNUSED(index);
    auto settingsPtr = AppPaths::settings();
    QSettings &settings = *settingsPtr;
    settings.setValue("AI/mode", currentMode());

    // If there's an active conversation, start a new chat
    if (!_conversationHistory.isEmpty()) {
        onNewChat();
    }
}

void MidiPilotWidget::onModelComboChanged(int index) {
    Q_UNUSED(index);
    // Read-only combo: every real entry carries the model id as item data; only
    // the Ollama "(refresh...)" placeholder has an empty id. Use the id only —
    // never the visible label (which may be a size badge or the placeholder),
    // so a bogus model name can't reach the API.
    QString model = _modelCombo->currentData().toString();
    if (!model.isEmpty()) {
        _client->setModel(model);
        _effortCombo->setVisible(_client->takesReasoningEffort());
    }
    // Keep the tooltip in sync so the full label is reachable when it elides.
    _modelCombo->setToolTip(_modelCombo->currentText());
    // Phase 50: a hand-picked model may leave the active provider profile - the
    // ENDPOINT is unchanged, so the entry stays, but the tooltip is re-derived.
    syncProviderComboSelection();
    // On the plan, a picked model is the last missing piece of the configuration
    // (the sign-in needs no key) - let the setup prompt give way to the chat.
    if (AiProviderIds::isChatGpt(_client->provider())
        && _setupWidget->isVisible() == _client->isConfigured()) {
        setupSetupPrompt();
    }
}

void MidiPilotWidget::selectFooterModel(const QString &modelId) {
    if (!_modelCombo)
        return;
    int idx = _modelCombo->findData(modelId);
    if (idx < 0 && !modelId.isEmpty()) {
        // Not in the cached list (a custom or per-file model). Add it so the
        // read-only combo can still display and select it — the data is the raw
        // id (no badge), so it is sent to the API unchanged.
        _modelCombo->addItem(modelId, modelId);
        idx = _modelCombo->count() - 1;
    }
    if (idx >= 0)
        _modelCombo->setCurrentIndex(idx);
    _modelCombo->setToolTip(_modelCombo->currentText());
}

void MidiPilotWidget::onProviderComboChanged(int index) {
    Q_UNUSED(index);
    // A stored-profile entry is not a new provider id: it resolves to provider
    // "custom" plus that profile's URL, key and model, and it goes through the
    // shared apply path (the one the file presets use too).
    const QString profileName = currentProviderComboProfile();
    if (!profileName.isEmpty()) {
        // Sets the selection state to Profile(name) and the global hint with it
        // (ProviderProfileStore::apply writes the hint).
        applyProviderProfileByName(profileName);
        return;
    }

    QString provider = _providerCombo->currentData().toString();
    if (provider.isEmpty()) {
        // The separator between the fixed providers and the profiles - not a
        // configuration; put the selection back where it belongs.
        syncProviderComboSelection();
        return;
    }

    // The one OpenAI entry stands for both auth modes: it comes back in the mode
    // the user chose last (the auth combo next to it switches between them).
    provider = MidiPilotAuth::providerIdForEntry(
        provider, AiProviderIds::lastOpenAiMode(AppPaths::settings().get()));
    switchToProvider(provider);
}

void MidiPilotWidget::switchToProvider(const QString &providerId) {
    const QString provider = providerId;
    if (provider.isEmpty() || !_client)
        return;

    // The state we are LEAVING - captured before the line below drops it,
    // because the key rule needs to know whether the active key is a profile's.
    const QString leavingProfile = validatedProfileIntent();

    // A FIXED entry is an explicit statement: the connection is this provider,
    // not the profile that also points at it. The local state says so, and the
    // GLOBAL hint has to be cleared as well - it is what the settings page and
    // a later footer startup derive from, and leaving the abandoned profile's
    // name there would resurrect it on the next dialog opening.
    _selectedProviderProfile.clear();
    ProviderProfileStore::setActiveProfileHint(QString());

    // Save current API key for the old provider. The footer has no key field to
    // clear, so "the user emptied this on purpose" cannot happen here - an empty
    // active key always leaves the memory alone (KeyMemoryAction::Keep). And a
    // key that is the LEFT PROFILE's belongs to that profile, not to the
    // provider: writing it into AI/api_key/<provider> replaced the user's own
    // key for the plain entry, and on Custom it handed a profile's token to the
    // next ad-hoc endpoint.
    QString oldProvider = _client->provider();
    const QString previousModel = _client->model();
    // The plan holds no key (AI/api_key is empty while it is active), so there is
    // nothing to remember when leaving it - and nothing may ever be filed under
    // AI/api_key/chatgpt.
    if (!oldProvider.isEmpty() && oldProvider != provider
        && !AiProviderIds::isChatGpt(oldProvider)) {
        auto settingsPtr = AppPaths::settings();
        QSettings &settings = *settingsPtr;
        QString currentKey = settings.value("AI/api_key").toString();
        const bool keyIsTheProfiles =
            !leavingProfile.isEmpty()
            && ProviderProfileStore::apiKeyFor(leavingProfile).trimmed()
                   == currentKey.trimmed();
        if (ProviderProfileStore::keyMemoryActionOnLeave(currentKey, false,
                                                         keyIsTheProfiles)
            == ProviderProfileStore::KeyMemoryAction::Store) {
            settings.setValue(QString("AI/api_key/%1").arg(oldProvider), currentKey);
        }
    }

    // Set new provider and its default base URL
    _client->setProvider(provider);
    const QMap<QString, QString> &defaultUrls = builtInBaseUrls();
    if (provider == "ollama") {
        // Local server: default to the standard endpoint but keep a user-set
        // local URL (e.g. a different host/port configured in Settings).
        const QString cur = _client->apiBaseUrl().trimmed();
        const bool isCloudDefault = (cur.isEmpty()
            || cur == defaultUrls.value("openai")
            || cur == defaultUrls.value("openrouter")
            || cur == defaultUrls.value("gemini")
            || cur == defaultUrls.value("anthropic")
            || cur == HuggingFace::apiBaseUrl());
        _client->setApiBaseUrl(isCloudDefault ? defaultUrls.value("ollama") : cur);
    } else if (provider == "custom") {
        // Fully user-defined - keep the configured endpoint. Correct HERE
        // because the footer only offers this entry while the live URL already
        // IS the ad-hoc one (hasAdHocCustomEndpoint gates it); the settings
        // page, whose Custom entry is always offered, instead loads the
        // remembered ad-hoc endpoint. The footer used to fall back to the
        // OpenAI default here and silently threw the custom URL away.
    } else {
        _client->setApiBaseUrl(defaultUrls.value(provider, "https://api.openai.com/v1"));
    }

    // Load API key for the new provider. The base URL above is already the one
    // that will be in force, so a remembered CUSTOM key is only re-attached when
    // the endpoint is not a server on this machine - otherwise switching away
    // from an ad-hoc local endpoint and back would put a remembered cloud token
    // into that local server's Authorization header.
    auto settingsPtr = AppPaths::settings();
    QSettings &settings = *settingsPtr;
    if (AiProviderIds::isChatGpt(provider)) {
        // The plan authenticates with the signed-in account's access token, which
        // never lives in the settings. The OpenAI key stays in AI/api_key/openai,
        // so switching back finds it (both modes configured at once).
        settings.setValue("AI/api_key", QString());
    } else {
        const QString rememberedKey =
            settings.value(QString("AI/api_key/%1").arg(provider)).toString();
        const QString newKey = ProviderProfileStore::keyMemoryOnEnter(
            provider, rememberedKey,
            AiClient::providerRequiresKey(provider, _client->apiBaseUrl()),
            _client->apiBaseUrl());
        settings.setValue("AI/api_key", newKey);
    }
    // The OpenAI entry comes back in the mode used last (Settings reads it too).
    AiProviderIds::rememberOpenAiMode(&settings, provider);

    // Repopulate model list. Between the two OpenAI modes the same model usually
    // exists in both lists - keep it then; otherwise select the first model.
    const bool sameFamily =
        AiProviderIds::uiFamily(oldProvider) == AiProviderIds::uiFamily(provider);
    _modelCombo->blockSignals(true);
    populateFooterModels();
    const int keepIdx = (sameFamily && !previousModel.isEmpty())
                            ? _modelCombo->findData(previousModel) : -1;
    if (keepIdx >= 0) {
        _modelCombo->setCurrentIndex(keepIdx);
    } else if (_modelCombo->count() > 0) {
        _modelCombo->setCurrentIndex(0);
        QString model = _modelCombo->currentData().toString();
        if (!model.isEmpty()) _client->setModel(model);
    }
    _modelCombo->blockSignals(false);
    _effortCombo->setVisible(_client->takesReasoningEffort());

    // Update setup prompt (checks if API key is present)
    setupSetupPrompt();

    // First time on the plan with nothing cached: load the plan's list right away
    // (the sign-in fetches it; onPlanModelsRefreshed picks a model it contains).
    if (AiProviderIds::isChatGpt(provider) && chatGptPlanReady()
        && ModelListCache::models(AiProviderIds::chatGpt()).isEmpty()) {
        onRefreshModels();
    }
    // The Hugging Face list is public and names what each model takes.
    if (HuggingFace::isProvider(provider) && ModelListCache::models(provider).isEmpty())
        onRefreshModels();
}

bool MidiPilotWidget::chatGptPlanReady() const {
    if (!ChatGptAuth::platformSupported())
        return false;
    ChatGptAuth *auth = ChatGptAuth::instance();
    // SigningIn keeps the old session valid (another account being added), so
    // only "not eligible" rules a signed-in account out.
    return auth && auth->isSignedIn() && auth->hasPlanScope()
           && auth->state() != ChatGptAuth::State::NotEligible;
}

void MidiPilotWidget::syncOpenAiAuthCombo() {
    if (!_openAiAuthCombo || !_client)
        return;
    const QString provider = _client->provider();
    // Only for the plain OpenAI entry: a stored profile pins its own key, and every
    // other provider has one way to authenticate.
    const bool show = AiProviderIds::uiFamily(provider) == AiProviderIds::openAi()
                      && currentProviderComboProfile().isEmpty();
    _openAiAuthCombo->setVisible(show);
    const QString mode = AiProviderIds::isChatGpt(provider) ? AiProviderIds::planMode()
                                                            : AiProviderIds::apiKeyMode();
    const int idx = _openAiAuthCombo->findData(mode);
    if (idx >= 0 && idx != _openAiAuthCombo->currentIndex()) {
        const QSignalBlocker block(_openAiAuthCombo);
        _openAiAuthCombo->setCurrentIndex(idx);
    }
}

void MidiPilotWidget::onOpenAiAuthComboChanged(int index) {
    Q_UNUSED(index);
    if (!_openAiAuthCombo || !_client)
        return;
    const bool wantPlan = _openAiAuthCombo->currentData().toString() == AiProviderIds::planMode();
    // The combo is disabled during runs; this is the second line of defence.
    if (MidiPilotAuth::shouldDeferConnectionReload(
            _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
            _simpleRetryPending)) {
        syncOpenAiAuthCombo();
        return;
    }
    const MidiPilotAuth::AuthPick pick = MidiPilotAuth::authPickAction(
        _client->provider(), wantPlan, chatGptPlanReady(),
        MidiPilotAuth::openAiKeyStored(AppPaths::settings().get(), _client->provider()));
    switch (pick) {
    case MidiPilotAuth::AuthPick::NoChange:
        return;
    case MidiPilotAuth::AuthPick::OpenAccountSettings:
    case MidiPilotAuth::AuthPick::OpenKeySettings:
        // Never a silent change: the footer stays on the working mode, and
        // Settings opens where the missing piece is configured.
        syncOpenAiAuthCombo();
        openSettingsForOpenAiAuth(pick == MidiPilotAuth::AuthPick::OpenAccountSettings);
        return;
    case MidiPilotAuth::AuthPick::Switch:
        break;
    }
    switchToProvider(wantPlan ? AiProviderIds::chatGpt() : AiProviderIds::openAi());
    setStatus(wantPlan ? tr("OpenAI: your next request uses your ChatGPT plan")
                       : tr("OpenAI: your next request uses your API key"),
              "green");
}

void MidiPilotWidget::updateBillingIndicator() {
    if (!_billingLabel || !_client)
        return;
    const QString provider = _client->provider();
    ChatGptAuth *auth = ChatGptAuth::instance();
    const bool planPaused = auth && auth->planPaused();
    const bool notEligible = auth && auth->state() == ChatGptAuth::State::NotEligible;
    const MidiPilotAuth::Billing billing = MidiPilotAuth::billingFor(
        provider, AiClient::providerRequiresKey(provider, _client->apiBaseUrl()),
        chatGptPlanReady(), planPaused, notEligible);
    _billingLabel->setText(MidiPilotAuth::billingText(billing).display());
    QString tip;
    switch (billing) {
    case MidiPilotAuth::Billing::Plan:
        tip = tr("Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT's "
                 "own settings page (Manage usage).");
        break;
    case MidiPilotAuth::Billing::PlanPaused:
        tip = tr("The usage your ChatGPT plan allows MidiEditor AI is used up for now. "
                 "MidiPilot does not switch to your API key on its own.");
        break;
    case MidiPilotAuth::Billing::PlanSignIn:
        tip = tr("Sign in with ChatGPT in Settings > MidiPilot AI to use your plan.");
        break;
    case MidiPilotAuth::Billing::NotEligible:
        tip = tr("This ChatGPT account or workspace can't use its plan in MidiEditor AI.");
        break;
    case MidiPilotAuth::Billing::ApiKey:
        tip = tr("Requests are billed to the account of the API key set in Settings.");
        break;
    case MidiPilotAuth::Billing::Local:
        tip = tr("Requests go to a server that needs no API key.");
        break;
    }
    _billingLabel->setToolTip(tip);
}

void MidiPilotWidget::onBillingLinkActivated(const QString &link) {
    if (link == MidiPilotAuth::manageUsageLink()) {
        // ChatGPT's own page: OpenAI gives apps no usage figures to show here.
        QDesktopServices::openUrl(QUrl(ChatGpt::manageUsageUrl()));
    } else if (link == MidiPilotAuth::signInLink()) {
        openSettingsForOpenAiAuth(true);
    }
}

void MidiPilotWidget::openSettingsForOpenAiAuth(bool plan) {
    if (!_mainWindow)
        return;
    // The settings dialog is a direct child of the main window (deleted on close).
    // The one that appears with this call is ours to point at the right place.
    const QList<QDialog *> before =
        _mainWindow->findChildren<QDialog *>(QString(), Qt::FindDirectChildrenOnly);
    _mainWindow->openConfigOnMidiPilotTab();
    const QList<QDialog *> after =
        _mainWindow->findChildren<QDialog *>(QString(), Qt::FindDirectChildrenOnly);
    for (QDialog *dialog : after) {
        if (before.contains(dialog))
            continue;
        const QList<QWidget *> pages = dialog->findChildren<QWidget *>();
        for (QWidget *page : pages) {
            if (!page->inherits("AiSettingsWidget"))
                continue;
            // Stages the OpenAI entry in the wanted mode and focuses the account
            // card or the key field - staged until OK like any other field, so
            // Cancel changes nothing. Invoked by name: should the page lack the
            // method, the dialog still opens on the MidiPilot page.
            QMetaObject::invokeMethod(page, "revealOpenAiAuth", Qt::QueuedConnection,
                                      Q_ARG(bool, plan));
            return;
        }
    }
}

void MidiPilotWidget::onPlanEvent(int kind, const QString &detail) {
    Q_UNUSED(detail); // the error text that follows carries the details
    updateBillingIndicator();
    const auto event = static_cast<ChatGpt::PlanEvent>(kind);
    const MidiPilotAuth::BannerActions actions = MidiPilotAuth::bannerActionsFor(
        event, MidiPilotAuth::openAiKeyStored(AppPaths::settings().get(), _client->provider()));
    if (!actions.show)
        return;
    // The client emits this right BEFORE its error; the banner belongs after the
    // error bubble. The terminal handlers flush it; the queued call covers a run
    // whose error arrives without one (and is a no-op once flushed).
    _pendingPlanBanner = kind;
    QTimer::singleShot(0, this, [this]() { flushPendingPlanBanner(); });
}

void MidiPilotWidget::flushPendingPlanBanner() {
    if (_pendingPlanBanner < 0)
        return;
    const int kind = _pendingPlanBanner;
    _pendingPlanBanner = -1;
    showPlanBanner(kind);
}

void MidiPilotWidget::showPlanBanner(int kind) {
    const auto event = static_cast<ChatGpt::PlanEvent>(kind);
    const bool hasKey =
        MidiPilotAuth::openAiKeyStored(AppPaths::settings().get(), _client->provider());
    const MidiPilotAuth::BannerActions actions = MidiPilotAuth::bannerActionsFor(event, hasKey);
    if (!actions.show)
        return;

    const bool dark = Appearance::shouldUseDarkMode();
    auto *banner = new QFrame(_chatContainer);
    banner->setObjectName(QStringLiteral("planBanner"));
    banner->setStyleSheet(
        QString("QFrame#planBanner { background-color: %1; border: 1px solid %2; "
                "border-radius: 8px; }")
            .arg(dark ? "#3A2F1A" : "#FFF8E1", dark ? "#7A5C1E" : "#FFCC80"));
    auto *layout = new QVBoxLayout(banner);
    layout->setContentsMargins(10, 8, 10, 8);
    layout->setSpacing(6);

    auto *text = new QLabel(MidiPilotAuth::bannerText(event).display(), banner);
    text->setWordWrap(true);
    text->setTextFormat(Qt::PlainText);
    text->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent; border: none;")
                            .arg(dark ? "#EEE" : "#333"));
    layout->addWidget(text);

    auto *row = new QHBoxLayout();
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(6);
    auto addButton = [banner, row](const QString &label, bool primary) {
        auto *b = new QPushButton(label, banner);
        b->setAutoDefault(false);
        if (primary) {
            QFont f = b->font();
            f.setBold(true);
            b->setFont(f);
        }
        row->addWidget(b);
        return b;
    };
    if (actions.manageUsage) {
        QPushButton *b = addButton(tr("Manage usage"), true);
        connect(b, &QPushButton::clicked, this, []() {
            QDesktopServices::openUrl(QUrl(ChatGpt::manageUsageUrl()));
        });
    }
    if (actions.signInAgain) {
        QPushButton *b = addButton(tr("Sign in again"), true);
        connect(b, &QPushButton::clicked, this, [this]() { openSettingsForOpenAiAuth(true); });
    }
    if (actions.useApiKey) {
        QPushButton *b = addButton(tr("Use API key instead"), false);
        b->setToolTip(tr("Switch MidiPilot to your OpenAI API key for your next request. "
                         "Those requests are billed to your API account."));
        QPointer<QPushButton> guard(b);
        connect(b, &QPushButton::clicked, this, [this, guard]() {
            useOpenAiKeyInstead();
            if (guard && _client && _client->provider() == AiProviderIds::openAi())
                guard->setEnabled(false);
        });
    }
    if (actions.addApiKey) {
        QPushButton *b = addButton(tr("Add an API key..."), false);
        connect(b, &QPushButton::clicked, this, [this]() { openSettingsForOpenAiAuth(false); });
    }
    if (actions.tryPlanAgain) {
        QPushButton *b = addButton(tr("Try plan again"), false);
        b->setToolTip(tr("Use your ChatGPT plan again from your next request."));
        connect(b, &QPushButton::clicked, this, [this]() {
            if (ChatGptAuth *auth = ChatGptAuth::instance())
                auth->setPlanPaused(false);
            updateBillingIndicator();
            addChatBubble(QStringLiteral("system"),
                          tr("MidiPilot will try your ChatGPT plan again with your next request."));
        });
    }
    row->addStretch();
    layout->addLayout(row);

    _chatLayout->addWidget(banner);
    QTimer::singleShot(50, this, [this]() {
        _chatScroll->verticalScrollBar()->setValue(_chatScroll->verticalScrollBar()->maximum());
    });
}

void MidiPilotWidget::useOpenAiKeyInstead() {
    if (!_client)
        return;
    if (MidiPilotAuth::shouldDeferConnectionReload(
            _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
            _simpleRetryPending)) {
        setStatus(tr("Wait for the current request to finish, then switch."), "notice");
        return;
    }
    if (_client->provider() == AiProviderIds::openAi())
        return; // already on the key
    if (!MidiPilotAuth::openAiKeyStored(AppPaths::settings().get(), _client->provider())) {
        openSettingsForOpenAiAuth(false);
        return;
    }
    // Explicit and for the NEXT request only: nothing is resent, and the user is
    // told where the bill goes from now on.
    if (_providerCombo) {
        const int idx = indexOfFixedProvider(AiProviderIds::openAi());
        if (idx >= 0 && idx != _providerCombo->currentIndex()) {
            const QSignalBlocker block(_providerCombo);
            _providerCombo->setCurrentIndex(idx);
        }
    }
    switchToProvider(AiProviderIds::openAi());
    addChatBubble(QStringLiteral("system"), MidiPilotAuth::switchedToApiKeyText().display());
    setStatus(tr("Using your OpenAI API key"), "green");
}

void MidiPilotWidget::onPlanModelsRefreshed(bool ok, const QString &error) {
    if (_refreshModelsButton && (!_modelCombo || _modelCombo->isEnabled()))
        _refreshModelsButton->setEnabled(true);
    if (!_client || !AiProviderIds::isChatGpt(_client->provider()))
        return;
    if (!ok) {
        setStatus(tr("Model refresh failed: %1").arg(error), "red");
        return;
    }
    // Not during a run: the model combo re-points the shared client.
    if (MidiPilotAuth::shouldDeferConnectionReload(
            _client->isBusy(), _isAgentRunning || (_agentRunner && _agentRunner->isRunning()),
            _simpleRetryPending)) {
        _pendingConnectionReload = true;
        return;
    }
    const QString current = _client->model();
    _modelCombo->blockSignals(true);
    populateFooterModels();
    // A model the plan does not list would only be refused - pick the plan's first.
    int idx = current.isEmpty() ? -1 : _modelCombo->findData(current);
    if (idx < 0 && _modelCombo->count() > 0 && !_modelCombo->itemData(0).toString().isEmpty())
        idx = 0;
    if (idx >= 0) {
        _modelCombo->setCurrentIndex(idx);
        _client->setModel(_modelCombo->currentData().toString());
    }
    _modelCombo->setToolTip(_modelCombo->currentText());
    _modelCombo->blockSignals(false);
    _effortCombo->setVisible(_client->takesReasoningEffort());
    setupSetupPrompt();
    if (_client->isConfigured()) {
        setStatus(tr("Models updated (%n entry(ies))", nullptr,
                     int(ModelListCache::models(AiProviderIds::chatGpt()).size())),
                  "green");
    }
}

bool MidiPilotWidget::hasAdHocCustomEndpoint() const {
    if (!_client)
        return false;

    // Resolve the live endpoint against the stored profiles ONCE. This is the
    // OPTIONAL half of the listing rule (see the header): it may add the plain
    // "Custom" entry for an endpoint nobody is on, and it may say "no" for an
    // endpoint a profile owns - the caller ORs it with the selection's own
    // need, so a "no" here can no longer hide the entry the picker is on. The
    // decision itself is a pure function of provider, URL and that match - it
    // lives in the store, where its state table is pinned by
    // test_provider_profile_store instead of only by hand.
    const QString match = ProviderProfileStore::nameMatchingEndpoint(
        _client->provider(), _client->apiBaseUrl(), _client->apiKey(),
        ProviderProfileStore::activeProfileName());
    return ProviderProfileStore::shouldOfferAdHocCustomEntry(
        _client->provider(), _client->apiBaseUrl(), match,
        builtInBaseUrls().values());
}

int MidiPilotWidget::insertFixedProviderEntry(const QString &providerIdIn) {
    // "chatgpt" is shown as the OpenAI entry - never as an entry of its own.
    const QString providerId = AiProviderIds::uiFamily(providerIdIn);
    if (!_providerCombo || providerId.isEmpty())
        return -1;
    // In front of the separator, so the fixed entries stay together above the
    // stored profiles however this entry got added.
    int insertAt = _providerCombo->count();
    for (int i = 0; i < _providerCombo->count(); ++i) {
        const bool isSeparator =
            _providerCombo->itemData(i, Qt::AccessibleDescriptionRole).toString()
            == QLatin1String("separator");
        const bool isProfile =
            !_providerCombo->itemData(i, kProviderProfileRole).toString().isEmpty();
        if (isSeparator || isProfile) {
            insertAt = i;
            break;
        }
    }
    const bool blocked = _providerCombo->blockSignals(true);
    _providerCombo->insertItem(insertAt, fixedProviderLabel(providerId), providerId);
    _providerCombo->blockSignals(blocked);
    return insertAt;
}

int MidiPilotWidget::indexOfFixedProvider(const QString &providerIdIn) const {
    // Both OpenAI auth modes live behind the one "OpenAI" entry.
    const QString providerId = AiProviderIds::uiFamily(providerIdIn);
    if (!_providerCombo || providerId.isEmpty())
        return -1;
    for (int i = 0; i < _providerCombo->count(); ++i) {
        // Profile entries carry a provider id in Qt::UserRole as well, so a
        // plain findData(provider) would hit one of them - always, now that
        // profiles of the built-in providers are listed too.
        if (!_providerCombo->itemData(i, kProviderProfileRole).toString().isEmpty())
            continue;
        if (_providerCombo->itemData(i).toString() == providerId)
            return i;
    }
    return -1;
}

void MidiPilotWidget::populateProviderProfiles() {
    if (!_providerCombo)
        return;

    // Remember the selection: the rebuild below drops every item. The PROFILE
    // half is the selection state, not the entry that happens to be current -
    // after a delete elsewhere that entry may be the one that just vanished,
    // and the state is what the final sync follows anyway.
    //
    // Resolved BEFORE the list is built, because the "Custom" rule below needs
    // it: validatedProfileIntent() may drop a selection the live endpoint no
    // longer matches, and that is exactly the state the listing has to serve.
    // It touches nothing but the state itself, so it cannot re-enter here.
    const QString keepProfile = validatedProfileIntent();
    const QString keepProvider = _providerCombo->currentData().toString();

    const bool blocked = _providerCombo->blockSignals(true);
    _providerCombo->clear();
    _providerCombo->addItem(fixedProviderLabel(QStringLiteral("openai")), "openai");
    _providerCombo->addItem(fixedProviderLabel(QStringLiteral("openrouter")), "openrouter");
    _providerCombo->addItem(fixedProviderLabel(QStringLiteral("gemini")), "gemini");
    _providerCombo->addItem(fixedProviderLabel(QStringLiteral("anthropic")), "anthropic");
    _providerCombo->addItem(fixedProviderLabel(HuggingFace::providerId()), HuggingFace::providerId());
    _providerCombo->addItem(fixedProviderLabel(QStringLiteral("ollama")), "ollama");
    // The plain "Custom" entry is conditional here (the settings page always
    // offers it - that is where a custom endpoint gets configured). Two reasons
    // to list it, and the FIRST one is mandatory:
    //
    //  - the SELECTION names it: the connection is provider "custom" and no
    //    profile is selected. Listing only by \ref hasAdHocCustomEndpoint left
    //    the entry out whenever a stored profile happened to describe the live
    //    custom endpoint, and the footer then sat on entry 0 and said "OpenAI"
    //    while every request went to that custom server;
    //  - a custom endpoint is configured but not currently in use (\ref
    //    hasAdHocCustomEndpoint) - that half only ever ADDS an entry.
    //
    // An empty "Custom" nobody is on is still a dead end and stays unlisted.
    if (ProviderProfileStore::selectionNeedsFixedCustomEntry(
            _client ? _client->provider() : QString(), keepProfile)
        || hasAdHocCustomEndpoint())
        _providerCombo->addItem(fixedProviderLabel(QStringLiteral("custom")), "custom");

    bool separatorAdded = false;
    const QStringList names = ProviderProfileStore::profileNames();
    for (const QString &n : names) {
        bool ok = false;
        const ProviderProfileStore::Profile p = ProviderProfileStore::load(n, &ok);
        // EVERY saved profile gets an entry, whichever provider it was saved
        // with. A profile is not just "another server": it pins the API key and
        // the model too (two OpenAI accounts, one endpoint), and an Ollama
        // profile pins a different host. This is also the only control the
        // footer has - filtering the built-in providers out left the gear
        // menu's "Provider profile saved: X" pointing at an entry that never
        // appeared.
        if (!ok)
            continue;
        if (!separatorAdded) {
            _providerCombo->insertSeparator(_providerCombo->count());
            separatorAdded = true;
        }
        // Qt::UserRole carries the profile's OWN provider id, so every
        // currentData() reader (the preset writer, the fallback in the restore
        // below) sees the provider this entry really connects with.
        _providerCombo->addItem(p.name, p.provider);
        _providerCombo->setItemData(_providerCombo->count() - 1, p.name,
                                    kProviderProfileRole);
    }

    // Restore the previous entry (still signal-blocked).
    int idx = -1;
    if (!keepProfile.isEmpty())
        idx = _providerCombo->findData(keepProfile, kProviderProfileRole);
    if (idx < 0 && !keepProvider.isEmpty())
        idx = indexOfFixedProvider(keepProvider);
    if (idx >= 0)
        _providerCombo->setCurrentIndex(idx);
    _providerCombo->blockSignals(blocked);

    // The restore above is only a fallback; the live settings decide.
    syncProviderComboSelection();
}

QString MidiPilotWidget::currentProviderComboProfile() const {
    if (!_providerCombo)
        return QString();
    return _providerCombo->itemData(_providerCombo->currentIndex(),
                                    kProviderProfileRole).toString();
}

QString MidiPilotWidget::validatedProfileIntent() {
    if (_selectedProviderProfile.isEmpty() || !_client)
        return QString();
    // Endpoint identity, not the exact saved configuration: hand-picking
    // another model keeps you on the same server, so the entry stays put. A
    // changed provider/URL/key - or a deleted profile - drops the selection to
    // the plain provider instead of sliding onto a profile nobody picked.
    if (!ProviderProfileStore::matchesEndpoint(_selectedProviderProfile,
                                               _client->provider(),
                                               _client->apiBaseUrl(),
                                               _client->apiKey())) {
        _selectedProviderProfile.clear();
    }
    return _selectedProviderProfile;
}

void MidiPilotWidget::deriveProfileIntentFromHint() {
    if (!_client)
        return;
    _selectedProviderProfile = ProviderProfileStore::validatedActiveProfileName(
        _client->provider(), _client->apiBaseUrl(), _client->apiKey());
}

void MidiPilotWidget::syncProviderComboSelection() {
    if (!_providerCombo || !_client)
        return;
    const QString provider = _client->provider();
    // The entry FOLLOWS the selection state. Two profiles that describe one
    // endpoint are indistinguishable to a scan, and a fixed provider pick could
    // not be represented at all - the picker snapped onto whichever profile
    // matched. The applied-profile name is also what the status line reports
    // (\ref applyProviderProfileByName), so the two can no longer disagree.
    const QString name = validatedProfileIntent();

    int idx = -1;
    if (!name.isEmpty())
        idx = _providerCombo->findData(name, kProviderProfileRole);
    if (idx < 0)
        idx = indexOfFixedProvider(provider);  // the built-in entry wins
    if (idx < 0 && !provider.isEmpty()) {
        // The entry this connection needs is not on the list (only the
        // conditional "Custom" one can be missing). Leaving the selection where
        // it is would display a provider the app is not using - entry 0,
        // "OpenAI", while the requests go somewhere else, and the file-preset
        // writer would record that wrong provider. Add the entry instead.
        idx = insertFixedProviderEntry(provider);
    }
    if (idx >= 0 && idx != _providerCombo->currentIndex()) {
        const bool blocked = _providerCombo->blockSignals(true);
        _providerCombo->setCurrentIndex(idx);
        _providerCombo->blockSignals(blocked);
    }
    _providerCombo->setToolTip(
        idx >= 0 && !_providerCombo->itemData(idx, kProviderProfileRole)
                         .toString().isEmpty()
            ? tr("Saved endpoint \"%1\" (provider, base URL, API key and model).\n"
                 "Pick another entry to switch the connection in one step.")
                  .arg(_providerCombo->itemData(idx, kProviderProfileRole).toString())
            : tr("Where requests go. Below the separator, every saved provider\n"
                 "profile appears as its own entry."));
    // The auth combo follows the entry (shown only for the plain OpenAI entry).
    syncOpenAiAuthCombo();
}

void MidiPilotWidget::applyProviderProfileByName(const QString &name) {
    QString error;
    if (!ProviderProfileStore::apply(name, &error)) {
        setStatus(error, "red");
        populateProviderProfiles();
        return;
    }
    // Same path the settings dialog uses when it changes the connection -
    // reload the client and re-sync the whole footer from the settings.
    onSettingsChanged();
    // apply() wrote the hint, and onSettingsChanged() derived the selection
    // state from it - but only the profile THIS call applied may end up on
    // screen, so state it outright. Two profiles describing one endpoint are
    // indistinguishable to any endpoint check; the state is what tells them
    // apart, exactly like the status line below.
    _selectedProviderProfile = ProviderProfileStore::normalizeName(name);
    syncProviderComboSelection();
    // Applying a profile can leave the chat unusable: a keyless profile for a
    // remote endpoint is stored and applied, but the client is not configured
    // and the input stays disabled. Reporting green there sends the user
    // looking for the wrong problem, so say what is missing instead.
    if (_client && !_client->isConfigured()) {
        setStatus(tr("Provider profile: %1 - this endpoint needs an API key")
                      .arg(name),
                  "red");
        return;
    }
    setStatus(tr("Provider profile: %1").arg(name), "green");
}

void MidiPilotWidget::onEffortComboChanged(int index) {
    Q_UNUSED(index);
    QString effort = _effortCombo->currentData().toString();
    if (!effort.isEmpty()) {
        _client->setReasoningEffort(effort);
        _client->setThinkingEnabled(true);
    }
}

void MidiPilotWidget::onAgentStepsPlanned(int firstStep, const QList<UiText> &labels) {
    if (_agentStepsWidget) {
        AgentStepsWidget *sw = static_cast<AgentStepsWidget *>(_agentStepsWidget);
        QStringList shown;
        for (const UiText &label : labels)
            shown << label.display();
        sw->planSteps(firstStep, shown);
    }

    // Scroll to bottom to show all planned steps
    QTimer::singleShot(50, this, [this]() {
        _chatScroll->verticalScrollBar()->setValue(
            _chatScroll->verticalScrollBar()->maximum());
    });
}

void MidiPilotWidget::onAgentStepStarted(int step, const UiText &stepLabel) {
    const QString toolName = stepLabel.display();
    setStatus(tr("Agent step %1: %2...").arg(QString::number(step), toolName), "busy");

    // "Seal" the current thought block (if any) by appending a footer that
    // links it to the tool call it triggered, then drop the pointer so the
    // NEXT reasoning delta starts a fresh, separately framed thought block.
    // This makes it visually obvious which thoughts led to which step.
    if (_thoughtLabel) {
        if (_thoughtCursorTimer) _thoughtCursorTimer->stop();
        QString footer = QStringLiteral("\n\n→ ") + tr("Step %1: %2").arg(QString::number(step), toolName);
        _thoughtBaseText += footer;
        _thoughtLabel->setText(_thoughtBaseText);
        // Re-style the now-finalized thought block to highlight it.
        // Dark mode: tint matches the green Steps panel below for visual
        // grouping ("this thinking → these steps") and uses a bright
        // off-white text colour so the italic prose stays readable.
        // Light mode keeps the warm amber tint that worked there.
        bool dark = Appearance::shouldUseDarkMode();
        _thoughtLabel->setStyleSheet(
            QString("background: %1; color: %2; "
                    "font-style: italic; font-size: 12px; "
                    "padding: 4px 8px; margin: 2px 40px 2px 8px; "
                    "border-left: 3px solid %3;")
                .arg(dark ? "rgba(76,175,80,0.10)" : "rgba(255,165,0,0.12)",
                     dark ? "#ECECEC" : "#444",
                     dark ? "#4CAF50" : "#E68A00"));
        _thoughtLabel = nullptr;
        _thoughtBaseText.clear();
    }

    // Mark step as active (🔄) — it was already added by stepsPlanned
    if (_agentStepsWidget) {
        AgentStepsWidget *sw = static_cast<AgentStepsWidget *>(_agentStepsWidget);
        sw->addStep(step, toolName);  // No-op if already planned
        sw->relabelStep(step, toolName);  // the started label carries the current document
        sw->markActive(step);
    }
}

void MidiPilotWidget::onAgentStepCompleted(int step, const QString &toolName, const QJsonObject &result) {
    bool success = result["success"].toBool(true);
    bool recoverable = result["recoverable"].toBool(false);
    // save_document waiting for the user's "overwrite or copy?" saved nothing,
    // but the step did its job - it produced the question. Shown as a question
    // (not as a failed step, and not with the green check of a save); the agent
    // asks it in its reply.
    const bool awaitsUser = result.contains(QStringLiteral("decisionNeeded"));
    if (awaitsUser) {
        success = true;
        const QString question = result.value(QStringLiteral("question")).toString();
        if (!question.isEmpty()) {
            // Concatenated, never .arg()-substituted (file names are input).
            addChatBubble(QStringLiteral("system"), QStringLiteral("❓ ") + question);
        }
    }
    // Color-code the footer status to match the step outcome:
    //   OK       → green   (matches the green check in the Steps widget)
    //   waiting  → notice  (orange; the run goes on to write its reply)
    //   retrying → busy    (orange; still in progress)
    //   failed   → red     (terminal failure)
    QString label;
    QString color;
    if (awaitsUser) {
        label = tr("waiting for your answer", "agent step");
        color = QStringLiteral("notice");
    } else if (success) {
        label = tr("OK", "agent step");
        color = QStringLiteral("green");
    } else if (recoverable) {
        label = tr("retrying", "agent step");
        color = QStringLiteral("busy");
    } else {
        label = tr("failed", "agent step");
        color = QStringLiteral("red");
    }
    setStatus(tr("Step %1: %2").arg(QString::number(step), label), color);

    // TOOLFAIL-SILENT-001: until now a rejected tool call told the MODEL why it
    // failed (the result's error/guidance fields) but told the USER only
    // "failed" in red. Watching an agent burn steps on "Insert events - Track 1
    // (1 events) - failed" three times with no reason on screen is the single
    // most common "MidiPilot is broken" report - the reason was always right
    // there in the result, just never shown. Surface it once per failed step,
    // short: the error line is for the user, the guidance stays model-facing.
    if (!success) {
        const QString reason = result.value(QStringLiteral("error")).toString().trimmed();
        if (!reason.isEmpty()) {
            const QString tool = toolName.isEmpty() ? tr("tool", "a tool call without a name") : toolName;
            //: %1 = step number, %2 = tool name, %3 = the reason the tool gave
            const QString line = recoverable
                ? tr("Step %1 (%2): %3 - retrying with corrected instructions.")
                      .arg(QString::number(step), tool, reason.left(300))
                //: %1 = step number, %2 = tool name, %3 = the reason the tool gave
                : tr("Step %1 (%2): %3").arg(QString::number(step), tool, reason.left(300));
            addChatBubble(QStringLiteral("system"), QString::fromUtf8("\u26A0 ") + line);
        }
    }

    // v2.5.0 (Phase 51): a save is not an undo step, so the written file is
    // announced in the chat - the one place the user reliably looks during a
    // run (the status bar says it too, briefly). Path concatenated, never
    // .arg()-substituted (file-name input).
    if (success && (toolName == QStringLiteral("save_document")
                    || toolName == QStringLiteral("save_document_as"))) {
        const QString path = result.value(QStringLiteral("path")).toString();
        if (!path.isEmpty()) {
            // One arg() call: a '%N' in the path stays as written.
            QString saved;
            if (result.value(QStringLiteral("overwritten")).toBool(false)) {
                saved = tr("Saved %1 — the file was overwritten, as you chose for this tab.").arg(path);
            } else if (!result.value(QStringLiteral("previousPath")).toString().isEmpty()) {
                saved = tr("Saved %1 — the tab continues on this file, the previous file "
                           "is unchanged.").arg(path);
            } else {
                //: %1 = the path of the saved file
                saved = tr("Saved %1").arg(path);
            }
            addChatBubble(QStringLiteral("system"), QStringLiteral("\U0001F4BE ") + saved);
        }
        // The bound tab was renamed with the file: keep the per-step
        // document label current.
        if (_isAgentRunning && _runOriginFile && _runOriginFile != _runStartFile)
            _runCurrentDocTitle = documentTitleForFile(_runOriginFile);
    }

    // For a successful step, the green flash is informational — if the
    // agent loop is still in flight, return to the orange "Thinking…"
    // status after a short delay so the user sees the cycling messages
    // resume immediately and knows the loop is still progressing.
    if (success) {
        QPointer<MidiPilotWidget> self(this);
        QTimer::singleShot(700, this, [self]() {
            if (!self || !self->_isAgentRunning) return;
            self->setStatus(MidiPilotWidget::tr("Thinking\xE2\x80\xA6"), QStringLiteral("busy"));
        });
    }

    // Record step in the per-turn metadata so it is persisted with the
    // conversation. We only keep a compact summary (no large arg/result
    // payloads) to keep the history file small.
    QJsonObject stepEntry;
    stepEntry[QStringLiteral("step")] = step;
    stepEntry[QStringLiteral("tool")] = toolName;
    stepEntry[QStringLiteral("success")] = success;
    if (recoverable) stepEntry[QStringLiteral("recoverable")] = true;
    // v2.4.0 cross-tab: the DOCUMENT dimension of the undo bookkeeping. Each
    // tool call opens its Protocol action on the run's current bind (Protocol
    // is per-MidiFile, so undo automatically acts on the document the step
    // edited - via that document's tab). Record the document only while the
    // run is bound AWAY from the document it started on, so the persisted
    // step list says which steps' undo entries live in another tab; unmarked
    // steps are the run's own (origin) document as before.
    // Decided on document identity, not on the title: two tabs may share one
    // title and the mark must still say "another tab" (review R231-18).
    if (_isAgentRunning && _runOriginFile && _runOriginFile != _runStartFile) {
        const QString title = _runCurrentDocTitle.isEmpty()
            ? documentTitleForFile(_runOriginFile) : _runCurrentDocTitle;
        stepEntry[QStringLiteral("document")] = title;
        if (!_runOriginFile->path().isEmpty())
            stepEntry[QStringLiteral("documentPath")] = _runOriginFile->path();
    }
    // One step can land outside the run's bind without a switch: a generator
    // insert goes into the document its job was started on (jobs are shared
    // with the MidiCreator tab and other clients), and the result says so.
    // That tab holds this step's undo entry - mark the step with it and count
    // the document among the run's, so the run-end summary names it too.
    if (_isAgentRunning && success && toolName == QStringLiteral("apply_generated_variant")
        && result.value(QStringLiteral("otherDocument")).toBool(false)) {
        MidiFile *written = documentFileByListIndex(
            result.value(QStringLiteral("documentIndex")).toInt(-1));
        if (written) {
            stepEntry[QStringLiteral("document")] = documentTitleForFile(written);
            if (!written->path().isEmpty())
                stepEntry[QStringLiteral("documentPath")] = written->path();
            else
                stepEntry.remove(QStringLiteral("documentPath"));
            if (!_runDocs.contains(written))
                _runDocs.append(written);
        }
    }
    _turnSteps.append(stepEntry);

    // Check off the step in the checklist
    if (_agentStepsWidget) {
        AgentStepsWidget *sw = static_cast<AgentStepsWidget *>(_agentStepsWidget);
        sw->completeStep(step, success, recoverable, awaitsUser);
    }
}

void MidiPilotWidget::onAgentFinished(const UiText &finalText) {
    // The bubble and the listeners show the display rendering; the history,
    // the saved conversation and the next prompt keep the English one.
    const QString finalMessage = finalText.display();
    const QString finalMessageEnglish = finalText.english();
    _isAgentRunning = false;
    // Phase 28: the run (and all its tool applies) is done - release the origin pin.
    _runOriginFile = nullptr;

    // Phase 46: mirror the final text to external listeners (see
    // onResponseReceived - same signal for both modes).
    emit assistantReplied(finalMessage);

    // Stop the thought-cursor pulse and freeze the thought label at its
    // final accumulated text (drop the trailing blinking cursor glyph).
    endThought();

    // Remove the live-streaming bubble — about to be replaced by the proper
    // final assistant bubble.
    if (_streamBubble) {
        _chatLayout->removeWidget(_streamBubble);
        _streamBubble->deleteLater();
        _streamBubble = nullptr;
    }

    // Mark steps widget as finished, then move it from the anchored dock
    // back into the scrolling chat history. We insert it AFTER the final
    // assistant bubble (below) so the reading order in the history is:
    //   [thoughts]  →  [final response]  →  [steps]
    // which matches the visual flow the user expects.
    AgentStepsWidget *swToMove = nullptr;
    if (_agentStepsWidget) {
        swToMove = static_cast<AgentStepsWidget *>(_agentStepsWidget);
        swToMove->setFinished(true);
        swToMove->setHistoryMode();
        _agentDockArea->layout()->removeWidget(swToMove);
        swToMove->setParent(_chatContainer);
        _agentDockArea->setVisible(false);
        _agentStepsWidget = nullptr;
    }

    // Restore send/stop buttons
    _stopButton->setVisible(false);
    _sendButton->setVisible(true);

    setStatus(tr("Ready"), "green");
    // Phase 9.9c: respect the Show-mode viewer lock when re-enabling.
    _inputField->setEnabled(!_showModeLocked);
    _sendButton->setEnabled(!_showModeLocked);
    setConnectionControlsEnabled(true);

    addChatBubble("assistant", finalMessage);

    // v2.4.0 cross-tab: when the run switched its bind, say WHERE the work
    // went - undo lives in each edited document's own Protocol, and only the
    // active tab reacts to Ctrl+Z, so the user needs the list. One line,
    // only when more than one document was actually bound. Titles
    // concatenated (file-name input, could contain '%N').
    if (_runDocs.size() > 1) {
        //: %1 = the list of tab titles
        addChatBubble(QStringLiteral("system"),
                      QString::fromUtf8("\u21C4 ")
                          + tr("This run worked on %n document(s): %1. Undo steps live in the document "
                               "each edit was applied to - switch to that tab to undo its steps.",
                               nullptr, int(_runDocs.size()))
                                .arg(runDocumentLabels().join(QStringLiteral(", "))));
    }
    _runDocs.clear();
    _runStartFile = nullptr;
    _runOriginDocTitle.clear();
    _runCurrentDocTitle.clear();

    // Now drop the steps widget in below the freshly added assistant bubble.
    // Append - the stretch sits at index 0 (setupUi), so count()-1 is the LAST
    // bubble and inserting there landed the card between the reply's timestamp
    // row and the reply itself.
    if (swToMove) {
        _chatLayout->addWidget(swToMove);
    }

    // Store in conversation history
    QJsonObject assistantMsg;
    assistantMsg["role"] = "assistant";
    assistantMsg["content"] = finalMessageEnglish;
    _conversationHistory.append(assistantMsg);

    finalizeTurn(finalMessageEnglish, QStringLiteral("ok"));

    ConversationEntry entry;
    entry.role = "assistant";
    entry.message = finalMessageEnglish;
    entry.timestamp = QDateTime::currentDateTime();
    _entries.append(entry);

    scheduleSave();
    refreshContext();
    schedulePendingConnectionReload();

#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Phase 9.3 — Agent (PR) mode: the agent finished successfully on the
    // live file. Diff before/after to surface a PrReviewDialog so the user
    // can pick which changes to keep and which to revert.
    if (!_prModeSnapshotBefore.isEmpty() && _file) {
        QJsonArray after = MidiSnapshot::ofFile(_file);
        QJsonArray hunks = MidiDiff::compute(_prModeSnapshotBefore, after, _file->ticksPerQuarter());
        QString prMessage = _prModeUserMessage;
        // Reset PR-mode state so further (non-PR) saves aren't confused.
        _prModeSnapshotBefore = QJsonArray();
        _prModeUserMessage.clear();

        if (hunks.isEmpty()) {
            addChatBubble(QStringLiteral("system"),
                tr("Agent finished without making any MIDI changes — nothing to review."));
        } else {
            PrBundle bundle;
            bundle.sessionId = CollabService::instance()->sessionId();
            bundle.author = QStringLiteral("AI");
            bundle.machineId = QStringLiteral("ai-local");
            bundle.parentHash = CollabService::instance()->currentHead();
            bundle.timestamp = QDateTime::currentSecsSinceEpoch();
            bundle.message = prMessage.isEmpty() ? finalMessageEnglish : prMessage;
            bundle.hunks = hunks;
            PrReviewDialog dlg(bundle, _file, PrReviewDialog::Mode::ReviewApplied, this);
            dlg.exec();
        }
    }
#endif
}

void MidiPilotWidget::onAgentError(const AiError &agentError) {
    // The bubble and the status texts show the error in the display language.
    const QString error = agentError.message.display();
    _isAgentRunning = false;
    // Phase 28: run aborted/failed - release the origin pin (apply target is
    // scoped separately and already reset).
    _runOriginFile = nullptr;

#ifdef MIDIEDITOR_COLLAB_ENABLED
    // Phase 9.3 — drop any pending PR-mode snapshot so the next agent run
    // doesn't diff against a stale "before" baseline.
    _prModeSnapshotBefore = QJsonArray();
    _prModeUserMessage.clear();
#endif

    // Stop the thought-cursor pulse and freeze the thought label at its
    // final accumulated text.
    endThought();

    // Drop the in-flight live-streaming bubble (if any) before the error bubble.
    if (_streamBubble) {
        _chatLayout->removeWidget(_streamBubble);
        _streamBubble->deleteLater();
        _streamBubble = nullptr;
    }

    // Mark steps widget as failed, then move it from the anchored dock
    // back into the scrolling chat history. Insert AFTER the error bubble
    // so the reading order is [thoughts] → [error] → [steps].
    AgentStepsWidget *swToMove = nullptr;
    if (_agentStepsWidget) {
        swToMove = static_cast<AgentStepsWidget *>(_agentStepsWidget);
        swToMove->setFinished(false);
        swToMove->setHistoryMode();
        _agentDockArea->layout()->removeWidget(swToMove);
        swToMove->setParent(_chatContainer);
        _agentDockArea->setVisible(false);
        _agentStepsWidget = nullptr;
    }

    // Restore send/stop buttons
    _stopButton->setVisible(false);
    _sendButton->setVisible(true);

    // Stopping a run is the user's own decision, not an error.
    const bool stopped = agentError.message.kind() == UiErrorKind::Cancelled;
    if (stopped) setStatus(tr("Ready"), "green");
    else setStatus(tr("Error"), "red");
    // Phase 9.9c: respect the Show-mode viewer lock when re-enabling.
    _inputField->setEnabled(!_showModeLocked);
    _sendButton->setEnabled(!_showModeLocked);
    setConnectionControlsEnabled(true);

    addChatBubble("system", stopped ? error : tr("Agent error: %1").arg(error));
    dropRefusedAttachments(agentError);
    // v2.4.0 cross-tab: even an aborted multi-document run has already put
    // undo steps into other tabs' Protocols - same disclosure as the success
    // path so the user can find (and undo) what landed before the error.
    if (_runDocs.size() > 1) {
        //: %1 = the list of tab titles
        addChatBubble(QStringLiteral("system"),
                      QString::fromUtf8("\u21C4 ")
                          + tr("This run worked on %n document(s): %1. Undo steps live in the document "
                               "each edit was applied to - switch to that tab to undo its steps.",
                               nullptr, int(_runDocs.size()))
                                .arg(runDocumentLabels().join(QStringLiteral(", "))));
    }
    _runDocs.clear();
    _runStartFile = nullptr;
    _runOriginDocTitle.clear();
    _runCurrentDocTitle.clear();
    // ANALYZE-LATCH-001: same terminal-outcome contract as onErrorOccurred.
    emit assistantReplied(tr("MidiPilot request failed: %1").arg(error));

    finalizeTurn(error, QStringLiteral("error"));
    scheduleSave();

    // Append (see onAgentFinished): the stretch is at index 0, so the card has
    // to go last to end up BELOW the error bubble.
    if (swToMove) {
        _chatLayout->addWidget(swToMove);
    }
    flushPendingPlanBanner();
    schedulePendingConnectionReload();
}

void MidiPilotWidget::onAgentStepLimitReached(int currentStep, int maxSteps) {
    Q_UNUSED(maxSteps);

    QMessageBox msgBox(this);
    msgBox.setWindowTitle(tr("MidiPilot Agent"));
    msgBox.setText(tr("The agent has reached the step limit (%n step(s)).\n\n"
                      "The task may not be complete yet. "
                      "Would you like to continue?", nullptr, currentStep));
    msgBox.setIcon(QMessageBox::Question);
    QPushButton *continueBtn = msgBox.addButton(tr("Continue"), QMessageBox::AcceptRole);
    msgBox.addButton(tr("Stop"), QMessageBox::RejectRole);
    msgBox.setDefaultButton(continueBtn);
    msgBox.exec();

    // The modal spun the event loop: the run may have been cancelled (panel Stop,
    // tab close) while it was open and already delivered its terminal handler.
    // Driving a dead runner would let stopAtLimit() emit finished() a second time.
    if (!_isAgentRunning || !_agentRunner || !_agentRunner->isRunning())
        return;

    if (msgBox.clickedButton() == continueBtn) {
        addChatBubble("system", tr("Step limit reached (%n step(s)). Continuing...", nullptr, currentStep));
        _agentRunner->continueRunning(maxSteps);  // Double the budget
    } else {
        _agentRunner->stopAtLimit();
    }
}

void MidiPilotWidget::addChatBubble(const QString &role, const QString &text) {
    bool dark = Appearance::shouldUseDarkMode();

    // Timestamp label — small outlined pill above the bubble
    QString timestamp = QTime::currentTime().toString("HH:mm:ss");
    QLabel *timeLabel = new QLabel(timestamp, _chatContainer);
    QString timeColor = dark ? "#CCC" : "#888";
    timeLabel->setStyleSheet(
        QString("color: %1; font-size: 10px; padding: 0px 4px; margin: 0px; "
                "background: transparent;")
            .arg(timeColor));
    timeLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    if (role == "user")
        timeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    else
        timeLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    // Wrap in a widget to align left/right
    QWidget *timeWidget = new QWidget(_chatContainer);
    QHBoxLayout *timeRow = new QHBoxLayout(timeWidget);
    timeRow->setContentsMargins(12, 2, 12, 0);
    timeRow->setSpacing(0);
    if (role == "user")
        timeRow->addStretch();
    timeRow->addWidget(timeLabel);
    if (role != "user")
        timeRow->addStretch();
    _chatLayout->addWidget(timeWidget);

    QLabel *bubble = new QLabel(text, _chatContainer);
    bubble->setWordWrap(true);
    bubble->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
    bubble->setContentsMargins(10, 6, 10, 6);
    // Assistant replies often contain Markdown (bold, italics, bullet
    // lists, inline `code`). Render them as Markdown so the visual output
    // matches the rest of the app instead of leaking raw `**` and `*`
    // tokens. User and system bubbles stay plain text — the user typed
    // it themselves and system messages are short status strings.
    if (role == QStringLiteral("assistant")) {
        bubble->setTextFormat(Qt::MarkdownText);
        // WHY: the reply is model text, and a link in it can name any scheme
        // - a file: link to a program or script runs it through the shell on
        // a click. Only web links are opened.
        bubble->setOpenExternalLinks(false);
        bubble->setTextInteractionFlags(bubble->textInteractionFlags()
                                        | Qt::LinksAccessibleByMouse);
        connect(bubble, &QLabel::linkActivated, this, [](const QString &link) {
            const QUrl url(link);
            const QString scheme = url.scheme().toLower();
            if (url.isValid() && (scheme == QLatin1String("http") || scheme == QLatin1String("https")))
                QDesktopServices::openUrl(url);
        });
    } else {
        bubble->setTextFormat(Qt::PlainText);
    }

    // Custom styled context menu (Copy / Select All)
    bubble->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(bubble, &QLabel::customContextMenuRequested, this, [bubble](const QPoint &pos) {
        QMenu menu(bubble);
        menu.setStyleSheet(
            "QMenu { background-color: #2D2D30; border: 1px solid #3F3F46; "
            "        padding: 0px; margin: 0px; font-size: 12px; }"
            "QMenu::item { color: #E0E0E0; padding: 3px 14px; margin: 0px; }"
            "QMenu::item:selected { background-color: #094771; }"
            "QMenu::separator { height: 1px; background: #3F3F46; margin: 0px 6px; }");
        QAction *copyAct = menu.addAction(tr("Copy"));
        copyAct->setShortcut(QKeySequence::Copy);
        copyAct->setEnabled(bubble->hasSelectedText());
        QAction *selectAllAct = menu.addAction(tr("Select All"));
        QAction *chosen = menu.exec(bubble->mapToGlobal(pos));
        if (chosen == copyAct) {
            QApplication::clipboard()->setText(bubble->selectedText());
        } else if (chosen == selectAllAct) {
            // Select the full bubble text — QLabel doesn't have selectAll(),
            // so we copy the entire text directly to clipboard
            QApplication::clipboard()->setText(bubble->text());
        }
    });

    if (role == "user") {
        bubble->setStyleSheet(
            QString("background-color: %1; color: white; "
                    "border-radius: 12px; padding: 10px 14px; margin-left: 40px;")
                .arg(dark ? "#0063B1" : "#0078D4"));
    } else if (role == "assistant") {
        bubble->setStyleSheet(
            QString("background-color: %1; color: %2; "
                    "border-radius: 12px; padding: 10px 14px; margin-right: 40px;")
                .arg(dark ? "#2A2A2A" : "#F0F0F0",
                     dark ? "#DDD" : "#222"));
    } else {
        // system messages — no separate timestamp
        timeWidget->hide();
        bubble->setStyleSheet(
            QString("color: %1; font-style: italic; padding: 4px;")
                .arg(dark ? "#888" : "gray"));
        bubble->setAlignment(Qt::AlignCenter);
    }

    // Insert before the stretch
    _chatLayout->addWidget(bubble);

    // Scroll to bottom
    QTimer::singleShot(50, this, [this]() {
        _chatScroll->verticalScrollBar()->setValue(
            _chatScroll->verticalScrollBar()->maximum());
    });
}

void MidiPilotWidget::setStatus(const QString &text, const QString &color) {
    _statusLabel->setText(text);

    // The colour key names the kind of line: "busy" = work in flight, "notice" =
    // a hint or refusal that starts nothing; both have the orange look.
    const MidiPilotStatus::Kind kind = MidiPilotStatus::kindFor(color);
    const bool isOrange = kind == MidiPilotStatus::Kind::Busy || kind == MidiPilotStatus::Kind::Notice;
    const bool isError = kind == MidiPilotStatus::Kind::Error;

    QString bgColor, textColor, dotColor;
    if (isOrange) {
        bgColor = "#FFF3E0"; textColor = "#E65100"; dotColor = "#FF9800";
    } else if (isError) {
        bgColor = "#FFEBEE"; textColor = "#C62828"; dotColor = "#EF5350";
    } else {
        bgColor = "#E8F5E9"; textColor = "#2E7D32"; dotColor = "#4CAF50";
    }

    _statusBar->setStyleSheet(
        QString("QFrame { background-color: %1; border-radius: 6px; }").arg(bgColor));
    _statusLabel->setStyleSheet(
        QString("font-weight: bold; font-size: 12px; color: %1;").arg(textColor));
    _statusDots->setStyleSheet(
        QString("font-size: 13px; color: %1;").arg(dotColor));

    // The animated dots + cycling fun-messages run only while work is in flight:
    // a "busy" line starts them, a notice keeps them when a request, an agent
    // run or a pending retry is still going (it never starts them on an idle
    // panel), and while the agent loop is in flight a green "Step N: OK" flash
    // does not freeze the bar between steps (MidiPilotStatus::animates).
    // Same in-flight test as the connection-reload deferral; the runner's own
    // state counts too, since _isAgentRunning can be stale.
    const bool workInFlight = _isAgentRunning || _simpleRetryPending
                              || (_client && _client->isBusy())
                              || (_agentRunner && _agentRunner->isRunning());
    if (MidiPilotStatus::animates(kind, _isAgentRunning, workInFlight)) {
        if (!_statusTimer->isActive()) {
            _dotPhase = 0;
            _msgPhase = 0;
            _statusTimer->start();
        }
        if (kind == MidiPilotStatus::Kind::Notice) {
            // A notice during running work: the dots go on, and the phrase cycle
            // restarts one step later, so the notice stays readable for a full
            // phrase period (about 10 s) before the working phrases resume.
            _dotPhase = 0;
            _msgPhase = 1;
        }
    } else {
        _statusTimer->stop();
        _statusDots->setText(QString::fromUtf8("\u25CF"));
    }
}

// One implementation for the "MidiPilot" / "MidiPilotMCP (client)" prefix that
// every protocol label carries: the tool layer owns it (and a unit test pins
// the strings), the widget-routed actions here just reuse it.
static QString protoPrefix(const QJsonObject &response) {
    return ToolDefinitions::protocolActorPrefix(response["_source"].toString());
}

QJsonObject MidiPilotWidget::dispatchAction(const QJsonObject &response, bool showBubbles) {
    QString action = response["action"].toString();

    if (action == "edit" && response.contains("events")) {
        return applyAiEdits(response, showBubbles);
    } else if (action == "delete" && response.contains("deleteIndices")) {
        return applyAiDeletes(response, showBubbles);
    } else if (action == "move_to_track") {
        return applyMoveToTrack(response, showBubbles);
    } else if (action == "create_track" || action == "rename_track" || action == "set_channel" || action == "remove_track") {
        return applyTrackAction(response, showBubbles);
    } else if (action == "set_tempo") {
        return applyTempoAction(response, showBubbles);
    } else if (action == "set_time_signature") {
        return applyTimeSignatureAction(response, showBubbles);
    } else if (action == "select_and_edit") {
        return applySelectAndEdit(response, showBubbles);
    } else if (action == "select_and_delete") {
        return applySelectAndDelete(response, showBubbles);
    } else if (action == "info" || action == "error") {
        QJsonObject result;
        result["success"] = true;
        result["action"] = action;
        return result;
    }
    return QJsonObject(); // unknown action
}

QJsonObject MidiPilotWidget::applyAiEdits(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("edit");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    QJsonArray events = response["events"].toArray();
    if (events.isEmpty()) {
        result["success"] = false;
        result["error"] = QString("No events provided.");
        return result;
    }

    QString explanation = response["explanation"].toString("MidiPilot edit");

    // Determine target track: prefer AI-specified track, fallback to editor state
    int trackIndex = -1;
    if (response.contains("track")) {
        trackIndex = response["track"].toInt(-1);
    }
    if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks()) {
        trackIndex = NewNoteTool::editTrack();
    }

    // Determine channel: prefer AI-specified, then track's assigned, then UI active
    int channel = -1;
    if (response.contains("channel")) {
        channel = response["channel"].toInt(-1);
    }
    if (channel < 0 && trackIndex >= 0 && trackIndex < activeEditFile()->numTracks()) {
        channel = activeEditFile()->track(trackIndex)->assignedChannel();
    }
    if (channel < 0) {
        channel = NewNoteTool::editChannel();
    }

    MidiTrack *track = nullptr;
    if (trackIndex >= 0 && trackIndex < activeEditFile()->numTracks()) {
        track = activeEditFile()->track(trackIndex);
    } else if (activeEditFile()->numTracks() > 0) {
        track = activeEditFile()->track(0);
    }

    if (!track) {
        result["success"] = false;
        result["error"] = QString("No valid track found.");
        return result;
    }

    // Start protocol action for undo support (each tool call gets its own undo step)
    // Multi-arg arg(): chaining rescans substituted text, so a '%N' inside a
    // track name (file- or model-supplied) would swallow the next placeholder.
    //: undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events
    const UiText protoMsg = UiText::translate("MidiPilotWidget", "%1: Agent insert events - %2 (%3)")
                                .arg(protoPrefix(response))
                                .arg(track->name())
                                .arg(int(events.size()));
    activeEditFile()->protocol()->startNewAction(protoMsg);

    // In simple mode, remove currently selected events (they will be replaced by AI output).
    // In agent mode (showBubbles=false), skip this — each tool call is an independent insert.
    if (showBubbles) {
        QList<MidiEvent *> selected = activeEditSelection()->selectedEvents();
        for (MidiEvent *ev : selected) {
            MidiChannel *ch = activeEditFile()->channel(ev->channel());
            if (ch) ch->removeEvent(ev);
        }
        activeEditSelection()->clearSelection();
    }

    // Deserialize and insert new events
    QList<MidiEvent *> created;
    QStringList skippedErrors;
    bool ok = MidiEventSerializer::deserialize(events, activeEditFile(), track, channel, created, &skippedErrors);

    if (!ok) {
        activeEditFile()->protocol()->endAction();
        if (showBubbles) {
            addChatBubble("system", tr("Warning: Some events could not be applied."));
        }
        result["success"] = false;
        result["error"] = QString("Some events could not be applied.");
        return result;
    }

    // In simple mode, select the newly created events for visual feedback.
    // In agent mode, skip selection to prevent next tool call from deleting these events.
    if (showBubbles) {
        activeEditSelection()->setSelection(created);
    }
    activeEditFile()->protocol()->endAction();

    emit requestRepaint();

    result["success"] = true;
    result["eventsCreated"] = created.size();
    if (!skippedErrors.isEmpty()) {
        result["skipped"] = skippedErrors.size();
        QJsonArray errArr;
        for (const QString &e : skippedErrors)
            errArr.append(e);
        result["skippedErrors"] = errArr;
    }
    result["summary"] = buildMusicalSummary(created);
    return result;
}

QJsonObject MidiPilotWidget::applyAiDeletes(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("delete");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    QJsonArray indices = response["deleteIndices"].toArray();
    if (indices.isEmpty()) {
        result["success"] = false;
        result["error"] = QString("No delete indices provided.");
        return result;
    }

    QString explanation = response["explanation"].toString("MidiPilot delete");

    QList<MidiEvent *> selected = activeEditSelection()->selectedEvents();
    if (selected.isEmpty()) {
        result["success"] = false;
        result["error"] = QString("No events selected.");
        return result;
    }

    // Collect indices to delete (validate bounds)
    QSet<int> toDelete;
    for (const QJsonValue &v : indices) {
        int idx = v.toInt(-1);
        if (idx >= 0 && idx < selected.size()) {
            toDelete.insert(idx);
        }
    }

    if (toDelete.isEmpty()) {
        result["success"] = false;
        result["error"] = QString("No valid indices to delete.");
        return result;
    }

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent delete events (%2)").arg(protoPrefix(response)).arg(int(toDelete.size())));

    // Remove the specified events
    QList<MidiEvent *> remaining;
    for (int i = 0; i < selected.size(); i++) {
        if (toDelete.contains(i)) {
            MidiChannel *ch = activeEditFile()->channel(selected[i]->channel());
            if (ch) ch->removeEvent(selected[i]);
        } else {
            remaining.append(selected[i]);
        }
    }

    activeEditSelection()->clearSelection();
    if (!remaining.isEmpty()) {
        activeEditSelection()->setSelection(remaining);
    }

    activeEditFile()->protocol()->endAction();

    emit requestRepaint();

    result["success"] = true;
    result["eventsDeleted"] = toDelete.size();
    return result;
}

QJsonObject MidiPilotWidget::applyTrackAction(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = response["action"].toString();

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    QString action = response["action"].toString();
    QString explanation = response["explanation"].toString("MidiPilot track action");

    if (action == "create_track") {
        QString trackName = response["trackName"].toString("New Track");
        int channel = response["channel"].toInt(-1);

        activeEditFile()->protocol()->startNewAction(
            UiText::translate("MidiPilotWidget", "%1: Agent create track - %2")
                .arg(protoPrefix(response))
                .arg(trackName));
        activeEditFile()->addTrack();
        MidiTrack *newTrack = activeEditFile()->tracks()->at(activeEditFile()->numTracks() - 1);
        newTrack->setName(trackName);
        if (channel >= 0 && channel <= 15) {
            newTrack->assignChannel(channel);
        }
        activeEditFile()->protocol()->endAction();

        result["success"] = true;
        result["trackIndex"] = activeEditFile()->numTracks() - 1;
        result["hint"] = QString("Remember to insert a program_change at tick 0 to set the instrument sound.");

    } else if (action == "rename_track") {
        int trackIndex = response["trackIndex"].toInt(-1);
        QString newName = response["newName"].toString();

        if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks() || newName.isEmpty()) {
            if (showBubbles) addChatBubble("system", tr("Invalid track index or name for rename."));
            result["success"] = false;
            result["error"] = QString("Invalid track index or name for rename.");
            return result;
        }

        activeEditFile()->protocol()->startNewAction(
            UiText::translate("MidiPilotWidget", "%1: Agent rename track %2 - %3")
                .arg(protoPrefix(response))
                .arg(trackIndex)
                .arg(newName));
        activeEditFile()->track(trackIndex)->setName(newName);
        activeEditFile()->protocol()->endAction();

        result["success"] = true;

    } else if (action == "set_channel") {
        int trackIndex = response["trackIndex"].toInt(-1);
        int channel = response["channel"].toInt(-1);

        if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks()) {
            if (showBubbles) addChatBubble("system", tr("Invalid track index for channel assignment."));
            result["success"] = false;
            result["error"] = QString("Invalid track index for channel assignment.");
            return result;
        }
        if (channel < 0 || channel > 15) {
            if (showBubbles) addChatBubble("system", tr("Channel must be 0-15."));
            result["success"] = false;
            result["error"] = QString("Channel must be 0-15.");
            return result;
        }

        activeEditFile()->protocol()->startNewAction(
            UiText::translate("MidiPilotWidget", "%1: Agent set channel - Track %2 - Ch %3")
                .arg(protoPrefix(response))
                .arg(trackIndex)
                .arg(channel));
        // Snapshot the track so the change is undoable - assignChannel() itself
        // records no ProtocolItem, which would leave this action empty (and
        // therefore discarded). MidiTrack::reloadState restores _assignedChannel.
        MidiTrack *chTrack = activeEditFile()->track(trackIndex);
        ProtocolEntry *chSnap = chTrack->copy();
        chTrack->assignChannel(channel);
        chTrack->protocol(chSnap, chTrack);
        activeEditFile()->protocol()->endAction();

        result["success"] = true;

    } else if (action == "remove_track") {
        int trackIndex = response["trackIndex"].toInt(-1);

        if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks()) {
            if (showBubbles) addChatBubble("system", tr("Invalid track index for remove."));
            result["success"] = false;
            result["error"] = QString("Invalid track index: %1").arg(trackIndex);
            return result;
        }
        if (activeEditFile()->numTracks() <= 1) {
            result["success"] = false;
            result["error"] = QString("Cannot remove the last track of the file.");
            return result;
        }

        MidiTrack *track = activeEditFile()->track(trackIndex);
        QString removedName = track->name();
        activeEditFile()->protocol()->startNewAction(
            UiText::translate("MidiPilotWidget", "%1: Agent remove track %2").arg(protoPrefix(response)).arg(trackIndex));
        // Clear the selection first: any selected events on this track would be
        // dangling pointers once the track (and its events) are gone.
        activeEditSelection()->clearSelection();
        bool ok = activeEditFile()->removeTrack(track);
        activeEditFile()->protocol()->endAction();

        if (!ok) {
            result["success"] = false;
            result["error"] = QString("Track %1 could not be removed.").arg(trackIndex);
            return result;
        }
        result["success"] = true;
        result["removedTrack"] = removedName;
        result["hint"] = QString("Track indices shifted: tracks after %1 moved down by one.").arg(trackIndex);

    } else {
        result["success"] = false;
        result["error"] = QString("Unknown track action: ") + action;
        return result;
    }

    _mainWindow->updateTrackMenu();

    emit requestRepaint();
    return result;
}

QJsonObject MidiPilotWidget::applyMoveToTrack(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("move_to_track");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    int targetTrackIndex = response["trackIndex"].toInt(-1);
    if (targetTrackIndex < 0 || targetTrackIndex >= activeEditFile()->numTracks()) {
        if (showBubbles) addChatBubble("system", tr("Invalid target track index."));
        result["success"] = false;
        result["error"] = QString("Invalid target track index.");
        return result;
    }

    // Collect events to move: use sourceTrackIndex + tick range if provided,
    // otherwise fall back to the current UI selection.
    QList<MidiEvent *> toMove;

    int sourceTrackIndex = response["sourceTrackIndex"].toInt(-1);
    if (sourceTrackIndex >= 0 && sourceTrackIndex < activeEditFile()->numTracks()) {
        MidiTrack *srcTrack = activeEditFile()->track(sourceTrackIndex);
        int startTick = response["startTick"].toInt(0);
        int endTick   = response["endTick"].toInt(INT_MAX);
        // Gather all events on the source track within the tick range
        for (int ch = 0; ch < 19; ch++) {
            MidiChannel *channel = activeEditFile()->channel(ch);
            if (!channel) continue;
            QMultiMap<int, MidiEvent *> *map = channel->eventMap();
            for (auto it = map->begin(); it != map->end(); ++it) {
                int tick = it.key();
                if (tick < startTick) continue;
                if (tick > endTick) break;
                MidiEvent *ev = it.value();
                if (ev->track() == srcTrack) {
                    toMove.append(ev);
                }
            }
        }
    } else {
        toMove = activeEditSelection()->selectedEvents();
    }

    if (toMove.isEmpty()) {
        if (showBubbles) addChatBubble("system", tr("No events found to move."));
        result["success"] = false;
        result["error"] = QString("No events found to move.");
        return result;
    }

    MidiTrack *targetTrack = activeEditFile()->track(targetTrackIndex);

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent move events - %2 (%3)")
            .arg(protoPrefix(response))
            .arg(targetTrack->name())
            .arg(int(toMove.size())));

    // A note is a NoteOn/OffEvent PAIR and both halves must land on the same
    // track: the selection carries NoteOns only and the tick-range scan can
    // catch one half of a note that straddles the range. MidiEvent::setTrack
    // re-parents a single event, so move the partner explicitly (as every
    // MainWindow move-to-track path does); otherwise the split note is written
    // into two chunks and dropped on reload, or hangs when one track is muted.
    QSet<MidiEvent *> moved;
    for (MidiEvent *ev : toMove) {
        if (moved.contains(ev)) continue;
        moved.insert(ev);
        ev->setTrack(targetTrack, true); // toProtocol=true so the move is undoable
        MidiEvent *partner = nullptr;
        if (OnEvent *on = dynamic_cast<OnEvent *>(ev)) {
            partner = on->offEvent();
        } else if (OffEvent *off = dynamic_cast<OffEvent *>(ev)) {
            partner = off->onEvent();
        }
        if (partner && !moved.contains(partner)) {
            moved.insert(partner);
            partner->setTrack(targetTrack, true);
        }
    }

    activeEditFile()->protocol()->endAction();

    emit requestRepaint();

    result["success"] = true;
    result["eventsMoved"] = toMove.size();
    return result;
}

QJsonObject MidiPilotWidget::applyTempoAction(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("set_tempo");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    // 51.2 (v2.5.0): the tempo is stored as whole microseconds per quarter
    // note. Callers pass either that exact value or a BPM that may be
    // fractional; an integer-only BPM made every non-integral tempo drift
    // when a model copied a tempo map (120.5 BPM became 120).
    const QJsonValue usValue = response.value(QStringLiteral("microsecondsPerQuarter"));
    const QJsonValue bpmValue = response.value(QStringLiteral("bpm"));
    const bool hasUs = !usValue.isUndefined() && !usValue.isNull();
    const bool hasBpm = !bpmValue.isUndefined() && !bpmValue.isNull();
    // 24-bit tempo field; the lower bound is the 999 BPM ceiling below.
    constexpr int kMinMicros = 60060;
    constexpr int kMaxMicros = 16777215;
    // English in the tool result, translated in the chat bubble (I18N-067)
    UiText tempoError;
    int micros = -1;
    if (hasUs && hasBpm) {
        tempoError = UiText::translate("MidiPilotWidget", "Pass either bpm or microsecondsPerQuarter, not both.");
    } else if (hasUs) {
        micros = usValue.toInt(-1); // -1 for a non-integral value
        if (micros < kMinMicros || micros > kMaxMicros) {
            tempoError = UiText::translate("MidiPilotWidget", "Invalid microsecondsPerQuarter (must be an integer "
                                        "60060-16777215; 500000 = 120 BPM).");
        }
    } else if (hasBpm) {
        const double bpm = bpmValue.toDouble(-1);
        if (!bpmValue.isDouble() || bpm < 1 || bpm > 999) {
            tempoError = UiText::translate("MidiPilotWidget", "Invalid BPM value (must be 3.58-999).");
        } else {
            micros = qRound(60000000.0 / bpm);
            if (micros > kMaxMicros) {
                tempoError = UiText::translate("MidiPilotWidget", "A tempo below 3.58 BPM cannot be stored in a "
                                            "MIDI file.");
            }
        }
    } else {
        tempoError = UiText::translate("MidiPilotWidget", "Give the tempo as bpm or as microsecondsPerQuarter.");
    }
    if (!tempoError.isEmpty()) {
        if (showBubbles) addChatBubble("system", tempoError.display());
        result["success"] = false;
        result["error"] = tempoError.english();
        return result;
    }
    const double exactBpm = 60000000.0 / micros;
    const QString bpmText = QString::number(exactBpm, 'g', 6);

    int tick = response["tick"].toInt(0);
    if (tick < 0) tick = 0;

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent set tempo - %2 BPM").arg(protoPrefix(response)).arg(bpmText));

    // Check if there's already a tempo event at this tick
    QMultiMap<int, MidiEvent *> *tempoMap = activeEditFile()->tempoEvents();
    TempoChangeEvent *existing = nullptr;
    if (tempoMap) {
        auto it = tempoMap->find(tick);
        if (it != tempoMap->end()) {
            existing = dynamic_cast<TempoChangeEvent *>(it.value());
        }
    }

    if (existing) {
        // Modify existing tempo event - exact value, setBeats() would round
        existing->setMicrosPerQuarter(micros);
    } else {
        // Create new tempo event
        MidiTrack *track = activeEditFile()->track(0);
        TempoChangeEvent *ev = new TempoChangeEvent(17, micros, track);
        activeEditFile()->channel(17)->insertEvent(ev, tick);
    }

    activeEditFile()->protocol()->endAction();
    activeEditFile()->calcMaxTime();

    emit requestRepaint();

    result["success"] = true;
    result["microsecondsPerQuarter"] = micros; // authoritative
    result["bpm"] = exactBpm;                   // derived, for display
    result["tick"] = tick;
    return result;
}

QJsonObject MidiPilotWidget::applyTimeSignatureAction(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("set_time_signature");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    int num = response["numerator"].toInt(-1);
    int denomActual = response["denominator"].toInt(-1);

    if (num <= 0 || num > 32) {
        if (showBubbles) addChatBubble("system", tr("Invalid numerator (must be 1-32)."));
        result["success"] = false;
        result["error"] = QString("Invalid numerator (must be 1-32).");
        return result;
    }

    // Convert musical denominator (4=quarter, 8=eighth) to MIDI power-of-2
    int denomMidi = -1;
    if (denomActual == 1) denomMidi = 0;
    else if (denomActual == 2) denomMidi = 1;
    else if (denomActual == 4) denomMidi = 2;
    else if (denomActual == 8) denomMidi = 3;
    else if (denomActual == 16) denomMidi = 4;
    else if (denomActual == 32) denomMidi = 5;
    else {
        if (showBubbles) addChatBubble("system", tr("Invalid denominator (must be 1, 2, 4, 8, 16, or 32)."));
        result["success"] = false;
        result["error"] = QString("Invalid denominator (must be 1, 2, 4, 8, 16, or 32).");
        return result;
    }

    int tick = response["tick"].toInt(0);
    if (tick < 0) tick = 0;

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent set time sig - %2/%3")
            .arg(protoPrefix(response))
            .arg(num)
            .arg(denomActual));

    // Check if there's already a time signature event at this tick
    QMultiMap<int, MidiEvent *> *tsMap = activeEditFile()->timeSignatureEvents();
    TimeSignatureEvent *existing = nullptr;
    if (tsMap) {
        auto it = tsMap->find(tick);
        if (it != tsMap->end()) {
            existing = dynamic_cast<TimeSignatureEvent *>(it.value());
        }
    }

    if (existing) {
        // Modify existing time signature
        existing->setNumerator(num);
        existing->setDenominator(denomMidi);
    } else {
        // Create new time signature event
        MidiTrack *track = activeEditFile()->track(0);
        TimeSignatureEvent *ev = new TimeSignatureEvent(18, num, denomMidi, 24, 8, track);
        activeEditFile()->channel(18)->insertEvent(ev, tick);
    }

    activeEditFile()->protocol()->endAction();

    emit requestRepaint();

    result["success"] = true;
    result["numerator"] = num;
    result["denominator"] = denomActual;
    return result;
}

QJsonObject MidiPilotWidget::applySelectAndEdit(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("select_and_edit");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    int trackIndex = response["trackIndex"].toInt(-1);
    int startTick = response["startTick"].toInt(-1);
    int endTick = response["endTick"].toInt(-1);
    QJsonArray events = response["events"].toArray();

    if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks()) {
        if (showBubbles) addChatBubble("system", tr("Invalid track index for select_and_edit."));
        result["success"] = false;
        result["error"] = QString("Invalid track index for select_and_edit.");
        return result;
    }
    if (startTick < 0 || endTick < startTick) {
        if (showBubbles) addChatBubble("system", tr("Invalid tick range for select_and_edit."));
        result["success"] = false;
        result["error"] = QString("Invalid tick range for select_and_edit.");
        return result;
    }
    if (events.isEmpty()) {
        if (showBubbles) addChatBubble("system", tr("No events provided for select_and_edit."));
        result["success"] = false;
        result["error"] = QString("No events provided for select_and_edit.");
        return result;
    }

    MidiTrack *targetTrack = activeEditFile()->track(trackIndex);
    int channel = targetTrack->assignedChannel();
    if (channel < 0) channel = NewNoteTool::editChannel();

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent edit events - %2 (%3)")
            .arg(protoPrefix(response))
            .arg(targetTrack->name())
            .arg(int(events.size())));

    // Find and remove existing events in the tick range on this track
    QList<MidiEvent *> *allEvents = activeEditFile()->eventsBetween(startTick, endTick);
    if (allEvents) {
        for (MidiEvent *ev : *allEvents) {
            // Skip OffEvents, tempo/time sig/meta channels
            if (dynamic_cast<OffEvent *>(ev)) continue;
            if (ev->channel() >= 16) continue;
            // Only remove events on the target track
            if (ev->track() != targetTrack) continue;

            MidiChannel *ch = activeEditFile()->channel(ev->channel());
            if (ch) ch->removeEvent(ev);
        }
        delete allEvents;
    }

    // Deserialize and insert new events
    activeEditSelection()->clearSelection();
    QList<MidiEvent *> created;
    QStringList skippedErrors;
    MidiEventSerializer::deserialize(events, activeEditFile(), targetTrack, channel, created, &skippedErrors);

    if (!created.isEmpty()) {
        activeEditSelection()->setSelection(created);
    }

    activeEditFile()->protocol()->endAction();

    emit requestRepaint();

    result["success"] = true;
    result["eventsCreated"] = created.size();
    if (!skippedErrors.isEmpty()) {
        result["skipped"] = skippedErrors.size();
        QJsonArray errArr;
        for (const QString &e : skippedErrors)
            errArr.append(e);
        result["skippedErrors"] = errArr;
    }
    result["summary"] = buildMusicalSummary(created);
    return result;
}

QJsonObject MidiPilotWidget::applySelectAndDelete(const QJsonObject &response, bool showBubbles) {
    QJsonObject result;
    result["action"] = QString("select_and_delete");

    if (!activeEditFile()) {
        result["success"] = false;
        result["error"] = QString("No file loaded.");
        return result;
    }

    int trackIndex = response["trackIndex"].toInt(-1);
    int startTick = response["startTick"].toInt(-1);
    int endTick = response["endTick"].toInt(-1);

    if (trackIndex < 0 || trackIndex >= activeEditFile()->numTracks()) {
        if (showBubbles) addChatBubble("system", tr("Invalid track index for select_and_delete."));
        result["success"] = false;
        result["error"] = QString("Invalid track index for select_and_delete.");
        return result;
    }
    if (startTick < 0 || endTick < startTick) {
        if (showBubbles) addChatBubble("system", tr("Invalid tick range for select_and_delete."));
        result["success"] = false;
        result["error"] = QString("Invalid tick range for select_and_delete.");
        return result;
    }

    // MCP-ARGS-001: optional event-kind filter (null = every kind), checked
    // before the protocol action opens so a bad filter leaves no empty step.
    QSet<QString> kindFilter;
    QString kindError;
    if (!EventKindFilter::parse(response.value(QStringLiteral("types")), &kindFilter, &kindError)) {
        result["success"] = false;
        result["error"] = kindError;
        return result;
    }

    MidiTrack *targetTrack = activeEditFile()->track(trackIndex);

    activeEditFile()->protocol()->startNewAction(
        UiText::translate("MidiPilotWidget", "%1: Agent delete events - %2")
            .arg(protoPrefix(response))
            .arg(targetTrack->name()));

    // Find and remove events in the tick range on this track
    QList<MidiEvent *> *allEvents = activeEditFile()->eventsBetween(startTick, endTick);
    int deletedCount = 0;
    if (allEvents) {
        for (MidiEvent *ev : *allEvents) {
            if (dynamic_cast<OffEvent *>(ev)) continue;
            if (ev->channel() >= 16) continue;
            if (ev->track() != targetTrack) continue;
            if (!EventKindFilter::matches(ev, kindFilter)) continue;

            MidiChannel *ch = activeEditFile()->channel(ev->channel());
            if (ch) {
                ch->removeEvent(ev);
                deletedCount++;
            }
        }
        delete allEvents;
    }

    activeEditSelection()->clearSelection();

    activeEditFile()->protocol()->endAction();

    if (deletedCount == 0) {
        // English in the tool result, translated in the chat bubble (I18N-068)
        const UiText none = kindFilter.isEmpty()
            ? UiText::translate("MidiPilotWidget", "No events found in the specified range.")
            : UiText::translate("MidiPilotWidget",
                  "No events of the requested types found in the specified range.");
        if (showBubbles) addChatBubble("system", none.display());
        result["success"] = false;
        result["error"] = none.english();
    } else {
        result["success"] = true;
        result["eventsDeleted"] = deletedCount;
    }

    emit requestRepaint();
    return result;
}

// === Context Window Management ===

int MidiPilotWidget::messageBudgetChars(const QJsonObject &message)
{
    const QJsonValue content = message.value(QStringLiteral("content"));
    if (content.isArray())
        return ChatAttachments::estimateTokens(content) * 4;
    return content.toString().length();
}

QJsonArray MidiPilotWidget::truncateHistory(const QJsonArray &history, int contextWindow,
                                            int systemPromptChars) const
{
    if (history.isEmpty())
        return history;

    // Estimate total chars, then tokens (~4 chars per token). A message with
    // attachments counts their token estimate (Phase 52) - its content is a
    // part array, which toString() read as empty.
    int totalChars = 0;
    for (const QJsonValue &v : history) {
        QJsonObject msg = v.toObject();
        totalChars += messageBudgetChars(msg);
        // Tool calls and tool results can be large
        if (msg.contains(QStringLiteral("tool_calls")))
            totalChars += QJsonDocument(msg[QStringLiteral("tool_calls")].toArray()).toJson().size();
    }

    int estimatedTokens = totalChars / 4;
    // Subtract system prompt tokens from budget, then reserve 25% for new request + response
    int sysPromptTokens = systemPromptChars / 4;
    // Clamp: a system prompt larger than the window must not yield a negative
    // budget (the arithmetic below multiplies it back into a char count).
    int availableTokens = qMax(0, contextWindow - sysPromptTokens);
    int maxHistoryTokens = static_cast<int>(availableTokens * 0.75);

    if (estimatedTokens <= maxHistoryTokens)
        return history; // fits fine

    // Sliding window: keep first 2 messages (task context) + as many recent messages as fit
    QJsonArray truncated;
    int keepFront = qMin(2, history.size());

    // Calculate chars for front messages
    int frontChars = 0;
    for (int i = 0; i < keepFront; i++) {
        frontChars += messageBudgetChars(history[i].toObject());
    }

    // Fill from the back with remaining budget
    int budgetChars = qMax(0, maxHistoryTokens * 4 - frontChars);
    QList<int> backIndices;
    int backChars = 0;
    for (int i = history.size() - 1; i >= keepFront; i--) {
        int msgChars = messageBudgetChars(history[i].toObject());
        // The newest message is the CURRENT turn's instruction (agent mode builds
        // the request from this history alone), so it is kept even when it does
        // not fit - dropping it would make the agent re-execute the previous turn,
        // and with nothing kept from the back the truncation marker was skipped too.
        if (backChars + msgChars > budgetChars && !backIndices.isEmpty())
            break;
        backChars += msgChars;
        backIndices.prepend(i);
    }

    // Build truncated array
    for (int i = 0; i < keepFront; i++)
        truncated.append(history[i]);

    if (!backIndices.isEmpty() && backIndices.first() > keepFront) {
        // Insert marker for dropped messages
        QJsonObject marker;
        marker[QStringLiteral("role")] = QStringLiteral("system");
        int dropped = backIndices.first() - keepFront;
        marker[QStringLiteral("content")] = QStringLiteral("[Context truncated — %1 older messages removed to fit context window]")
                                                .arg(dropped);
        truncated.append(marker);
    }

    for (int idx : backIndices)
        truncated.append(history[idx]);

    return truncated;
}

// === Persistent Conversation History ===

void MidiPilotWidget::resetTurnState()
{
    _turnReasoning.clear();
    _turnSteps = QJsonArray();
    _turnStartMs = QDateTime::currentMSecsSinceEpoch();
    _turnStreamed = false;
    _turnEffort = _client ? _client->reasoningEffort() : QString();
    _turnProvider = _client ? _client->provider() : QString();
    _turnModel = _client ? _client->model() : QString();
}

void MidiPilotWidget::finalizeTurn(const QString &finalText, const QString &status)
{
    Q_UNUSED(finalText);
    // NB: do NOT clear _runOriginFile here. In simple mode finalizeTurn() runs in
    // onResponseReceived BEFORE the response is parsed and applied (dispatchAction),
    // so clearing it here would un-pin the edit target before the edit lands. It is
    // overwritten at the next send and cleared on abort / origin-close instead.
    // Anchor the turn to the just-appended assistant message so that on
    // reload we know which message in `messages[]` it belongs to.
    int assistantIndex = _conversationHistory.size() - 1;
    if (assistantIndex < 0)
        return;

    QJsonObject turn;
    turn[QStringLiteral("assistantIndex")] = assistantIndex;
    turn[QStringLiteral("status")] = status;
    if (!_turnReasoning.isEmpty())
        turn[QStringLiteral("reasoning")] = _turnReasoning;
    if (!_turnSteps.isEmpty())
        turn[QStringLiteral("steps")] = _turnSteps;
    turn[QStringLiteral("streamed")] = _turnStreamed;
    if (_turnStartMs > 0) {
        qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - _turnStartMs;
        if (elapsed >= 0)
            turn[QStringLiteral("latencyMs")] = static_cast<qint64>(elapsed);
    }
    if (!_turnEffort.isEmpty()) turn[QStringLiteral("effort")] = _turnEffort;
    if (!_turnProvider.isEmpty()) turn[QStringLiteral("provider")] = _turnProvider;
    if (!_turnModel.isEmpty()) turn[QStringLiteral("model")] = _turnModel;
    turn[QStringLiteral("promptTokens")] = _lastPromptTokens;
    turn[QStringLiteral("completionTokens")] = _lastCompletionTokens;
    _turns.append(turn);

    // Reset accumulators so a stray late callback can't pollute the next turn.
    _turnReasoning.clear();
    _turnSteps = QJsonArray();
    _turnStartMs = 0;
    _turnStreamed = false;
}

void MidiPilotWidget::dropRefusedAttachments(const AiError &error)
{
    // The refused message stays in the history that goes out with every later
    // request: a model that cannot read the file (or a request grown too large)
    // would refuse each of them, and the chat - saved that way - could only be
    // abandoned. Its text stays; pictures and files are taken out.
    if (!ChatAttachments::isContentRefusal(error.httpStatus)) {
        return;
    }
    for (int i = _conversationHistory.size() - 1; i >= 0; --i) {
        QJsonObject msg = _conversationHistory.at(i).toObject();
        if (msg.value(QStringLiteral("role")).toString() != QLatin1String("user")) {
            continue;
        }
        QStringList removed;
        const QJsonValue content = ChatAttachments::withoutImageAndFileParts(
            msg.value(QStringLiteral("content")), _attachmentImageNames, &removed);
        if (removed.isEmpty()) {
            return;
        }
        msg[QStringLiteral("content")] = content;
        _conversationHistory[i] = msg;
        QStringList shownNames;
        for (const QString &name : removed) {
            shownNames << (name == ChatAttachments::unnamedImageName()
                               ? tr("image", "an attached picture without a name")
                               : name);
        }
        //: %1 = the file names
        addChatBubble(QStringLiteral("system"),
                      tr("%n attachment(s) left the conversation, so the next message can be sent: %1. "
                         "Attach them again for a model that reads them.",
                         nullptr, int(removed.size()))
                          .arg(shownNames.join(QStringLiteral(", "))));
        scheduleSave();
        return;
    }
}

void MidiPilotWidget::scheduleSave()
{
    if (_conversationHistory.isEmpty())
        return;
    if (_conversationId.isEmpty())
        _conversationId = ConversationStore::generateId();
    _saveTimer->start();
}

void MidiPilotWidget::doSaveConversation()
{
    if (_conversationId.isEmpty() || _conversationHistory.isEmpty())
        return;

    QJsonObject data;
    data[QStringLiteral("id")] = _conversationId;
    data[QStringLiteral("updated")] = QDateTime::currentDateTime().toString(Qt::ISODate);

    QString title;
    for (int i = 0; i < _conversationHistory.size(); i++) {
        QJsonObject msg = _conversationHistory[i].toObject();
        if (msg[QStringLiteral("role")].toString() == QStringLiteral("user")) {
            // primaryText: a message with attachments is a part array whose
            // first part is the user's own message (Phase 52).
            title = ConversationStore::titleFromMessage(
                ChatAttachments::primaryText(msg[QStringLiteral("content")]));
            break;
        }
    }
    data[QStringLiteral("title")] = title;

    QJsonObject existing = ConversationStore::loadConversation(_conversationId);
    if (existing.contains(QStringLiteral("created")))
        data[QStringLiteral("created")] = existing[QStringLiteral("created")];
    else
        data[QStringLiteral("created")] = QDateTime::currentDateTime().toString(Qt::ISODate);

    data[QStringLiteral("midiFile")] = _file ? _file->path() : QString();
    data[QStringLiteral("model")] = _client->model();
    data[QStringLiteral("provider")] = _client->provider();

    // Phase 52: attachments are written as files into the conversation's own
    // folder next to its JSON; the saved messages keep references only (the
    // history list parses every JSON file, so inline data would slow it down).
    const QString attachmentDir = ConversationStore::attachmentDir(_conversationId);
    QJsonArray storedMessages;
    bool attachmentsSaved = true;
    for (const QJsonValue &v : std::as_const(_conversationHistory)) {
        QJsonObject msg = v.toObject();
        const QJsonValue content = msg.value(QStringLiteral("content"));
        if (content.isArray() && !attachmentDir.isEmpty()) {
            bool ok = true;
            msg[QStringLiteral("content")] = ChatAttachments::toStoredContent(
                content, attachmentDir, _attachmentImageNames, &ok);
            attachmentsSaved = attachmentsSaved && ok;
        }
        storedMessages.append(msg);
    }
    data[QStringLiteral("messages")] = storedMessages;
    if (!attachmentsSaved)
        setStatus(tr("Some attachments could not be saved with the conversation"), "notice");

    QJsonObject usage;
    usage[QStringLiteral("prompt")] = _totalPromptTokens;
    usage[QStringLiteral("completion")] = _totalCompletionTokens;
    data[QStringLiteral("tokenUsage")] = usage;

    // Persist per-turn metadata (reasoning text, agent steps, latency,
    // streaming flag, effort, provider/model) so reopening a conversation
    // shows the live thoughts and tool steps that produced each answer.
    if (!_turns.isEmpty())
        data[QStringLiteral("turns")] = _turns;

    ConversationStore::saveConversation(data);
}

// Lightweight scrollable, date-grouped popup for conversation history.
// Uses a frameless QDialog anchored near the triggering button so it
// behaves like a popup but is fully scrollable and supports search.
// Conversations are grouped by human-readable date buckets (Today /
// Yesterday / weekday / Month Year). Each row has a title, metadata line,
// Load button, and a trash icon. A search box filters rows in real time.
void MidiPilotWidget::showHistoryMenu()
{
    QList<ConversationStore::ConversationMeta> conversations = ConversationStore::listConversations();

    bool dark = Appearance::shouldUseDarkMode();
    const QString bgCol      = dark ? QStringLiteral("#2D2D30") : QStringLiteral("#FFFFFF");
    const QString fgCol      = dark ? QStringLiteral("#E0E0E0") : QStringLiteral("#222222");
    const QString dimCol     = dark ? QStringLiteral("#999999") : QStringLiteral("#666666");
    const QString borderCol  = dark ? QStringLiteral("#3F3F46") : QStringLiteral("#CFCFCF");
    const QString hoverCol   = dark ? QStringLiteral("#3E3E42") : QStringLiteral("#F0F0F0");
    const QString accentCol  = dark ? QStringLiteral("#4EC9B0") : QStringLiteral("#0B6E5C");
    const QString headerBg   = dark ? QStringLiteral("#252526") : QStringLiteral("#F6F6F6");

    QDialog *dlg = new QDialog(this, Qt::Popup);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->setMinimumSize(420, 480);  // grows when translated texts need more
    dlg->resize(420, 480);
    dlg->setStyleSheet(QString("QDialog { background-color: %1; border: 1px solid %2; }")
                       .arg(bgCol, borderCol));

    QVBoxLayout *rootLayout = new QVBoxLayout(dlg);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // ---- Header with title + search -------------------------------------
    QWidget *header = new QWidget(dlg);
    header->setStyleSheet(QString("background-color: %1; border-bottom: 1px solid %2;")
                          .arg(headerBg, borderCol));
    QVBoxLayout *headerLayout = new QVBoxLayout(header);
    headerLayout->setContentsMargins(10, 8, 10, 8);
    headerLayout->setSpacing(6);

    QLabel *title = new QLabel(tr("Conversation history"), header);
    title->setStyleSheet(QString("color: %1; font-weight: bold; font-size: 13px;").arg(fgCol));
    headerLayout->addWidget(title);

    QLineEdit *search = new QLineEdit(header);
    search->setPlaceholderText(tr("Search…"));
    search->setStyleSheet(QString(
        "QLineEdit { background-color: %1; color: %2; border: 1px solid %3; "
        "            border-radius: 3px; padding: 4px 6px; font-size: 12px; }"
        "QLineEdit:focus { border: 1px solid %4; }")
        .arg(bgCol, fgCol, borderCol, accentCol));
    headerLayout->addWidget(search);
    rootLayout->addWidget(header);

    // ---- Scrollable list -------------------------------------------------
    QScrollArea *scroll = new QScrollArea(dlg);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet(QString("QScrollArea { background-color: %1; }").arg(bgCol));
    QWidget *listContainer = new QWidget(scroll);
    QVBoxLayout *listLayout = new QVBoxLayout(listContainer);
    listLayout->setContentsMargins(0, 0, 0, 0);
    listLayout->setSpacing(0);

    if (conversations.isEmpty()) {
        QLabel *empty = new QLabel(tr("No saved conversations"), listContainer);
        empty->setAlignment(Qt::AlignCenter);
        empty->setStyleSheet(QString("color: %1; padding: 40px 10px; font-style: italic;").arg(dimCol));
        listLayout->addWidget(empty);
        listLayout->addStretch();
    } else {
        // Group conversations by date bucket. Keep insertion order by using
        // a vector of (bucket, list). Buckets are produced sequentially as
        // we walk the (already newest-first) conversation list.
        auto bucketForDate = [](const QDateTime &dt) -> QString {
            QDate today = QDate::currentDate();
            QDate d = dt.date();
            if (d == today) return MidiPilotWidget::tr("Today");
            if (d == today.addDays(-1)) return MidiPilotWidget::tr("Yesterday");
            // day and month names in the interface language (a format string
            // alone gives the English names)
            if (d >= today.addDays(-6)) return QLocale().toString(dt, QStringLiteral("dddd"));
            if (d.year() == today.year()) return QLocale().toString(dt, QStringLiteral("MMMM"));
            return QLocale().toString(dt, QStringLiteral("MMMM yyyy"));
        };

        struct Bucket {
            QString name;
            QList<ConversationStore::ConversationMeta> items;
        };
        QList<Bucket> buckets;
        for (const auto &conv : conversations) {
            QString b = bucketForDate(conv.updated);
            if (buckets.isEmpty() || buckets.last().name != b)
                buckets.append({ b, {} });
            buckets.last().items.append(conv);
        }

        // Store rows so the search filter can show/hide them. Each row also
        // tracks its parent header so empty headers can be hidden.
        // The trash button deleteLater()s its row while the filter lambda keeps
        // running for the popup's lifetime: the row pointer is a QPointer (nulls
        // on destruction, skipped below) and the list is shared so the trash
        // handler can re-run the header pass for its bucket.
        struct Row { QPointer<QWidget> widget; QLabel *headerLabel; QString hay; };
        auto rows = QSharedPointer<QList<Row>>::create();
        QList<QLabel *> allHeaders;

        for (const Bucket &b : buckets) {
            QLabel *hdr = new QLabel(b.name.toUpper(), listContainer);
            hdr->setStyleSheet(QString(
                "color: %1; background-color: %2; font-size: 10px; "
                "font-weight: bold; letter-spacing: 1px; "
                "padding: 8px 12px 4px 12px;")
                .arg(dimCol, headerBg));
            listLayout->addWidget(hdr);
            allHeaders.append(hdr);

            for (const auto &conv : b.items) {
                QString convId = conv.id;
                QString convTitle = conv.title.isEmpty()
                    ? tr("(untitled)") : conv.title;

                QWidget *row = new QWidget(listContainer);
                row->setStyleSheet(QString(
                    "QWidget#histRow { border-bottom: 1px solid %1; }"
                    "QWidget#histRow:hover { background-color: %2; }")
                    .arg(borderCol, hoverCol));
                row->setObjectName(QStringLiteral("histRow"));

                QHBoxLayout *rowLayout = new QHBoxLayout(row);
                rowLayout->setContentsMargins(12, 6, 8, 6);
                rowLayout->setSpacing(8);

                QVBoxLayout *textLayout = new QVBoxLayout();
                textLayout->setContentsMargins(0, 0, 0, 0);
                textLayout->setSpacing(1);

                QLabel *titleLbl = new QLabel(convTitle, row);
                titleLbl->setStyleSheet(QString("color: %1; font-size: 12px;").arg(fgCol));
                titleLbl->setToolTip(convTitle);
                // Truncate very long titles so the row doesn't blow up.
                QFontMetrics fm(titleLbl->font());
                QString elided = fm.elidedText(convTitle, Qt::ElideRight, 300);
                titleLbl->setText(elided);
                textLayout->addWidget(titleLbl);

                QString meta = conv.updated.toString(QStringLiteral("HH:mm"));
                if (!conv.model.isEmpty())
                    meta += QStringLiteral(" · ") + conv.model;
                meta += QStringLiteral(" · ") + tr("%n msg(s)", nullptr, int(conv.messageCount));
                QLabel *metaLbl = new QLabel(meta, row);
                metaLbl->setStyleSheet(QString("color: %1; font-size: 10px;").arg(dimCol));
                textLayout->addWidget(metaLbl);
                rowLayout->addLayout(textLayout, 1);

                // Primary action — load conversation. Styled as a subtle
                // text button so the row stays lightweight.
                QPushButton *loadBtn = new QPushButton(tr("Open"), row);
                loadBtn->setCursor(Qt::PointingHandCursor);
                loadBtn->setFlat(true);
                loadBtn->setFixedHeight(24);
                loadBtn->setStyleSheet(QString(
                    "QPushButton { background: transparent; color: %1; "
                    "              border: 1px solid %2; border-radius: 3px; "
                    "              padding: 2px 10px; font-size: 11px; }"
                    "QPushButton:hover { background-color: %1; color: %3; }")
                    .arg(accentCol, borderCol, bgCol));
                rowLayout->addWidget(loadBtn);

                QPushButton *deleteBtn = new QPushButton(row);
                deleteBtn->setText(QStringLiteral("🗑"));
                deleteBtn->setFixedSize(24, 24);
                deleteBtn->setCursor(Qt::PointingHandCursor);
                deleteBtn->setToolTip(tr("Delete conversation"));
                deleteBtn->setFlat(true);
                deleteBtn->setStyleSheet(QString(
                    "QPushButton { background: transparent; color: %1; border: none; "
                    "              font-size: 13px; border-radius: 3px; }"
                    "QPushButton:hover { background-color: #C94545; color: white; }")
                    .arg(dimCol));
                rowLayout->addWidget(deleteBtn);

                QObject::connect(loadBtn, &QPushButton::clicked, dlg,
                                 [this, convId, dlg]() {
                    loadConversation(convId);
                    dlg->close();
                });
                QObject::connect(deleteBtn, &QPushButton::clicked, dlg,
                                 [convId, row, hdr, rows]() {
                    ConversationStore::deleteConversation(convId);
                    row->hide();
                    row->deleteLater();
                    // Hide the bucket header when its last (still shown) row is gone;
                    // the search filter only re-evaluates headers on a keystroke.
                    bool anyVisible = false;
                    for (const auto &r : *rows) {
                        if (r.headerLabel == hdr && r.widget && r.widget != row
                                && !r.widget->isHidden()) {
                            anyVisible = true;
                            break;
                        }
                    }
                    hdr->setVisible(anyVisible);
                });

                listLayout->addWidget(row);
                rows->append({ row, hdr,
                               (convTitle + QStringLiteral(" ") + meta).toLower() });
            }
        }

        listLayout->addStretch();

        // Live filtering: hide non-matching rows; hide headers whose rows
        // are all filtered out.
        QObject::connect(search, &QLineEdit::textChanged, dlg,
                         [rows, allHeaders](const QString &q) {
            QString needle = q.trimmed().toLower();
            QHash<QLabel *, int> visibleCount;
            for (QLabel *h : allHeaders) visibleCount[h] = 0;
            for (const auto &r : *rows) {
                if (!r.widget) continue; // row deleted via the trash button
                bool match = needle.isEmpty() || r.hay.contains(needle);
                r.widget->setVisible(match);
                if (match) visibleCount[r.headerLabel]++;
            }
            for (QLabel *h : allHeaders)
                h->setVisible(visibleCount.value(h, 0) > 0);
        });
    }

    scroll->setWidget(listContainer);
    rootLayout->addWidget(scroll, 1);

    // ---- Footer with "Clear all" ----------------------------------------
    if (!conversations.isEmpty()) {
        QWidget *footer = new QWidget(dlg);
        footer->setStyleSheet(QString("background-color: %1; border-top: 1px solid %2;")
                              .arg(headerBg, borderCol));
        QHBoxLayout *footerLayout = new QHBoxLayout(footer);
        footerLayout->setContentsMargins(10, 6, 10, 6);
        footerLayout->addStretch();
        QPushButton *clearAll = new QPushButton(tr("Clear all history"), footer);
        clearAll->setCursor(Qt::PointingHandCursor);
        clearAll->setStyleSheet(QString(
            "QPushButton { background: transparent; color: %1; border: none; "
            "              font-size: 11px; padding: 4px 8px; }"
            "QPushButton:hover { color: #C94545; text-decoration: underline; }")
            .arg(dimCol));
        footerLayout->addWidget(clearAll);
        rootLayout->addWidget(footer);

        QObject::connect(clearAll, &QPushButton::clicked, dlg, [this, dlg]() {
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setWindowTitle(tr("Clear History"));
            msgBox.setText(tr("Delete all saved conversations?"));
            msgBox.setInformativeText(tr("This cannot be undone."));
            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
            msgBox.setDefaultButton(QMessageBox::Cancel);
            if (msgBox.exec() == QMessageBox::Yes) {
                ConversationStore::deleteAll();
                dlg->close();
            }
        });
    }

    // Position the popup near the cursor (which is at the button).
    QPoint pos = QCursor::pos();
    // Anchor so the popup opens upward if near the bottom of the screen.
    QRect screen = QApplication::primaryScreen()->availableGeometry();
    int x = qBound(screen.left() + 4, pos.x() - dlg->width() + 20,
                   screen.right() - dlg->width() - 4);
    int y = pos.y() + 8;
    if (y + dlg->height() > screen.bottom())
        y = pos.y() - dlg->height() - 8;
    dlg->move(x, y);
    dlg->show();
    search->setFocus();
}

void MidiPilotWidget::loadConversation(const QString &id)
{
    QJsonObject data = ConversationStore::loadConversation(id);
    if (data.isEmpty())
        return;

    // Never rebuild the chat while a request is streaming - the live callbacks
    // still hold _thoughtLabel / _streamBubble / _agentStepsWidget pointers
    // (same hazard as onNewChat / BUG-MIDIPILOT-001). Abort first, then let the
    // user re-open the conversation once it has settled.
    // Same for a pending simple-mode retry (client not busy during the backoff):
    // without this the timer would append its turn to the conversation just loaded.
    if (_isAgentRunning || _simpleRetryPending || (_client && _client->isBusy())) {
        abortActiveRequest();
        setStatus(tr("Stopped the running request — open the conversation again to load it"),
                  "notice");
        return;
    }

    _conversationHistory = QJsonArray();
    _entries.clear();
    _lastPromptTokens = 0;
    _lastCompletionTokens = 0;
    _totalPromptTokens = 0;
    _totalCompletionTokens = 0;

    while (_chatLayout->count() > 1) {
        QLayoutItem *item = _chatLayout->takeAt(1);
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }
    // The clear loop just deleted the streaming/thought widgets (both live in
    // _chatLayout); null the members and stop the cursor timer so no dangling
    // pointer survives the rebuild (MP-02 use-after-free).
    _streamBubble = nullptr;
    _thoughtLabel = nullptr;
    if (_thoughtCursorTimer) _thoughtCursorTimer->stop();

    _conversationId = id;
    _conversationHistory = data[QStringLiteral("messages")].toArray();
    _turns = data[QStringLiteral("turns")].toArray();

    // Phase 52: attachment references become data parts again, from the
    // files next to the conversation (a file that is gone reloads as a short
    // text line, so the chat can still be read and continued).
    _attachmentImageNames.clear();
    {
        const QString attachmentDir = ConversationStore::attachmentDir(id);
        for (int i = 0; i < _conversationHistory.size(); ++i) {
            QJsonObject msg = _conversationHistory[i].toObject();
            if (!msg.value(QStringLiteral("content")).isArray())
                continue;
            msg[QStringLiteral("content")] = ChatAttachments::fromStoredContent(
                msg.value(QStringLiteral("content")), attachmentDir, &_attachmentImageNames);
            _conversationHistory[i] = msg;
        }
    }

    QJsonObject tokUsage = data[QStringLiteral("tokenUsage")].toObject();
    _totalPromptTokens = tokUsage[QStringLiteral("prompt")].toInt();
    _totalCompletionTokens = tokUsage[QStringLiteral("completion")].toInt();
    updateTokenLabel();

    // Index turns by assistantIndex so we can render the persisted
    // reasoning/steps next to the assistant message they belong to.
    QHash<int, QJsonObject> turnByIdx;
    for (const QJsonValue &v : std::as_const(_turns)) {
        QJsonObject t = v.toObject();
        int idx = t.value(QStringLiteral("assistantIndex")).toInt(-1);
        if (idx >= 0) turnByIdx.insert(idx, t);
    }

    for (int i = 0; i < _conversationHistory.size(); i++) {
        QJsonObject msg = _conversationHistory[i].toObject();
        QString role = msg[QStringLiteral("role")].toString();
        // Phase 52: a message with attachments is a part array; its first
        // text part is the message itself.
        QString content = ChatAttachments::primaryText(msg[QStringLiteral("content")]);

        if (role == QStringLiteral("system") || role == QStringLiteral("tool"))
            continue;

        if (role == QStringLiteral("user") || role == QStringLiteral("assistant")) {
            // For user messages, extract just the instruction from the JSON payload
            QString displayText = content;
            if (role == QStringLiteral("user")) {
                QJsonDocument jd = QJsonDocument::fromJson(content.toUtf8());
                if (jd.isObject()) {
                    const QJsonObject payload = jd.object();
                    QString instr = payload[QStringLiteral("instruction")].toString();
                    // An attachments-only message has an empty instruction -
                    // show the file line, not the raw JSON payload.
                    const QJsonArray attached = payload[QStringLiteral("attachments")].toArray();
                    if (!instr.isEmpty() || !attached.isEmpty())
                        displayText = instr;
                    QStringList names;
                    for (const QJsonValue &n : attached)
                        names << n.toString();
                    if (!names.isEmpty()) {
                        if (!displayText.isEmpty())
                            displayText += QLatin1Char('\n');
                        displayText += QStringLiteral("\U0001F4CE ") + names.join(QStringLiteral(", "));
                    }
                }
            }

            // Render the persisted reasoning block (if any) BEFORE the
            // assistant bubble so the reload visual matches the live order.
            if (role == QStringLiteral("assistant") && turnByIdx.contains(i)) {
                const QJsonObject t = turnByIdx.value(i);
                QString reasoning = t.value(QStringLiteral("reasoning")).toString();
                if (!reasoning.isEmpty()) {
                    bool dark = Appearance::shouldUseDarkMode();
                    QLabel *thoughts = new QLabel(_chatContainer);
                    thoughts->setWordWrap(true);
                    thoughts->setTextFormat(Qt::MarkdownText);
                    // Match the live-streaming dark-mode contrast bump.
                    thoughts->setStyleSheet(
                        QString("background: transparent; color: %1; "
                                "font-style: italic; font-size: 12px; "
                                "padding: 4px 8px; margin: 2px 40px 2px 8px; "
                                "border-left: 2px solid %2;")
                            .arg(dark ? "#C8C8C8" : "#666",
                                 dark ? "#707070" : "#CCC"));
                    thoughts->setText(QStringLiteral("💭 ") + reasoning);
                    _chatLayout->addWidget(thoughts);
                }
            }

            addChatBubble(role, displayText);

            // Steps + per-turn metadata footer go AFTER the assistant bubble.
            if (role == QStringLiteral("assistant") && turnByIdx.contains(i)) {
                const QJsonObject t = turnByIdx.value(i);
                QJsonArray steps = t.value(QStringLiteral("steps")).toArray();
                if (!steps.isEmpty()) {
                    QStringList parts;
                    for (const QJsonValue &sv : std::as_const(steps)) {
                        QJsonObject s = sv.toObject();
                        bool ok = s.value(QStringLiteral("success")).toBool(true);
                        QString part = QString::fromUtf8(ok ? "\xe2\x9c\x93 " : "\xe2\x9c\x97 ")
                                + s.value(QStringLiteral("tool")).toString();
                        // v2.4.0 cross-tab: a step that landed in ANOTHER
                        // document than the run's own carries its tab title -
                        // keep saying so after a reload (undo lives there).
                        // (stored English, shown as the tab bar names it)
                        const QString doc = s.value(QStringLiteral("document")).toString();
                        if (!doc.isEmpty())
                            //: a step under a reloaded answer, %2 = the title of the tab it worked in
                            part = tr("%1 [in %2]").arg(part, MainWindow::documentTitleDisplay(doc));
                        parts << part;
                    }
                    bool dark = Appearance::shouldUseDarkMode();
                    QLabel *stepsLbl = new QLabel(_chatContainer);
                    stepsLbl->setWordWrap(true);
                    stepsLbl->setTextFormat(Qt::PlainText);
                    stepsLbl->setStyleSheet(
                        QString("background: transparent; color: %1; "
                                "font-size: 11px; padding: 2px 8px; "
                                "margin: 0 40px 4px 8px;")
                            .arg(dark ? "#888" : "#666"));
                    stepsLbl->setText(QStringLiteral("🔧 ") + tr("Steps: %1").arg(parts.join(QStringLiteral(", "))));
                    _chatLayout->addWidget(stepsLbl);
                }
            }

            ConversationEntry entry;
            entry.role = role;
            entry.message = displayText;
            _entries.append(entry);
        }
    }
}

void MidiPilotWidget::loadPresetForFile(const QString &midiPath) {
    _customFileInstructions.clear();
    if (midiPath.isEmpty())
        return;

    QString presetPath = midiPath + QStringLiteral(".midipilot.json");
    QFile f(presetPath);
    if (!f.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    f.close();
    if (!doc.isObject())
        return;

    QJsonObject obj = doc.object();

    // Every tab switch lands here (MainWindow::setActiveDocument -> onFileChanged).
    // While a request is in flight the panel's live controls must not be
    // re-configured from the preset: the mode change would cancel the run via
    // onModeChanged -> onNewChat, and provider/model/effort/FFXIV would re-point
    // the shared client mid-run. The per-file instructions are still loaded -
    // they are only read when the next request is built.
    const bool requestInFlight =
        _isAgentRunning || _simpleRetryPending || (_client && _client->isBusy());

    // Phase 50: a preset may NAME a provider profile (never a URL or key -
    // presets travel with the MIDI file). When that profile exists on this
    // machine it wins, because it also carries base URL and key; when it does
    // not, we fall back to the preset's own provider/model without erroring.
    //
    // On the ChatGPT plan neither the profile nor the provider entry is applied:
    // presets never switch billing, and a profile (endpoint + key) or another
    // provider would move the user off the plan. The status line says so.
    const QString currentProvider = _client ? _client->provider() : QString();
    const bool presetMayChangeProvider =
        MidiPilotAuth::presetMayChangeProvider(currentProvider);
    if (!requestInFlight
        && MidiPilotAuth::presetSwitchRefusedOnPlan(
               currentProvider, obj.value(QStringLiteral("provider_profile")).toString(),
               obj.value(QStringLiteral("provider")).toString())) {
        setStatus(tr("This file's preset names another provider - keeping your ChatGPT plan."),
                  "notice");
    }
    bool profileApplied = false;
    const QString profileName = (requestInFlight || !presetMayChangeProvider) ? QString() :
        obj.value(QStringLiteral("provider_profile")).toString().trimmed();
    if (!profileName.isEmpty()) {
        QString error;
        if (ProviderProfileStore::apply(profileName, &error)) {
            onSettingsChanged();  // reload client + re-sync the whole footer
            profileApplied = true;
            addChatBubble("system",
                tr("\xF0\x9F\x93\x8B Provider profile \"%1\" applied from this file's preset.")
                    .arg(profileName));
        } else {
            addChatBubble("system",
                tr("\xF0\x9F\x93\x8B This file's preset asks for provider profile \"%1\", "
                   "which does not exist here - using the preset's provider and model instead.")
                    .arg(profileName));
        }
    }

    // Apply provider (before model, so model list is populated correctly).
    // Built-in entries only: a preset stores a provider id, never a profile
    // entry (that travels as "provider_profile" above). "custom" resolves only
    // while the ad-hoc Custom entry is listed - i.e. while a custom endpoint is
    // actually configured; without one there is no URL to switch to anyway.
    // "openai" and "chatgpt" both select the OpenAI entry, which keeps the user's
    // current auth mode: a preset travels with the MIDI file and must never move
    // anyone between plan billing and API-key billing.
    if (!requestInFlight && !profileApplied && presetMayChangeProvider
        && obj.contains(QStringLiteral("provider"))) {
        int idx = indexOfFixedProvider(
            MidiPilotAuth::presetEntryFor(obj[QStringLiteral("provider")].toString()));
        if (idx >= 0)
            _providerCombo->setCurrentIndex(idx);
    }

    // Apply model. On the plan only a model of the plan's own list: anything else
    // would be refused by the plan, and the preset is somebody else's choice.
    if (!requestInFlight && !profileApplied && obj.contains(QStringLiteral("model"))) {
        QString model = obj[QStringLiteral("model")].toString();
        if (!AiProviderIds::isChatGpt(_client->provider()) || _modelCombo->findData(model) >= 0)
            selectFooterModel(model);
    }

    // Apply mode
    if (!requestInFlight && obj.contains(QStringLiteral("mode"))) {
        int idx = _modeCombo->findData(obj[QStringLiteral("mode")].toString());
        if (idx >= 0 && idx != _modeCombo->currentIndex()) {
            // Set the combo silently and persist the mode here: onModeChanged's
            // "start a new chat" side effect must not run inside a tab switch
            // (it opens a modal QMessageBox re-entrantly from setActiveDocument).
            const QSignalBlocker blocker(_modeCombo);
            _modeCombo->setCurrentIndex(idx);
            AppPaths::settings()->setValue("AI/mode", currentMode());
        }
    }

    // Apply FFXIV
    if (!requestInFlight && obj.contains(QStringLiteral("ffxiv")))
        _ffxivCheck->setChecked(obj[QStringLiteral("ffxiv")].toBool());

    // Apply effort
    if (!requestInFlight && obj.contains(QStringLiteral("effort"))) {
        int idx = _effortCombo->findData(obj[QStringLiteral("effort")].toString());
        if (idx >= 0)
            _effortCombo->setCurrentIndex(idx);
    }

    // Custom instructions
    _customFileInstructions = obj[QStringLiteral("instructions")].toString();

    if (!_customFileInstructions.isEmpty()) {
        addChatBubble("system", QString::fromUtf8("\xF0\x9F\x93\x8B ") + tr("Loaded AI preset for this file."));
    }
}

void MidiPilotWidget::savePresetForFile() {
    if (!_file) {
        QMessageBox::warning(this, tr("Save AI Preset"), tr("No file is currently open."));
        return;
    }

    QString filePath = _file->path();
    if (filePath.isEmpty()) {
        filePath = QFileDialog::getSaveFileName(
            this, tr("Save AI Preset — choose MIDI file"),
            QString(), tr("MIDI Files (*.mid *.midi *.kar);;All Files (*)"));
        if (filePath.isEmpty())
            return;
    }

    // Ask for custom instructions
    bool ok = false;
    QString instructions = QInputDialog::getMultiLineText(
        this, tr("Save AI Preset"),
        tr("Custom instructions for this file (optional):"),
        _customFileInstructions, &ok);
    if (!ok)
        return;

    QJsonObject obj;
    // The provider family only ("openai" for both OpenAI auth modes) - see
    // loadPresetForFile.
    obj[QStringLiteral("provider")] =
        MidiPilotAuth::presetProviderToStore(_providerCombo->currentData().toString());
    // Use the model id (item data); fall back to the client's active model, never
    // the combo label (which may carry a size badge or the placeholder text).
    QString modelId = _modelCombo->currentData().toString();
    if (modelId.isEmpty()) modelId = _client->model();
    obj[QStringLiteral("model")] = modelId;
    // Phase 50: the NAME of the SELECTED provider profile, if any. Harmless to
    // share (no URL, no key) and it lets the same preset find the right
    // endpoint on another machine of the same user. A connection the user set
    // up as a plain provider is stored as that provider (above), even when a
    // profile on this machine describes the same endpoint.
    const QString profileName = validatedProfileIntent();
    if (!profileName.isEmpty())
        obj[QStringLiteral("provider_profile")] = profileName;
    obj[QStringLiteral("mode")] = _modeCombo->currentData().toString();
    obj[QStringLiteral("ffxiv")] = _ffxivCheck->isChecked();
    obj[QStringLiteral("effort")] = _effortCombo->currentData().toString();
    if (!instructions.isEmpty())
        obj[QStringLiteral("instructions")] = instructions;

    QString presetPath = filePath + QStringLiteral(".midipilot.json");
    QFile f(presetPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(this, tr("Save AI Preset"),
            tr("Could not write preset file:\n%1").arg(presetPath));
        return;
    }

    f.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    f.close();

    _customFileInstructions = instructions;
    addChatBubble("system", QString::fromUtf8("\xE2\x9C\x85 ") + tr("AI preset saved for this file."));
}
