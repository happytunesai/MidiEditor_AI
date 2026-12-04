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

#include "AboutDialog.h"
#include "Appearance.h"

#include <QApplication>
#include <QFile>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QTextBrowser>
#include <QTextStream>
#include <QVariant>

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent) {
    setMinimumWidth(550);
    setMaximumHeight(450);
    setWindowTitle(tr("About"));
    // Note: setWindowIcon doesn't use QAction, so we keep the direct approach
    setWindowIcon(Appearance::adjustIconForDarkMode(":/run_environment/graphics/icon.png"));
    QGridLayout *layout = new QGridLayout(this);

    QLabel *icon = new QLabel();
    QPixmap iconPixmap = Appearance::adjustIconForDarkMode(QPixmap(":/run_environment/graphics/midieditor.png"), "midieditor");
    icon->setPixmap(iconPixmap.scaledToWidth(80, Qt::SmoothTransformation));
    icon->setFixedSize(80, 80);
    layout->addWidget(icon, 0, 0, 3, 1);

    QLabel *title = new QLabel("<h1>" + QApplication::applicationName() + "</h1>", this);
    layout->addWidget(title, 0, 1, 1, 2);
    if (Appearance::shouldUseDarkMode()) {
        title->setStyleSheet("color: white");
    } else {
        title->setStyleSheet("color: black");
    }

    //: %1 = version number, %2 = 32 or 64
    QLabel *version = new QLabel(tr("Version: %1 (%2-Bit)")
                                     .arg(QApplication::applicationVersion(),
                                          QApplication::instance()->property("arch").toString()),
                                 this);
    layout->addWidget(version, 1, 1, 1, 2);
    if (Appearance::shouldUseDarkMode()) {
        version->setStyleSheet("color: #cccccc");
    } else {
        version->setStyleSheet("color: black");
    }

    QScrollArea *a = new QScrollArea(this);
    QString contributors = "<p>";
    QString delim = "";
    foreach(QString contributor, loadContributors()) {
        contributors = contributors + delim + contributor;
        delim = "<br/>";
    }
    contributors = contributors + "</p>";

    // Only in a build that runs models on this PC: ONNX Runtime's binaries are
    // passed on under the MIT license, which wants its notice to go with them,
    // and the models belong to their authors - the place that states each
    // model's license is named here instead of a list that would go stale.
    // Whole sentences: the label wraps them (a translation has its own length).
    QString nativeLibraries;
    QString nativeModels;
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    nativeLibraries = QStringLiteral("<br>"
                                     "<a href=\"https://github.com/microsoft/onnxruntime\">ONNX Runtime</a>"
                                     " (Copyright (c) Microsoft Corporation)<br>")
                      + tr("MIT License - runs the models on this PC, downloaded "
                           "on demand with its LICENSE.txt and ThirdPartyNotices.txt");
    nativeModels = QStringLiteral("<h3>") + tr("Models", "About dialog: heading") + QStringLiteral("</h3><p>")
                   + tr("The models for MidiCreator, Song Plan and Transcribe are "
                        "downloaded on demand and are licensed by their authors. "
                        "The Native models window (Models...) shows each model's "
                        "license; its Hugging Face page button opens the model's page.")
                   + QStringLiteral("</p>");
#endif

    // The sentences and headings in the interface language; names, links and
    // copyright lines as they are written.
    const QString h3 = QStringLiteral("<h3>%1</h3>");
    QLabel *content = new QLabel(QStringLiteral("<html><body><h3>MidiEditor AI</h3><p>")
                                 //: About dialog; %1 = the author's user name
                                 + tr("AI-powered fork by %1").arg(QStringLiteral("happytunesai"))
                                 + QStringLiteral("<br>"
                                                  "GitHub: <a href=\"https://github.com/happytunesai/MidiEditor_AI\">github.com/happytunesai/MidiEditor_AI</a><br>"
                                                  "Hugging Face: <a href=\"https://huggingface.co/happytunesai\">huggingface.co/happytunesai</a> - ")
                                 + tr("the models converted for the editor and its ONNX Runtime")
                                 + QStringLiteral("<br></p>")
                                 //: About dialog heading; %1 = the author's user name
                                 + h3.arg(tr("Based on MidiEditor by %1").arg(QStringLiteral("Meowchestra")))
                                 + QStringLiteral("<p>"
                                                  "Meowchestra - <a href=\"https://ko-fi.com/meowchestra\">ko-fi.com/meowchestra</a><br>"
                                                  "GitHub: <a href=\"https://github.com/Meowchestra/MidiEditor\">github.com/Meowchestra/MidiEditor</a><br>"
                                                  "</p>")
                                 + h3.arg(tr("Original MidiEditor by", "About dialog heading: the author's name follows"))
                                 + QStringLiteral("<p>"
                                                  "Markus Schwenk - github.com/markusschwenk<br>")
                                 //: About dialog; %1 = a link to the web site
                                 + tr("Website: %1").arg(QStringLiteral("<a href=\"https://midieditor.org/\">midieditor.org</a>"))
                                 + QStringLiteral("<br></p>")
                                 + h3.arg(tr("Fork Heritage", "About dialog heading: the projects this one comes from"))
                                 + QStringLiteral("<p>"
                                                  "<a href=\"https://github.com/jingkaimori/midieditor\">jingkaimori/midieditor</a> &rarr; "
                                                  "<a href=\"https://github.com/PROPHESSOR/ProMidEdit\">ProMidEdit</a> &rarr; "
                                                  "<a href=\"https://github.com/markusschwenk/midieditor\">MidiEditor</a>"
                                                  "</p>")
                                 + h3.arg(tr("Contributors", "About dialog: heading"))
                                 + contributors
                                 + h3.arg(tr("Credits", "About dialog: heading"))
                                 + QStringLiteral("<p>")
                                 //: About dialog; %1 = the designer's name and web site
                                 + tr("3D icons by %1").arg(QStringLiteral("Double-J Design (http://www.doublejdesign.co.uk)"))
                                 + QStringLiteral("<br>")
                                 //: About dialog; %1 = the designer's name
                                 + tr("Flat icons designed by %1").arg(QStringLiteral("Freepik"))
                                 + QStringLiteral("<br>")
                                 //: About dialog; %1 = the author's name
                                 + tr("Metronome sound by %1").arg(QStringLiteral("Mike Koenig"))
                                 + QStringLiteral("<br></p>")
                                 + h3.arg(tr("Third party Libraries", "About dialog: heading"))
                                 + QStringLiteral("<p>"
                                                  "RtMidi (Copyright (c) 2003-2014 Gary P. Scavone)")
                                 + nativeLibraries
                                 + QStringLiteral("</p>")
                                 + nativeModels
                                 + QStringLiteral("</body></html>"));
    content->setWordWrap(true);
    a->setWidgetResizable(true);
    a->setWidget(content);
    a->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    a->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    layout->addWidget(a, 2, 1, 2, 2);

    if (Appearance::shouldUseDarkMode()) {
        content->setStyleSheet("color: white; background-color: #404040; padding: 5px");
        // Don't override scroll area styling - let it inherit from application
        a->setStyleSheet("QScrollArea { background-color: #404040; }");
    } else {
        content->setStyleSheet("color: black; background-color: white; padding: 5px");
        // Don't override scroll area styling - let it inherit from application
        a->setStyleSheet("QScrollArea { background-color: white; }");
    }

    content->setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    content->setOpenExternalLinks(true);

    layout->setRowStretch(3, 1);
    layout->setColumnStretch(1, 1);

    QFrame *f = new QFrame(this);
    f->setFrameStyle(QFrame::HLine | QFrame::Sunken);
    layout->addWidget(f, 4, 0, 1, 3);

    QPushButton *close = new QPushButton(tr("Close"));
    layout->addWidget(close, 5, 2, 1, 1);
    connect(close, SIGNAL(clicked()), this, SLOT(hide()));
}

QList<QString> AboutDialog::loadContributors() {
    QList<QString> list;

    QFile file(":/CONTRIBUTORS");
    if (!file.open(QFile::ReadOnly | QFile::Text))
        return list;

    QTextStream in(&file);
    while (!in.atEnd()) {
        list.append(in.readLine());
    }

    return list;
}
