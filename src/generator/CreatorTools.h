#ifndef CREATORTOOLS_H
#define CREATORTOOLS_H

/*
 * MidiCreator (issue #16): the tools of MidiPilot's Creator mode. The agent
 * keeps the editor's reading tools and gets write_passage - the MIDI model
 * writes bars of the document and the user picks a variant (CreatorSession);
 * the call returns with the decision - and add_instrument_track, an empty
 * track with an instrument on a free channel, for a part the document does
 * not have yet (write_passage then writes it). Only the Creator mode offers it (not
 * the Agent mode, not MCP clients); it needs no opt-in: choosing the mode is
 * the user's.
 */

#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <QStringList>

#include <functional>

class MainWindow;
class MidiFile;

namespace CreatorTools {

bool handles(const QString &toolName);
bool isAsync(const QString &toolName);
QJsonArray schemas();
/** The editor tools the Creator mode keeps (reading only). */
QStringList editorTools();
/** The Creator mode's system prompt. */
QString guide();

/** The tools that answer at once (add_instrument_track). */
QJsonObject execute(const QString &toolName, const QJsonObject &args, MidiFile *file, MainWindow *mainWindow,
                    const QString &actor);

std::function<void()> executeAsync(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                   MainWindow *mainWindow, const QString &actor,
                                   std::function<void(const QJsonObject &)> done);

} // namespace CreatorTools

#endif // CREATORTOOLS_H
