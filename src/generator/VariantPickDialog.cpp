#include "VariantPickDialog.h"

#include "GeneratorService.h"
#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"

#include <QAbstractButton>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFont>
#include <QScreen>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QHideEvent>
#include <QLabel>
#include <QPalette>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QTreeWidget>
#include <QVBoxLayout>

namespace {

enum Column { ColVariant, ColScore, ColNotes, ColPick, ColReason };

QString key(const char *name) {
    return QStringLiteral("Generator/pick_") + QLatin1String(name);
}

} // namespace

VariantPickDialog::VariantPickDialog(MainWindow *mainWindow, VariantPicker *picker, QWidget *parent)
    : QDialog(parent), _mainWindow(mainWindow), _picker(picker) {
    setWindowTitle(tr("Pick a Variant"));
    setModal(false);
    auto *root = new QVBoxLayout(this);

    _title = new QLabel(this);
    _title->setWordWrap(true);
    _title->setTextFormat(Qt::RichText);
    root->addWidget(_title);
    _suggestion = new QLabel(this);
    _suggestion->setWordWrap(true);
    _suggestion->setTextFormat(Qt::PlainText); // the language model's own words, never markup
    _suggestion->setVisible(false);
    root->addWidget(_suggestion);

    _list = new QTreeWidget(this);
    _list->setColumnCount(5);
    _list->setHeaderLabels({tr("Variant"),
                            //: column header: the rating the editor gave a variant (a number, not sheet music)
                            tr("Score"), tr("Notes"),
                            //: column header (a noun): who recommends the variant - the score, the language model or both
                            tr("Pick"), tr("What the score says")});
    _list->setRootIsDecorated(false);
    _list->setAlternatingRowColors(true);
    _list->setUniformRowHeights(true);
    _list->setSelectionMode(QAbstractItemView::SingleSelection);
    _list->header()->setStretchLastSection(true);
    _list->setMinimumHeight(190);
    _list->setToolTip(tr("The variants in the score's order (the ones that fill the range first). The selected one "
                         "is in the document for listening, exactly as it would be used. Double-click plays it."));
    root->addWidget(_list, 1);
    connect(_list, &QTreeWidget::currentItemChanged, this, [this]() {
        if (!_filling) preview(true);
    });
    connect(_list, &QTreeWidget::itemDoubleClicked, this, [this]() { play(_lastInContext); });

    // ---- listening ----
    auto *playRow = new QHBoxLayout();
    _playAlone = new QPushButton(tr("Play Alone"), this);
    _playAlone->setToolTip(tr("Plays only the range with the selected variant. Space plays again (as the last Play) "
                              "or stops."));
    _playContext = new QPushButton(tr("Play in Context"), this);
    _playContext->setToolTip(tr("Plays bars of the piece before the range, the range, and - where the piece goes "
                                "on - bars after it: to hear whether the transitions fit."));
    _context = new QComboBox(this);
    _context->addItem(tr("1 bar"), 1);
    _context->addItem(tr("2 bars"), 2);
    _context->addItem(tr("4 bars"), 4);
    _context->addItem(tr("8 bars"), 8);
    _context->addItem(tr("From the start"), -1);
    _context->setToolTip(tr("How much of the piece around the range \"Play in Context\" plays"));
    _stop = new QPushButton(tr("Stop"), this);
    playRow->addWidget(_playAlone);
    playRow->addWidget(_playContext);
    playRow->addWidget(_context);
    playRow->addWidget(_stop);
    playRow->addStretch(1);
    root->addLayout(playRow);
    _autoPlay = new QCheckBox(tr("Play a variant when it is selected (compare them with the arrow keys)"), this);
    root->addWidget(_autoPlay);

    _status = new QLabel(this);
    _status->setWordWrap(true);
    _status->setTextFormat(Qt::RichText);
    root->addWidget(_status);

    // ---- deciding ----
    auto *buttons = new QHBoxLayout();
    _use = new QPushButton(tr("Use This Variant"), this);
    _use->setDefault(true);
    _again = new QPushButton(tr("Generate Again"), this);
    _again->setToolTip(tr("New variants for the same range"));
    _handOver = new QPushButton(this);
    _discard = new QPushButton(this);
    _close = new QPushButton(tr("Close"), this);
    _close->setAutoDefault(false);
    _close->setToolTip(tr("Hides this window - the variants keep waiting; the panel that asked opens it again."));
    buttons->addWidget(_use);
    buttons->addWidget(_again);
    buttons->addWidget(_handOver);
    buttons->addWidget(_discard);
    buttons->addStretch(1);
    buttons->addWidget(_close);
    root->addLayout(buttons);
    for (QPushButton *b : {_playAlone, _playContext, _stop, _again, _handOver, _discard}) {
        b->setAutoDefault(false); // Enter is "Use This Variant"
    }

    // Only these two clicks choose what auto-play, Space and a double-click
    // repeat: a range without music around it plays alone without that being
    // taken for the user's choice.
    connect(_playAlone, &QPushButton::clicked, this, [this]() {
        rememberPlayChoice(false);
        play(false);
    });
    connect(_playContext, &QPushButton::clicked, this, [this]() {
        rememberPlayChoice(true);
        play(true);
    });
    connect(_stop, &QPushButton::clicked, this, []() { VariantPreview::instance()->stop(); });
    connect(_use, &QPushButton::clicked, this, &VariantPickDialog::useSelected);
    connect(_again, &QPushButton::clicked, this, &VariantPickDialog::generateAgain);
    connect(_handOver, &QPushButton::clicked, this, &VariantPickDialog::handOver);
    connect(_discard, &QPushButton::clicked, this, &VariantPickDialog::discard);
    connect(_close, &QPushButton::clicked, this, &VariantPickDialog::reject);
    auto *space = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(space, &QShortcut::activated, this, &VariantPickDialog::togglePlay);

    auto s = AppPaths::settings();
    _context->setCurrentIndex(qMax(0, _context->findData(s->value(key("lead_in"), 4).toInt())));
    _autoPlay->setChecked(s->value(key("auto_play"), true).toBool());
    _lastInContext = s->value(key("last_lead_in"), true).toBool();
    connect(_context, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        AppPaths::settings()->setValue(key("lead_in"), _context->currentData().toInt());
    });
    connect(_autoPlay, &QCheckBox::toggled, this, [](bool on) { AppPaths::settings()->setValue(key("auto_play"), on); });
    if (!restoreGeometry(s->value(key("geometry")).toByteArray())) {
        resize(760, 480);
    }
    connect(VariantPreview::instance(), &VariantPreview::playingChanged, this, [this](bool) { updateUi(); });
    // The variant was taken back out from elsewhere (the document is about to
    // be saved or closed): the line that says it is in the document would be
    // wrong. (The window's own steps write their line after this one.)
    connect(GeneratorService::instance(), &GeneratorService::tentativePreviewChanged, this, [this](MidiFile *file) {
        if (!isVisible() || _offer.variants.isEmpty() || !_offer.document || file != _offer.document.data()
                || !_picker->isWaitingForPick() || _picker->previewedVariant() >= 0) {
            return;
        }
        setStatus(tr("No variant is in the document right now - one that is only there for listening is not saved "
                     "with it. Select or play a variant to put it in again."));
        updateUi();
    });
    updateUi();
}

