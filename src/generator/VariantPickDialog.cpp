#include "VariantPickDialog.h"

#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFont>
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

VariantPickDialog::VariantPickDialog(MainWindow *mainWindow, QWidget *parent)
    : QDialog(parent), _mainWindow(mainWindow) {
    setWindowTitle(tr("Pick a Variant - Song Plan"));
    setModal(false);
    auto *root = new QVBoxLayout(this);

    _title = new QLabel(this);
    _title->setWordWrap(true);
    _title->setTextFormat(Qt::RichText);
    root->addWidget(_title);
    _suggestion = new QLabel(this);
    _suggestion->setWordWrap(true);
    _suggestion->setVisible(false);
    root->addWidget(_suggestion);

    _list = new QTreeWidget(this);
    _list->setColumnCount(5);
    _list->setHeaderLabels({tr("Variant"), tr("Score"), tr("Notes"), tr("Pick"), tr("What the score says")});
    _list->setRootIsDecorated(false);
    _list->setAlternatingRowColors(true);
    _list->setUniformRowHeights(true);
    _list->setSelectionMode(QAbstractItemView::SingleSelection);
    _list->header()->setStretchLastSection(true);
    _list->setMinimumHeight(190);
    _list->setToolTip(tr("The variants in the score's order (the ones that fill the section first). The selected one "
                         "is in the song for listening, exactly as it would be used. Double-click plays it."));
    root->addWidget(_list, 1);
    connect(_list, &QTreeWidget::currentItemChanged, this, [this]() {
        if (!_filling) preview(true);
    });
    connect(_list, &QTreeWidget::itemDoubleClicked, this, [this]() { play(_lastLeadIn); });

    // ---- listening ----
    auto *playRow = new QHBoxLayout();
    _playSection = new QPushButton(tr("Play Section"), this);
    _playSection->setToolTip(tr("Plays the section with the selected variant on its own. Space plays again "
                                "(as the last Play) or stops."));
    _playLeadIn = new QPushButton(tr("Play with Lead-in"), this);
    _playLeadIn->setToolTip(tr("Plays the end of the song so far and then the section - to hear whether the "
                               "transition fits."));
    _leadIn = new QComboBox(this);
    _leadIn->addItem(tr("1 bar before"), 1);
    _leadIn->addItem(tr("2 bars before"), 2);
    _leadIn->addItem(tr("4 bars before"), 4);
    _leadIn->addItem(tr("8 bars before"), 8);
    _leadIn->addItem(tr("From the start"), -1);
    _leadIn->setToolTip(tr("Where \"Play with Lead-in\" starts"));
    _stop = new QPushButton(tr("Stop"), this);
    playRow->addWidget(_playSection);
    playRow->addWidget(_playLeadIn);
    playRow->addWidget(_leadIn);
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
    _use->setToolTip(tr("Keeps the selected variant for this section - the next section is built on it."));
    _again = new QPushButton(tr("Generate Again"), this);
    _again->setToolTip(tr("New variants for this section"));
    _handOver = new QPushButton(this);
    auto *close = new QPushButton(tr("Close"), this);
    close->setAutoDefault(false);
    close->setToolTip(tr("Hides this window - the build keeps waiting. \"Pick Variant...\" in the Song Plan tab "
                         "opens it again."));
    buttons->addWidget(_use);
    buttons->addWidget(_again);
    buttons->addWidget(_handOver);
    buttons->addStretch(1);
    buttons->addWidget(close);
    root->addLayout(buttons);
    for (QPushButton *b : {_playSection, _playLeadIn, _stop, _again, _handOver}) {
        b->setAutoDefault(false); // Enter is "Use This Variant"
    }

    connect(_playSection, &QPushButton::clicked, this, [this]() { play(false); });
    connect(_playLeadIn, &QPushButton::clicked, this, [this]() { play(true); });
    connect(_stop, &QPushButton::clicked, this, []() { VariantPreview::instance()->stop(); });
    connect(_use, &QPushButton::clicked, this, &VariantPickDialog::useSelected);
    connect(_again, &QPushButton::clicked, this, &VariantPickDialog::generateAgain);
    connect(_handOver, &QPushButton::clicked, this, &VariantPickDialog::handOver);
    connect(close, &QPushButton::clicked, this, &VariantPickDialog::reject);
    auto *space = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(space, &QShortcut::activated, this, &VariantPickDialog::togglePlay);

    auto s = AppPaths::settings();
    _leadIn->setCurrentIndex(qMax(0, _leadIn->findData(s->value(key("lead_in"), 4).toInt())));
    _autoPlay->setChecked(s->value(key("auto_play"), true).toBool());
    _lastLeadIn = s->value(key("last_lead_in"), true).toBool();
    connect(_leadIn, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        AppPaths::settings()->setValue(key("lead_in"), _leadIn->currentData().toInt());
    });
    connect(_autoPlay, &QCheckBox::toggled, this, [](bool on) { AppPaths::settings()->setValue(key("auto_play"), on); });
    if (!restoreGeometry(s->value(key("geometry")).toByteArray())) {
        resize(760, 480);
    }

    connect(VariantPreview::instance(), &VariantPreview::playingChanged, this, [this](bool) { updateUi(); });
    SongBuilder *builder = SongBuilder::instance();
    // no edit under a playing preview of the song
    connect(builder, &SongBuilder::songAboutToChange, this, []() { VariantPreview::instance()->stop(); });
    connect(builder, &SongBuilder::sectionDone, this, [this](int, const QString &text) {
        if (isVisible()) waitForNext(text);
    });
    connect(builder, &SongBuilder::status, this, [this](const QString &text) {
        // between two picks: what the build does now
        if (isVisible() && !SongBuilder::instance()->isWaitingForPick()) setStatus(text);
    });
    connect(builder, &SongBuilder::finished, this, [this]() { hide(); });
    connect(builder, &SongBuilder::failed, this, [this]() { hide(); });
    connect(builder, &SongBuilder::stopped, this, [this]() { hide(); });
    updateUi();
}

