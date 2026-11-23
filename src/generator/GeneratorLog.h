#ifndef GENERATORLOG_H
#define GENERATORLOG_H

/*
 * The logging category of the generator features (MidiCreator, Song Plan,
 * Transcribe, the local and remote model backends): "midieditor.generator",
 * set like every other category on the Logging page (level, per-category
 * rules) and written to the app's log file.
 *
 * What goes in: job starts and ends with model and backend, the device a
 * model runs on and why it fell back, HTTP status and the first bytes of an
 * error body, download and checksum results, edits a check made. Never
 * tokens, keys, prompts or file contents.
 *
 * Header-only on purpose: the generator sources are linked into several test
 * programs one by one, and a category defined in a .cpp of its own would have
 * to be added to each of them. Same as Q_LOGGING_CATEGORY: one function-local
 * static per process.
 */

#include <QLoggingCategory>

inline const QLoggingCategory &generatorLog() {
    static const QLoggingCategory category("midieditor.generator");
    return category;
}

#endif // GENERATORLOG_H