void VariantPickDialog::showOffer(bool activate) {
    fill();
    present(activate || isActiveWindow() || openedByClick());
}

bool VariantPickDialog::openedByClick() const {
    QWidget *focus = QApplication::focusWidget();
    return focus && qobject_cast<QAbstractButton *>(focus) && focus->window() != this;
}

void VariantPickDialog::present(bool activate) {
    if (!_placementChecked) {
        _placementChecked = true;
        keepOnMainWindowScreen();
    }
    setAttribute(Qt::WA_ShowWithoutActivating, !activate);
    if (isMinimized()) {
        showNormal();
    } else {
        show();
    }
    if (activate) {
        raise();
        activateWindow();
        _list->setFocus();
    } else if (!isActiveWindow()) {
        // (owned by the main window, it stays above it without being raised -
        // raising could hand it the focus)
        QApplication::alert(this); // the taskbar entry flashes: variants wait
    }
}

void VariantPickDialog::keepOnMainWindowScreen() {
    QWidget *anchor = _mainWindow ? static_cast<QWidget *>(_mainWindow) : parentWidget();
    QScreen *screen = anchor ? anchor->screen() : this->screen();
    if (!screen) {
        return;
    }
    const QRect area = screen->availableGeometry();
    const QRect frame = frameGeometry();
    const QRect inside = area.intersected(frame);
    if (frame.isValid() && qint64(inside.width()) * inside.height() * 2 >= qint64(frame.width()) * frame.height()) {
        return; // where the user left it, on the main window's screen
    }
    resize(size().boundedTo(area.size()));
    QRect placed(QPoint(0, 0), frameGeometry().size().boundedTo(area.size()));
    placed.moveCenter(anchor && anchor->isVisible() ? anchor->frameGeometry().center() : area.center());
    placed.moveLeft(qBound(area.left(), placed.left(), qMax(area.left(), area.right() - placed.width() + 1)));
    placed.moveTop(qBound(area.top(), placed.top(), qMax(area.top(), area.bottom() - placed.height() + 1)));
    move(placed.topLeft());
}

void VariantPickDialog::reject() {
    VariantPreview::instance()->stop();
    QDialog::reject(); // hides; the variants keep waiting
}

