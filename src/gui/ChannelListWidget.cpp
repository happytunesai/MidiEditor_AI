/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "ChannelListWidget.h"
#include <QAction>
#include <QContextMenuEvent>
#include <QDebug>
#include <QGridLayout>
#include <QLabel>
#include <QMenu>
#include <QPainter>
#include <QToolBar>
#include <QWidget>

#include "Appearance.h"
#include "ChannelVisibilityManager.h"
#include "ColoredWidget.h"
#include "MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../protocol/Protocol.h"

#define ROW_HEIGHT 85

ChannelListItem::ChannelListItem(int ch, ChannelListWidget *parent)
    : QWidget(parent) {
    channelList = parent;
    channel = ch;
    loudAction = nullptr;
    soloAction = nullptr;

    setContentsMargins(0, 0, 0, 0);
    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);
    layout->setVerticalSpacing(1);

    colored = new ColoredWidget(*(Appearance::channelColor(channel)), this);
    layout->addWidget(colored, 0, 0, 2, 1);
    QString text = tr("Channel %1").arg(channel);
    if (channel == 16) {
        text = tr("General Events");
    } else if (channel == 9) {
        text = tr("Percussion");
    }
    QLabel *text1 = new QLabel(text, this);
    text1->setFixedHeight(15);
    layout->addWidget(text1, 0, 1, 1, 1);

    instrumentLabel = new QLabel(tr("none"), this);
    instrumentLabel->setFixedHeight(15);
    layout->addWidget(instrumentLabel, 1, 1, 1, 1);

    QToolBar *toolBar = new QToolBar(this);
    _toolBar = toolBar;
    toolBar->setIconSize(QSize(12, 12));
    QPalette palette = toolBar->palette();
    palette.setColor(QPalette::Window, Appearance::toolbarBackgroundColor());
    toolBar->setPalette(palette);

    // visibility
    visibleAction = new QAction(tr("Channel visible"), toolBar);
    Appearance::setActionIcon(visibleAction, ":/run_environment/graphics/channelwidget/visible.png");
    visibleAction->setCheckable(true);
    visibleAction->setChecked(true);
    toolBar->addAction(visibleAction);
    connect(visibleAction, SIGNAL(toggled(bool)), this, SLOT(toggleVisibility(bool)));

    // audibility
    if (channel < 16) {
        loudAction = new QAction(tr("Channel audible"), toolBar);
        Appearance::setActionIcon(loudAction, ":/run_environment/graphics/channelwidget/loud.png");
        loudAction->setCheckable(true);
        loudAction->setChecked(true);
        toolBar->addAction(loudAction);
        connect(loudAction, SIGNAL(toggled(bool)), this, SLOT(toggleAudibility(bool)));

        // solo
        soloAction = new QAction(tr("Solo mode"), toolBar);
        Appearance::setActionIcon(soloAction, ":/run_environment/graphics/channelwidget/solo.png");
        soloAction->setCheckable(true);
        soloAction->setChecked(false);
        toolBar->addAction(soloAction);
        connect(soloAction, SIGNAL(toggled(bool)), this, SLOT(toggleSolo(bool)));

        toolBar->addSeparator();

        if (channel != 9) {
            // instrument
            QAction *instrumentAction = new QAction(tr("Select instrument"), toolBar);
            Appearance::setActionIcon(instrumentAction, ":/run_environment/graphics/channelwidget/instrument.png");
            toolBar->addAction(instrumentAction);
            connect(instrumentAction, SIGNAL(triggered()), this, SLOT(instrument()));
        }
    }

    layout->addWidget(toolBar, 2, 1, 1, 1);

    layout->setRowStretch(2, 1);
    setContentsMargins(5, 1, 5, 0);
    setFixedHeight(ROW_HEIGHT);
}

