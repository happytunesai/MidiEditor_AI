#ifndef MIDIMODELSSETTINGSWIDGET_H
#define MIDIMODELSSETTINGSWIDGET_H

/*
 * MidiCreator (issue #16): the Settings page "MIDI Models" - what one sets
 * once for the MidiCreator, Song Plan and Transcribe tabs: where the Space
 * models run, whose Hugging Face token they carry, whether MidiPilot and MCP
 * clients may use the models, where the models on this PC run, and how a song
 * build fills its sections. The tabs keep what is chosen per run (model,
 * mode, bars, knobs) and show a short line of what is set here, with a link
 * to this page.
 *
 * - Every choice is stored the moment it is made, under the keys the tabs
 *   stored it under before (Generator/*), so nothing a user set is lost by
 *   the move. MidiModelsSettings::changed() tells the open tabs.
 * - The page holds only widgets of its own: the Settings dialog deletes
 *   itself on close and takes every child of its pages with it.
 * - The graphics card check loads the CUDA runtime, so it runs when the page
 *   is first shown - never when the Settings dialog is merely opened.
 */

#include "../gui/SettingsWidget.h"

#include <QObject>
#include <QString>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QShowEvent;

/** What the page stores, read for the tabs, and the signal that it changed. */
class MidiModelsSettings : public QObject {
    Q_OBJECT

public:
    static MidiModelsSettings *instance();

    /** The user wants the models on this PC on the graphics card
     *  (Generator/native_device) - whether or not one can run them now. */
    static bool graphicsCardWanted();
    /** Where the models on this PC run now: "processor", "graphics card
     *  (<card>)", or "processor (the graphics card is not available)". Runs
     *  the graphics card check (once, then cached) only when the card is
     *  wanted - so call it while a panel is visible, not at start-up. */
    static QString deviceName();
    /** A tool tip for deviceName(): what the check found, and where to change it. */
    static QString deviceToolTip();
    /** Where the Space models run: "public Spaces", or each server's host. */
    static QString serversText();
    /** Whose token the Space runs carry: "anonymous" or the profile's name.
     *  Never the token itself. */
    static QString accountText();
    /** After the model manager closed: what was missing for the graphics card
     *  may be there now. Looked for again only when the card is wanted and the
     *  last check found it unusable; the tabs are told. */
    static void recheckDevice();

    /** Tells the tabs that a setting of the page changed. */
    void notifyChanged();
    /** Another editor window may have changed what this page stores (they
     *  share the settings) or installed or deleted a model: looked at when the
     *  editor becomes the active application. A change is announced here as
     *  if it had been made here - the tabs show what the next run uses, and
     *  MCP clients hear when the AI tools were switched on or off. */
    void noticeChangesElsewhere();

signals:
    void changed();

private:
    explicit MidiModelsSettings(QObject *parent = nullptr);
    /** What the page stores, in a form to compare (never a token). */
    static QString storedSignature();

    QString _seen;              ///< storedSignature() at the last announcement
    bool _seenAiTools = false;  ///< the opt-in at the last announcement
};

class MidiModelsSettingsWidget : public SettingsWidget {
    Q_OBJECT

public:
    explicit MidiModelsSettingsWidget(QWidget *parent = nullptr);

    bool accept() override;
    QIcon icon() override;

protected:
    void showEvent(QShowEvent *event) override;

private:
    /** Stores both server addresses when they differ from the stored ones. */
    void storeServers();
    void updateServerWarning();
    /** The server fields wait while a generation runs: it keeps its server. */
    void updateBusy();
    void fillAccounts();
    void updateDevice();
    void updateRuntime();
    void openModels();
    /** Tells the tabs (MidiModelsSettings::changed). */
    void notifyTabs();

    QLineEdit *_composerUrl = nullptr;
    QLineEdit *_orpheusUrl = nullptr;
    QPushButton *_composerDefault = nullptr;
    QPushButton *_orpheusDefault = nullptr;
    QLabel *_serverWarning = nullptr;
    QComboBox *_account = nullptr;
    QLabel *_accountHint = nullptr;
    QCheckBox *_aiTools = nullptr;
    QCheckBox *_gpu = nullptr;
    QLabel *_deviceStatus = nullptr;
    QLabel *_deviceHint = nullptr;
    QPushButton *_recheck = nullptr;
    QLineEdit *_modelsFolder = nullptr;
    QLabel *_runtime = nullptr;
    QCheckBox *_fillSections = nullptr;
    bool _deviceChecked = false;  ///< the graphics card check ran for this page
};

#endif // MIDIMODELSSETTINGSWIDGET_H