void VariantPickDialog::hideEvent(QHideEvent *event) {
    AppPaths::settings()->setValue(key("geometry"), saveGeometry());
    QDialog::hideEvent(event);
}

void VariantPickDialog::waitForNext(const QString &text) {
    _offer = VariantPicker::Offer();
    _filling = true;
    _list->clear();
    _filling = false;
    _title->setText(tr("<b>Waiting for the next variants...</b>"));
    _suggestion->setVisible(false);
    setStatus(text);
    updateUi();
}

void VariantPickDialog::setStatusText(const QString &text) {
    if (isVisible() && !_picker->isWaitingForPick()) {
        setStatus(text);
    }
}

void VariantPickDialog::fill() {
    _offer = _picker->pickOffer();
    _filling = true;
    _list->clear();
    if (_offer.variants.isEmpty()) {
        _filling = false;
        _title->setText(tr("<b>No variants wait for a pick.</b>"));
        _suggestion->setVisible(false);
        updateUi();
        return;
    }
    _title->setText(_offer.title);
    _suggestion->setVisible(_offer.suggested >= 0);
    if (_offer.suggested >= 0) {
        _suggestion->setText(tr("The language model suggests v%1: %2").arg(_offer.suggested + 1).arg(_offer.suggestion));
    }
    QTreeWidgetItem *select = nullptr;
    const int previewed = _picker->previewedVariant();
    for (const VariantPicker::Variant &v : _offer.variants) {
        auto *item = new QTreeWidgetItem(_list);
        item->setData(ColVariant, Qt::UserRole, v.index);
        item->setText(ColVariant, QStringLiteral("v%1").arg(v.index + 1));
        item->setText(ColScore, QString::number(v.score, 'f', 2));
        item->setTextAlignment(ColScore, Qt::AlignRight | Qt::AlignVCenter);
        item->setTextAlignment(ColNotes, Qt::AlignRight | Qt::AlignVCenter);
        const bool byScore = v.index == _offer.scoreBest;
        const bool byModel = v.index == _offer.suggested;
        item->setText(ColPick, byScore && byModel ? tr("score + language model")
                               : byScore          ? tr("score")
                               : byModel          ? tr("language model")
                                                  : QString());
        item->setText(ColReason, v.reason.display());
        item->setToolTip(ColReason, v.reason.display());
        if (byScore || byModel) {
            QFont bold = item->font(ColVariant);
            bold.setBold(true);
            item->setFont(ColVariant, bold);
            item->setFont(ColPick, bold);
        }
        if (previewed >= 0 ? v.index == previewed
                           : _offer.suggested >= 0 ? v.index == _offer.suggested : v.index == _offer.scoreBest) {
            select = item;
        }
        updateRow(v.index);
    }
    for (int c = ColVariant; c < ColReason; ++c) {
        _list->resizeColumnToContents(c);
    }
    _list->setCurrentItem(select ? select : _list->topLevelItem(0));
    _filling = false;
    _use->setToolTip(_offer.useTip.isEmpty() ? tr("Keeps the selected variant.") : _offer.useTip);
    _handOver->setText(_offer.handOverText);
    _handOver->setToolTip(_offer.handOverTip);
    _discard->setText(_offer.discardText);
    _discard->setToolTip(_offer.discardTip);
    _close->setToolTip(_offer.closeTip.isEmpty()
                           ? tr("Hides this window - the variants keep waiting; the panel that asked opens it again.")
                           : _offer.closeTip);
    // the first one goes into the document at once (seen in the piano roll), without playing
    preview(false);
}

int VariantPickDialog::currentVariant() const {
    QTreeWidgetItem *item = _list->currentItem();
    return item ? item->data(ColVariant, Qt::UserRole).toInt() : -1;
}

void VariantPickDialog::updateRow(int variant) {
    const int notes = _picker->placedNotes(variant);
    for (int i = 0; i < _list->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = _list->topLevelItem(i);
        if (item->data(ColVariant, Qt::UserRole).toInt() != variant) continue;
        item->setText(ColNotes, notes < 0 ? QStringLiteral("-") : notes == 0 ? tr("none") : QString::number(notes));
        item->setToolTip(ColNotes, notes < 0 ? tr("Known once it was put into the document")
                                   : notes == 0 ? tr("Nothing of it fits the range")
                                                : tr("Notes it places in the range"));
        const QColor muted = palette().color(QPalette::Disabled, QPalette::Text);
        for (int c = ColVariant; c <= ColReason; ++c) {
            if (notes == 0) item->setForeground(c, muted);
            else item->setData(c, Qt::ForegroundRole, QVariant());
        }
    }
}

