#ifndef TASKINSTRUCTIONS_H
#define TASKINSTRUCTIONS_H

#include "PromptProfile.h"

#include <QJsonObject>
#include <QString>

/**
 * \brief Phase 56: puts the system prompt together and hands the chosen task
 *        to MCP clients.
 *
 * Pure text work, no settings and no UI: the callers look the profiles up in
 * PromptProfileStore. Everything written here is for the AI and English; the
 * user's own text goes through unchanged.
 */
namespace TaskInstructions {

/** How a question to the user is answered in the mode the prompt is for. */
enum class AnswerForm {
    Text,      ///< Agent and Creator mode: a reply without a tool call.
    SimpleJson ///< Simple mode: the JSON action "info".
};

/** The parts of a system prompt, in the order they are sent. */
struct PromptParts {
    QString base;               ///< The mode's own prompt.
    PromptProfile modelProfile; ///< The model's profile; id-empty = none.
    QString modeRules;          ///< Added as it is (FFXIV rules, generator primer).
    PromptProfile task;         ///< The chosen task; id-empty = none.
    QString fileInstructions;   ///< The per-file preset's instructions.
    AnswerForm answerForm = AnswerForm::Text;
};

/** The whole system prompt. Its length is what the history is cut against. */
QString composePrompt(const PromptParts &parts);

/** True when \a task is chosen and has a text. */
bool isActive(const PromptProfile &task);

/** The task's block in the system prompt; empty without an active task. */
QString promptBlock(const PromptProfile &task, AnswerForm answerForm);

// --- MCP ---------------------------------------------------------------

/** "get_task_instructions" - offered to MCP clients only: MidiPilot's own
 *  agent has the text in its prompt. */
QString mcpToolName();

/** The tool as it stands in the MCP tools/list. */
QJsonObject mcpToolSchema();

/** The answer of the tool. */
QJsonObject mcpToolResult(const PromptProfile &task);

/** The `instructions` of the MCP initialize answer; empty = leave it out.
 *  Short on purpose, clients cut long ones. */
QString mcpInitializeInstructions(const PromptProfile &task);

/** \a state (EditorContext::captureState) with the chosen task named in it,
 *  for a client that connected before the task was chosen. */
QJsonObject withTaskInState(QJsonObject state, const PromptProfile &task);

} // namespace TaskInstructions

#endif // TASKINSTRUCTIONS_H
