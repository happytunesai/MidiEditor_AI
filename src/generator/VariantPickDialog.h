#ifndef VARIANTPICKDIALOG_H
#define VARIANTPICKDIALOG_H

/*
 * MidiCreator (issue #16): the Song Plan's pick window. When the build lets
 * the user pick (SongBuilder::Options::userPicks), it waits after every
 * generated section and this window lists the section's variants in the
 * score's order. The selected one is put into the song for listening
 * (SongBuilder::previewVariant) - exactly as it would be used - and plays on
 * its own or with a lead-in of the song before it (VariantPreview). "Use This
 * Variant" keeps it, "Generate Again" asks for new ones, "Let the Score Pick
 * the Rest" ends the waiting. The window is not modal and stays open for the
 * whole build; closing it only hides it (the Song Plan tab opens it again).
 */

#include "SongBuilder.h"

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
    explicit VariantPickDialog(MainWindow *mainWindow, QWidget *parent = nullptr);

    /** Shows the waiting section's variants and brings the window up. */
    void showOffer();

public slots:
    void reject() override;

protected:
    void hideEvent(QHideEvent *event) override;

private:
    void fill();
    int currentVariant() const;
    /** Puts the selected variant into the song; plays it when \a autoPlay
     *  and "Play a variant when it is selected" allow. */
    void preview(bool autoPlay);
    void waitForNext(const QString &text);
    void play(bool leadIn);
    void togglePlay();
    void useSelected();
    void generateAgain();
    void handOver();
    void updateRow(int variant);
    void updateUi();
    void setStatus(const QString &text, bool error = false);

    MainWindow *_mainWindow = nullptr;
    SongBuilder::PickOffer _offer;
    bool _filling = false;
    bool _lastLeadIn = true;   ///< which Play the auto-play and Space repeat

    QLabel *_title = nullptr;
    QLabel *_suggestion = nullptr;
    QTreeWidget *_list = nullptr;
    QPushButton *_playSection = nullptr;
    QPushButton *_playLeadIn = nullptr;
    QComboBox *_leadIn = nullptr;
    QPushButton *_stop = nullptr;
    QCheckBox *_autoPlay = nullptr;
    QPushButton *_use = nullptr;
    QPushButton *_again = nullptr;
    QPushButton *_handOver = nullptr;
    QLabel *_status = nullptr;
};

#endif // VARIANTPICKDIALOG_H