void ChannelListItem::toggleVisibility(bool visible) {
    UiText text = UiText::translate("ChannelListItem", "Hide channel");
    if (visible) {
        text = UiText::translate("ChannelListItem", "Show channel");
    }
    channelList->midiFile()->protocol()->startNewAction(text);

    // Use global visibility manager to avoid corrupted MidiChannel access
    ChannelVisibilityManager::instance().setChannelVisible(channel, visible);

    // Also try to update the MidiChannel object (with safety)
    try {
        channelList->midiFile()->channel(channel)->setVisible(visible);
    } catch (...) {
        qWarning() << "ChannelListItem: Failed to update MidiChannel" << channel << "visibility";
    }

    channelList->midiFile()->protocol()->endAction();
    emit channelStateChanged();
}

void ChannelListItem::toggleAudibility(bool audible) {
    UiText text = UiText::translate("ChannelListItem", "Mute channel");
    if (audible) {
        text = UiText::translate("ChannelListItem", "Channel audible");
    }
    channelList->midiFile()->protocol()->startNewAction(text);
    channelList->midiFile()->channel(channel)->setMute(!audible);
    channelList->midiFile()->protocol()->endAction();
    emit channelStateChanged();
}

void ChannelListItem::toggleSolo(bool solo) {
    UiText text = UiText::translate("ChannelListItem", "Enter solo mode");
    if (!solo) {
        text = UiText::translate("ChannelListItem", "Exited solo mode");
    }
    channelList->midiFile()->protocol()->startNewAction(text);
    channelList->midiFile()->channel(channel)->setSolo(solo);
    channelList->midiFile()->protocol()->endAction();
    emit channelStateChanged();
}

void ChannelListItem::instrument() {
    emit selectInstrumentClicked(channel);
}

void ChannelListItem::onBeforeUpdate() {
    QString text = MidiFile::instrumentName(channelList->midiFile()->channel(channel)->progAtTick(channelList->midiFile()->cursorTick()));
    if (channel == 16) {
        text = tr("Events affecting all channels");
    } else if (channel == 9) {
        text = tr("Drums and percussion events");
    }
    instrumentLabel->setText(text);

    if (channelList->midiFile()->channel(channel)->eventMap()->isEmpty()) {
        colored->setColor(Qt::lightGray);
    } else {
        colored->setColor(*(Appearance::channelColor(channel)));
    }

    // Use global visibility manager to avoid corrupted MidiChannel access
    bool currentVisibility = ChannelVisibilityManager::instance().isChannelVisible(channel);
    if (visibleAction->isChecked() != currentVisibility) {
        disconnect(visibleAction, SIGNAL(toggled(bool)), this, SLOT(toggleVisibility(bool)));
        visibleAction->setChecked(currentVisibility);
        connect(visibleAction, SIGNAL(toggled(bool)), this, SLOT(toggleVisibility(bool)));
        emit channelStateChanged();
    }

    if (channel < 16 && (loudAction->isChecked()) == (channelList->midiFile()->channel(channel)->mute())) {
        disconnect(loudAction, SIGNAL(toggled(bool)), this, SLOT(toggleAudibility(bool)));
        loudAction->setChecked(!channelList->midiFile()->channel(channel)->mute());
        connect(loudAction, SIGNAL(toggled(bool)), this, SLOT(toggleAudibility(bool)));
        emit channelStateChanged();
    }

    if (channel < 16 && (soloAction->isChecked()) != (channelList->midiFile()->channel(channel)->solo())) {
        disconnect(soloAction, SIGNAL(toggled(bool)), this, SLOT(toggleSolo(bool)));
        soloAction->setChecked(channelList->midiFile()->channel(channel)->solo());
        connect(soloAction, SIGNAL(toggled(bool)), this, SLOT(toggleSolo(bool)));
        emit channelStateChanged();
    }
}