void VariantPickDialog::preview(bool autoPlay) {
    const int variant = currentVariant();
    if (variant < 0 || !_picker->isWaitingForPick()) {
        updateUi();
        return;
    }
    UiText error;
    const int notes = _picker->previewVariant(variant, &error);
    updateRow(variant);
    if (notes < 0) {
        setStatus(error.display(), true);
    } else if (notes == 0) {
        setStatus(tr("v%1 has nothing that fits the range - pick another one.").arg(variant + 1), true);
    } else {
        setStatus(tr("v%1 is in the document for listening: %n note(s). \"Use This Variant\" keeps it.", nullptr, notes)
                      .arg(variant + 1));
    }
    updateUi();
    if (autoPlay && notes > 0 && _autoPlay->isChecked()) {
        play(_lastInContext);
    }
}

void VariantPickDialog::play(bool inContext) {
    const int variant = currentVariant();
    if (variant < 0 || !_picker->isWaitingForPick() || !_offer.document) {
        return; // (the offer's document is null once its tab was closed)
    }
    // not in the document - another one is, or this one was undone by hand or
    // taken back out before a save: it goes in first, so what plays is what
    // the line below names
    if (_picker->previewedVariant() != variant) {
        preview(false);
        if (_picker->previewedVariant() != variant) return; // nothing to hear
    }
    const bool contextThere = _offer.startTick > 0 || _offer.musicAfter;
    if (inContext && !contextThere) {
        // the first section of a song: nothing around it - for this play only,
        // the remembered choice stays for the next range
        inContext = false;
    }
    const int bars = _context->currentData().toInt();
    int from = _offer.startTick;
    int to = _offer.endTick;
    if (inContext) {
        from = VariantPreview::leadInStart(_offer.startTick, bars, _offer.ticksPerBar);
        if (_offer.musicAfter) {
            // and on into what follows (from the start: two bars of it)
            to = qMin(qMax(_offer.endTick, _offer.document->endTick()),
                      _offer.endTick + (bars < 0 ? 2 : bars) * qMax(1, _offer.ticksPerBar));
        }
    }
    QString error;
    if (!VariantPreview::instance()->playDocument(_mainWindow, _offer.document, from, to, &error)) {
        setStatus(error, true);
    } else {
        setStatus(inContext ? tr("v%1 plays in context - Space or Stop ends it.").arg(variant + 1)
                            : tr("v%1 plays - Space or Stop ends it.").arg(variant + 1));
    }
    // the document's tab came to the front: the arrow keys stay here (not on its notes)
    raise();
    activateWindow();
    _list->setFocus();
    updateUi();
}

void VariantPickDialog::rememberPlayChoice(bool inContext) {
    _lastInContext = inContext;
    AppPaths::settings()->setValue(key("last_lead_in"), inContext);
}

void VariantPickDialog::togglePlay() {
    if (VariantPreview::instance()->isPlaying()) {
        VariantPreview::instance()->stop();
    } else {
        play(_lastInContext);
    }
}

void VariantPickDialog::useSelected() {
    const int variant = currentVariant();
    if (variant < 0) {
        return;
    }
    UiText error;
    if (!_picker->choose(variant, &error)) {
        setStatus(error.display(), true);
        updateRow(variant);
        updateUi();
        return;
    }
    // Kept: nothing waits for a pick any more - also while more runs fill
    // the kept variant's end before the owner switches the window to waiting
    // (or hides it), its buttons are off.
    updateUi();
}

void VariantPickDialog::generateAgain() {
    UiText error;
    if (!_picker->generateAgain(&error)) {
        setStatus(error.display(), true);
        updateUi();
        return;
    }
    waitForNext(tr("New variants are being generated..."));
}

void VariantPickDialog::handOver() {
    UiText error;
    if (!_picker->handOver(&error)) {
        setStatus(error.display(), true);
        updateUi();
        return;
    }
    hide();
}

void VariantPickDialog::discard() {
    UiText error;
    if (!_picker->discard(&error)) {
        setStatus(error.display(), true);
        updateUi();
        return;
    }
    hide();
}

void VariantPickDialog::updateUi() {
    const bool waiting = _picker->isWaitingForPick() && !_offer.variants.isEmpty();
    const int variant = currentVariant();
    const bool usable = waiting && variant >= 0 && _picker->placedNotes(variant) != 0;
    const bool contextThere = _offer.startTick > 0 || _offer.musicAfter;
    _list->setEnabled(waiting);
    _playAlone->setEnabled(usable);
    _playContext->setEnabled(usable && contextThere);
    _context->setEnabled(waiting && contextThere);
    _stop->setEnabled(VariantPreview::instance()->isPlaying());
    _use->setEnabled(usable);
    _again->setEnabled(waiting);
    _handOver->setVisible(!_offer.handOverText.isEmpty());
    _handOver->setEnabled(waiting);
    _discard->setVisible(!_offer.discardText.isEmpty());
    _discard->setEnabled(waiting);
}

void VariantPickDialog::setStatus(const QString &text, bool error) {
    const QString html = text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(html) : html);
}