void VariantPickDialog::showOffer() {
    fill();
    show();
    raise();
    activateWindow();
    _list->setFocus();
}

void VariantPickDialog::reject() {
    VariantPreview::instance()->stop();
    QDialog::reject(); // hides; the build keeps waiting
}

void VariantPickDialog::hideEvent(QHideEvent *event) {
    AppPaths::settings()->setValue(key("geometry"), saveGeometry());
    QDialog::hideEvent(event);
}

void VariantPickDialog::waitForNext(const QString &text) {
    _offer = SongBuilder::PickOffer();
    _filling = true;
    _list->clear();
    _filling = false;
    _title->setText(tr("<b>Waiting for the next section...</b>"));
    _suggestion->setVisible(false);
    setStatus(text);
    updateUi();
}

void VariantPickDialog::fill() {
    SongBuilder *builder = SongBuilder::instance();
    _offer = builder->pickOffer();
    _filling = true;
    _list->clear();
    if (_offer.variants.isEmpty()) {
        _filling = false;
        _title->setText(tr("<b>No section waits for a pick.</b>"));
        _suggestion->setVisible(false);
        updateUi();
        return;
    }
    _title->setText(tr("<b>Section %1/%2: %3</b> - %4 bars from bar %5, %6. Listen to the variants, then use one.")
                        .arg(_offer.section + 1).arg(_offer.sections).arg(_offer.name.toHtmlEscaped())
                        .arg(_offer.bars).arg(_offer.firstBar).arg(_offer.how.toHtmlEscaped()));
    _suggestion->setVisible(_offer.suggested >= 0);
    if (_offer.suggested >= 0) {
        _suggestion->setText(tr("The language model suggests v%1: %2").arg(_offer.suggested + 1).arg(_offer.suggestion));
    }
    QTreeWidgetItem *select = nullptr;
    const int previewed = builder->previewedVariant();
    for (const SongBuilder::PickVariant &v : _offer.variants) {
        auto *item = new QTreeWidgetItem(_list);
        item->setData(ColVariant, Qt::UserRole, v.index);
        item->setText(ColVariant, QStringLiteral("v%1").arg(v.index + 1));
        item->setText(ColScore, QString::number(v.score, 'f', 2));
        item->setTextAlignment(ColScore, Qt::AlignRight | Qt::AlignVCenter);
        item->setTextAlignment(ColNotes, Qt::AlignRight | Qt::AlignVCenter);
        QStringList tags;
        if (v.index == _offer.scoreBest) tags << tr("score");
        if (v.index == _offer.suggested) tags << tr("language model");
        item->setText(ColPick, tags.join(QStringLiteral(" + ")));
        item->setText(ColReason, v.reason);
        item->setToolTip(ColReason, v.reason);
        if (!tags.isEmpty()) {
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
    // the first one goes into the song at once (seen in the piano roll), without playing
    preview(false);
}

int VariantPickDialog::currentVariant() const {
    QTreeWidgetItem *item = _list->currentItem();
    return item ? item->data(ColVariant, Qt::UserRole).toInt() : -1;
}

void VariantPickDialog::updateRow(int variant) {
    const int notes = SongBuilder::instance()->placedNotes(variant);
    for (int i = 0; i < _list->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = _list->topLevelItem(i);
        if (item->data(ColVariant, Qt::UserRole).toInt() != variant) continue;
        item->setText(ColNotes, notes < 0 ? QStringLiteral("-") : notes == 0 ? tr("none") : QString::number(notes));
        item->setToolTip(ColNotes, notes < 0 ? tr("Known once it was put into the song")
                                   : notes == 0 ? tr("Nothing of it is for the section's instruments")
                                                : tr("Notes it places in the section"));
        const QColor muted = palette().color(QPalette::Disabled, QPalette::Text);
        for (int c = ColVariant; c <= ColReason; ++c) {
            if (notes == 0) item->setForeground(c, muted);
            else item->setData(c, Qt::ForegroundRole, QVariant());
        }
    }
}

void VariantPickDialog::preview(bool autoPlay) {
    const int variant = currentVariant();
    if (variant < 0 || !SongBuilder::instance()->isWaitingForPick()) {
        updateUi();
        return;
    }
    QString error;
    const int notes = SongBuilder::instance()->previewVariant(variant, &error);
    updateRow(variant);
    if (notes < 0) {
        setStatus(error, true);
    } else if (notes == 0) {
        setStatus(tr("v%1 has nothing for the section's instruments - pick another one.").arg(variant + 1), true);
    } else {
        setStatus(tr("v%1 is in the song for listening: %2 notes. \"Use This Variant\" keeps it.")
                      .arg(variant + 1).arg(notes));
    }
    updateUi();
    if (autoPlay && notes > 0 && _autoPlay->isChecked()) {
        play(_lastLeadIn);
    }
}

void VariantPickDialog::play(bool leadIn) {
    SongBuilder *builder = SongBuilder::instance();
    const int variant = currentVariant();
    if (variant < 0 || !builder->isWaitingForPick()) {
        return;
    }
    if (builder->previewedVariant() != variant) {
        preview(false);
        if (builder->previewedVariant() != variant) return; // nothing to hear
    }
    if (leadIn && _offer.startTick <= 0) {
        leadIn = false; // the first section has nothing before it
    }
    _lastLeadIn = leadIn;
    AppPaths::settings()->setValue(key("last_lead_in"), leadIn);
    const int from = leadIn ? VariantPreview::leadInStart(_offer.startTick, _leadIn->currentData().toInt(),
                                                          _offer.ticksPerBar)
                            : _offer.startTick;
    QString error;
    if (!VariantPreview::instance()->playDocument(_mainWindow, builder->song(), from, _offer.endTick, &error)) {
        setStatus(error, true);
    } else {
        setStatus(leadIn ? tr("v%1 plays with the lead-in - Space or Stop ends it.").arg(variant + 1)
                         : tr("v%1 plays - Space or Stop ends it.").arg(variant + 1));
    }
    // the song's tab came to the front: the arrow keys stay here (not on its notes)
    raise();
    activateWindow();
    _list->setFocus();
    updateUi();
}

void VariantPickDialog::togglePlay() {
    if (VariantPreview::instance()->isPlaying()) {
        VariantPreview::instance()->stop();
    } else {
        play(_lastLeadIn);
    }
}

void VariantPickDialog::useSelected() {
    const int variant = currentVariant();
    if (variant < 0) {
        return;
    }
    QString error;
    if (!SongBuilder::instance()->choose(variant, &error)) {
        setStatus(error, true);
        updateRow(variant);
        updateUi();
    }
    // done: sectionDone() switched the window to waiting for the next section
}

void VariantPickDialog::generateAgain() {
    QString error;
    if (!SongBuilder::instance()->generateAgain(&error)) {
        setStatus(error, true);
        updateUi();
        return;
    }
    waitForNext(tr("New variants for this section are being generated..."));
}

void VariantPickDialog::handOver() {
    QString error;
    if (!SongBuilder::instance()->handOver(&error)) {
        setStatus(error, true);
        updateUi();
        return;
    }
    hide();
}

void VariantPickDialog::updateUi() {
    SongBuilder *builder = SongBuilder::instance();
    const bool waiting = builder->isWaitingForPick() && !_offer.variants.isEmpty();
    const int variant = currentVariant();
    const bool usable = waiting && variant >= 0 && builder->placedNotes(variant) != 0;
    _list->setEnabled(waiting);
    _playSection->setEnabled(usable);
    _playLeadIn->setEnabled(usable && _offer.startTick > 0);
    _leadIn->setEnabled(waiting && _offer.startTick > 0);
    _stop->setEnabled(VariantPreview::instance()->isPlaying());
    _use->setEnabled(usable);
    _again->setEnabled(waiting);
    _handOver->setEnabled(waiting);
    _handOver->setText(_offer.languageModel ? tr("Let the Language Model Pick the Rest")
                                            : tr("Let the Score Pick the Rest"));
    _handOver->setToolTip(_offer.languageModel
                              ? tr("The language model picks this section and the remaining ones - the build no "
                                   "longer waits.")
                              : tr("The score picks this section and the remaining ones - the build no longer "
                                   "waits."));
}

void VariantPickDialog::setStatus(const QString &text, bool error) {
    const QString html = text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(html) : html);
}