ChannelListWidget::ChannelListWidget(QWidget *parent)
    : QListWidget(parent) {
    setSelectionMode(QAbstractItemView::NoSelection);
    setStyleSheet(Appearance::listBorderStyle());

    for (int channel = 0; channel < 17; channel++) {
        ChannelListItem *widget = new ChannelListItem(channel, this);
        QListWidgetItem *item = new QListWidgetItem();
        item->setSizeHint(QSize(0, ROW_HEIGHT));
        addItem(item);
        setItemWidget(item, widget);
        items.append(widget);

        connect(widget, SIGNAL(channelStateChanged()), this, SIGNAL(channelStateChanged()));
        connect(widget, SIGNAL(selectInstrumentClicked(int)), this, SIGNAL(selectInstrumentClicked(int)));
    }

    file = 0;
}

void ChannelListWidget::setFile(MidiFile *f) {
    // Editor groups (Phase 28): this dock is shared across documents and is
    // re-bound on every pane/tab switch. Drop the previous file's protocol
    // connection and use UniqueConnection so we don't stack a fresh
    // actionFinished->update() on each switch - every duplicate re-runs the
    // 17-item refresh (a progAtTick scan each) for one edit. Mirrors the
    // disconnect+UniqueConnection treatment in TrackListWidget::setFile.
    if (file && file != f && file->protocol()) {
        disconnect(file->protocol(), SIGNAL(actionFinished()), this, SLOT(update()));
    }
    file = f;
    if (file && file->protocol()) {
        connect(file->protocol(), SIGNAL(actionFinished()), this, SLOT(update()),
                Qt::UniqueConnection);
    }
    update();
}

void ChannelListWidget::update() {
    // Every row resolves through midiFile(); with no document bound there is
    // nothing to refresh (setFile(nullptr) is a legal state).
    if (!file) {
        QListWidget::update();
        return;
    }
    foreach(ChannelListItem* item, items) {
        item->onBeforeUpdate();
    }

    QListWidget::update();
}

MidiFile *ChannelListWidget::midiFile() {
    return file;
}

void ChannelListItem::refreshColors() {
    if (_toolBar) {
        QPalette palette = _toolBar->palette();
        palette.setColor(QPalette::Window, Appearance::toolbarBackgroundColor());
        _toolBar->setPalette(palette);
    }
}

void ChannelListWidget::refreshColors() {
    foreach(ChannelListItem* item, items) {
        item->refreshColors();
    }
    QListWidget::update();
}

void ChannelListWidget::contextMenuEvent(QContextMenuEvent *event) {
    if (!file) {
        QListWidget::contextMenuEvent(event);
        return;
    }
    QListWidgetItem *item = itemAt(event->pos());
    if (!item) {
        QListWidget::contextMenuEvent(event);
        return;
    }
    const int channel = this->row(item);
    if (channel < 0 || channel > 15) {
        // Row 16 is the meta row (no MIDI channel) — no tempo conversion entry.
        QListWidget::contextMenuEvent(event);
        return;
    }
    MainWindow *mw = qobject_cast<MainWindow *>(window());
    if (!mw) {
        QListWidget::contextMenuEvent(event);
        return;
    }
    QMenu menu(this);

    // Channel-scoped event ops reuse the existing QAction-data slots (the action
    // carries the channel index in data()). meow has no channel menu - this is a
    // bonus over the reference build.
    QAction *selectAct = menu.addAction(tr("Select All Events"));
    selectAct->setData(channel);
    connect(selectAct, &QAction::triggered, mw, [mw, selectAct]() {
        mw->selectAllFromChannel(selectAct);
    });

    QAction *removeAct = menu.addAction(tr("Remove Events"));
    removeAct->setData(channel);
    connect(removeAct, &QAction::triggered, mw, [mw, removeAct]() {
        mw->deleteChannel(removeAct);
    });

    menu.addSeparator();

    QAction *convertTempoAct = menu.addAction(tr("Convert Tempo, Preserve Duration..."));
    connect(convertTempoAct, &QAction::triggered, mw, [mw, channel]() {
        mw->convertTempoForChannel(channel);
    });

    menu.exec(event->globalPos());
}
