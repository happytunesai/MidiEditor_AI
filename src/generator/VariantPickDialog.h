#ifndef VARIANTPICKDIALOG_H
#define VARIANTPICKDIALOG_H

/*
 * MidiCreator (issue #16): the pick window. A generation whose variants wait
 * for the user's pick (a VariantPicker: the Song Plan's build, MidiPilot's
 * Creator mode) lists them here in the score's order. The selected one is put
 * into the document for listening (VariantPicker::previewVariant) - exactly as
 * it would be used - and plays on its own or in context, with bars of the
 * piece before (and after) it (VariantPreview). "Use This Variant" keeps it,
 * "Generate Again" asks for new ones; a picker may offer handing over the rest
 * or keeping none. The window is not modal; closing it (Close, Esc, the X)
 * only hides it - the variants keep waiting and its owner opens it again (the
 * owner also forwards the picker's progress).
 *
 * An offer that arrives while the user works elsewhere does not take the
 * keyboard: typing meant for another window would preview variants, and Enter
 * would keep one unheard. The window comes up without being activated and the
 * taskbar entry flashes; it takes the focus only when the user asked for it.
 */

#include "VariantPicker.h"

#include <QDialog>

class MainWindow;
class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QTreeWidget;

class VariantPickDialog : public QDialog {
    Q_OBJECT

public:
    VariantPickDialog(MainWindow *mainWindow, VariantPicker *picker, QWidget *parent = nullptr);

    /** Shows the picker's waiting variants and brings the window up - with
     *  the keyboard focus when \a activate (the user asked for the window),
     *  when the window has it already, or when a button was just clicked to
     *  open it; otherwise without taking it. */
    void showOffer(bool activate = false);
    /** Shows the window as it is (waiting or with an offer) - see showOffer()
     *  for \a activate. */
    void present(bool activate);
    /** Between two picks (the next generation runs): \a text says what happens. */
    void waitForNext(const QString &text);
    /** A line from the owner while nothing waits (progress of the next run). */
    void setStatusText(const QString &text);

public slots:
    void reject() override;

protected:
    void hideEvent(QHideEvent *event) override;

private:
    void fill();
    int currentVariant() const;
    /** Puts the selected variant into the document; plays it when \a autoPlay
     *  and "Play a variant when it is selected" allow. */
    void preview(bool autoPlay);
    void play(bool inContext);
    /** A Play button was clicked: auto-play and Space repeat that one from now on. */
    void rememberPlayChoice(bool inContext);
    /** The geometry restored from the last session: kept when most of the
     *  window lies on the main window's screen, else centred over the main
     *  window (a monitor that is off or gone would hide it). */
    void keepOnMainWindowScreen();
    /** The focus is on a button outside this window: one was just clicked to
     *  open it. */
    bool openedByClick() const;
    void togglePlay();
    void useSelected();
    void generateAgain();
    void handOver();
    void discard();
    void updateRow(int variant);
    void updateUi();
    void setStatus(const QString &text, bool error = false);

    MainWindow *_mainWindow = nullptr;
    VariantPicker *_picker = nullptr;
    VariantPicker::Offer _offer;
    bool _filling = false;
    bool _lastInContext = true;   ///< which Play the auto-play and Space repeat
    bool _placementChecked = false; ///< the restored geometry was checked against the screens

    QPushButton *_close = nullptr;

    QLabel *_title = nullptr;
    QLabel *_suggestion = nullptr;
    QTreeWidget *_list = nullptr;
    QPushButton *_playAlone = nullptr;
    QPushButton *_playContext = nullptr;
    QComboBox *_context = nullptr;
    QPushButton *_stop = nullptr;
    QCheckBox *_autoPlay = nullptr;
    QPushButton *_use = nullptr;
    QPushButton *_again = nullptr;
    QPushButton *_handOver = nullptr;
    QPushButton *_discard = nullptr;
    QLabel *_status = nullptr;
};

#endif // VARIANTPICKDIALOG_H
