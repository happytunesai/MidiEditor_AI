#include "FFXIVFixerDialog.h"

#include "../ai/FFXIVChannelFixer.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

FFXIVFixerDialog::FFXIVFixerDialog(const QJsonObject &analysis, QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(tr("FFXIV Channel Fixer"));
    setModal(true);
    setupUI(analysis);
    setMinimumWidth(520);
}

void FFXIVFixerDialog::setupUI(const QJsonObject &analysis) {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // --- File Analysis Summary ---
    QGroupBox *infoGroup = new QGroupBox(tr("File Analysis"), this);
    QVBoxLayout *infoLayout = new QVBoxLayout(infoGroup);

    int trackCount      = analysis["trackCount"].toInt();
    int ffxivTrackCount  = analysis["ffxivTrackCount"].toInt();
    bool hasGuitar       = analysis["hasGuitar"].toBool();
    int totalPCs         = analysis["totalProgramChanges"].toInt();
    int autoTier         = analysis["autoDetectedTier"].toInt(2);
    QJsonArray guitarArr = analysis["guitarVariants"].toArray();
    QJsonArray percArr   = analysis["percussionTracks"].toArray();
    // v2.4.0 eligibility facts (review F066) - same numbers the gate used.
    const QJsonObject eligibility = analysis["eligibility"].toObject();
    int noteTrackCount   = analysis["noteTrackCount"].toInt();
    QJsonArray nonFfxivArr = analysis["nonFfxivNoteTracks"].toArray();
    const bool tier2Eligible = eligibility.isEmpty()
        || eligibility["tier2Eligible"].toBool();

    QString infoText = QString(
        "<b>%1</b> tracks detected, <b>%2</b> FFXIV instruments recognized<br>"
        "<b>%3</b> tracks with notes, <b>%4</b> of them not FFXIV instruments<br>"
        "Existing program changes: <b>%5</b>")
        .arg(trackCount).arg(ffxivTrackCount)
        .arg(noteTrackCount).arg(nonFfxivArr.size()).arg(totalPCs);

    if (!nonFfxivArr.isEmpty()) {
        // Track names come from the file and land in rich text - escape them.
        QStringList nv;
        for (const auto &v : nonFfxivArr) {
            QJsonObject e = v.toObject();
            nv << FFXIVChannelFixer::trackLabel(e).display().toHtmlEscaped();
        }
        infoText += QString("<br>Not FFXIV: <b>%1</b>").arg(nv.join(", "));
    }
    // What both modes remove: FFXIV ignores it, the editor's synth plays it.
    const int editorOnly = analysis["editorOnlyChannelEvents"].toInt();
    const int sysEx = analysis["sysExCount"].toInt();
    if (editorOnly > 0 || sysEx > 0) {
        QStringList parts;
        if (editorOnly > 0)
            parts << QString("%1 controller/pitch bend/aftertouch").arg(editorOnly);
        if (sysEx > 0) {
            const int resets = analysis["systemResetCount"].toInt();
            parts << (resets > 0 ? QString("%1 SysEx (%2 GM/GS/XG resets)").arg(sysEx).arg(resets)
                                 : QString("%1 SysEx").arg(sysEx));
        }
        infoText += QString("<br>Events FFXIV ignores: <b>%1</b> - both modes remove them")
                        .arg(parts.join(", "));
    }

    if (hasGuitar) {
        QStringList gv;
        for (const auto &v : guitarArr) gv << v.toString();
        infoText += QString("<br>Guitar variants: <b>%1</b>").arg(gv.join(", "));

        // Guitar tracks playing on a channel without a guitar program (e.g. a
        // Viola track renamed to a guitar): Preserve takes the program from
        // the track name instead of leaving the channel on program 0.
        const QJsonArray noProgArr = analysis["guitarTracksWithoutProgram"].toArray();
        if (!noProgArr.isEmpty()) {
            QStringList np;
            for (const auto &v : noProgArr) {
                const QJsonObject e = v.toObject();
                np << QString("%1 %2 (CH%3)").arg(e["index"].toInt())
                        .arg(e["name"].toString().toHtmlEscaped())
                        .arg(e["channel"].toInt());
            }
            infoText += QString("<br>Guitar tracks without a guitar program: <b>%1</b>"
                                " - the program is taken from the track name")
                            .arg(np.join(", "));
        }

        // The same on a channel another instrument plays on: Preserve leaves
        // that channel to the other instrument (its sound would be replaced).
        const QJsonArray sharedArr = analysis["guitarTracksOnSharedChannel"].toArray();
        if (!sharedArr.isEmpty()) {
            QStringList sp;
            for (const auto &v : sharedArr) {
                const QJsonObject e = v.toObject();
                sp << QString("%1 %2 (CH%3, %4)").arg(QString::number(e["index"].toInt()),
                        e["name"].toString().toHtmlEscaped(),
                        QString::number(e["channel"].toInt()),
                        e["sharedWith"].toString().toHtmlEscaped());
            }
            infoText += QString("<br>Guitar tracks on another instrument's channel: <b>%1</b>"
                                " - Preserve leaves these channels to that instrument;"
                                " move the guitar notes onto a guitar channel")
                            .arg(sp.join(", "));
        }
    }
    if (!percArr.isEmpty()) {
        QStringList pv;
        for (const auto &v : percArr) pv << v.toString();
        infoText += QString("<br>Percussion: <b>%1</b>").arg(pv.join(", "));
    }

    QString tierLabel;
    switch (autoTier) {
        case 3:  tierLabel = tr("Preserve (Minimal Changes)");  break;
        default: tierLabel = tr("Rebuild (Full Reassignment)");  break;
    }
    infoText += QString("<br><br>Auto-detected: <b>%1</b>").arg(tierLabel);
    if (!tier2Eligible) {
        infoText += QString("<br><span style='color:#c62828;'>%1</span>")
            .arg(FFXIVChannelFixer::tier2Reason(eligibility).display().toHtmlEscaped());
    }

    QLabel *infoLabel = new QLabel(infoText, infoGroup);
    infoLabel->setWordWrap(true);
    infoLayout->addWidget(infoLabel);
    mainLayout->addWidget(infoGroup);

    // --- Tier Selection ---
    QGroupBox *tierGroup = new QGroupBox(tr("Select Action"), this);
    QVBoxLayout *tierLayout = new QVBoxLayout(tierGroup);

    _tierGroup = new QButtonGroup(this);

    // Rebuild (Full Reassignment)
    _tier2Radio = new QRadioButton(tr("Rebuild (Full Reassignment)"), tierGroup);
    tierLayout->addWidget(_tier2Radio);
    QString tier2Text = QString(
        tr("Full channel reassignment:\n"
           "• Maps each track to its matching channel (T0→CH0, T1→CH1, …)\n"
           "• Percussion tracks → CH9\n"
           "• Removes all %n existing program change(s)\n"
           "• Removes controllers, pitch bend, aftertouch and SysEx (FFXIV ignores them)\n"
           "• Moves all events to correct channels\n"
           "• Inserts new program changes at tick 0\n"
           "Best for: New or unconfigured MIDI files.", nullptr, int(totalPCs)));
    QLabel *tier2Desc = new QLabel(tier2Text, tierGroup);
    tier2Desc->setWordWrap(true);
    tier2Desc->setStyleSheet("QLabel { color: gray; font-size: 10px; margin-left: 20px; margin-bottom: 8px; }");
    tierLayout->addWidget(tier2Desc);

    // Preserve (Minimal Changes)
    _tier3Radio = new QRadioButton(tr("Preserve (Minimal Changes)"), tierGroup);
    tierLayout->addWidget(_tier3Radio);
    QString tier3Text = QString(
        tr("Minimal-invasive preservation:\n"
           "\u2022 Keeps all existing channel assignments\n"
           "\u2022 Keeps the program changes of non-guitar channels\n"
           "\u2022 Refreshes guitar program changes (tick 0 + switch points)\n"
           "\u2022 Removes controllers, pitch bend, aftertouch and SysEx (FFXIV ignores them)\n"
           "\u2022 Auto-renames guitar tracks if first note differs from track name\n"
           "\u2022 Normalizes all note velocities to 127 (max)\n"
           "Best for: Already configured files needing a guitar touch-up."));
    QLabel *tier3Desc = new QLabel(tier3Text, tierGroup);
    tier3Desc->setWordWrap(true);
    tier3Desc->setStyleSheet("QLabel { color: gray; font-size: 10px; margin-left: 20px; margin-bottom: 8px; }");
    tierLayout->addWidget(tier3Desc);

    // v2.0: opt-in non-guitar instrument re-sync (Preserve only, default off
    // so plain Tier 3 keeps the non-guitar programs and moves no notes).
    _resyncCheck = new QCheckBox(tr("Re-sync non-guitar channel instruments from track names"), tierGroup);
    _resyncCheck->setChecked(false);
    _resyncCheck->setEnabled(false);
    _resyncCheck->setToolTip(tr(
        "Rewrites a channel's program change at tick 0 when it no longer matches\n"
        "the track name (e.g. after renaming Trumpet to Trombone). Only channels\n"
        "with a mismatch are touched; program changes later in the song are kept,\n"
        "and running the fixer again changes nothing.\n"
        "A non-guitar track on a guitar channel (a guitar track renamed to Cello)\n"
        "gets a free channel of its own and its notes move there; the guitar\n"
        "tracks and their channels stay as they are."));
    _resyncCheck->setStyleSheet("QCheckBox { margin-left: 20px; }");
    tierLayout->addWidget(_resyncCheck);

    _tierGroup->addButton(_tier2Radio, 2);
    _tierGroup->addButton(_tier3Radio, 3);

    mainLayout->addWidget(tierGroup);

    // --- Buttons ---
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    _abortButton = new QPushButton(tr("Abort"), this);
    _continueButton = new QPushButton(tr("Continue"), this);
    _continueButton->setEnabled(false); // disabled until selection
    _continueButton->setDefault(true);

    buttonLayout->addWidget(_continueButton);
    buttonLayout->addWidget(_abortButton);
    mainLayout->addLayout(buttonLayout);

    // --- Connections ---
    connect(_tierGroup, &QButtonGroup::idToggled, this, &FFXIVFixerDialog::onSelectionChanged);
    connect(_continueButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(_abortButton,    &QPushButton::clicked, this, &QDialog::reject);

    // Gate rule (c): more than 16 note-carrying tracks - Rebuild would merge
    // the rest onto channel 15, so only Preserve is offered.
    if (!tier2Eligible) {
        _tier2Radio->setEnabled(false);
        _tier2Radio->setToolTip(FFXIVChannelFixer::tier2Reason(eligibility).display());
        tier2Desc->setEnabled(false);
    }

    // Pre-select the auto-detected tier
    if (autoTier == 3 || !tier2Eligible)
        _tier3Radio->setChecked(true);
    else
        _tier2Radio->setChecked(true);
}

int FFXIVFixerDialog::selectedTier() const {
    int id = _tierGroup->checkedId();
    return (id == 2 || id == 3) ? id : 0;
}

bool FFXIVFixerDialog::resyncNonGuitarInstruments() const {
    return _resyncCheck && _resyncCheck->isChecked();
}

void FFXIVFixerDialog::onSelectionChanged() {
    _continueButton->setEnabled(_tierGroup->checkedId() >= 1);
    // The re-sync option belongs to Preserve mode (Tier 2 rebuilds all
    // non-guitar PCs anyway).
    _resyncCheck->setEnabled(_tierGroup->checkedId() == 3);
}
