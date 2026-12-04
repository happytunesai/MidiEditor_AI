#include "TaskInstructions.h"

namespace TaskInstructions {

namespace {
// The name is the user's text: one line and short where it stands in a
// sentence, and always concatenated, never .arg()-substituted ("%1").
QString shortName(const PromptProfile &task)
{
    const QString name = task.name.simplified();
    if (name.isEmpty())
        return QStringLiteral("(unnamed)");
    return name.size() > 80 ? name.left(77) + QStringLiteral("...") : name;
}
} // namespace

bool isActive(const PromptProfile &task)
{
    return !task.id.isEmpty() && !task.system.trimmed().isEmpty();
}

QString promptBlock(const PromptProfile &task, AnswerForm answerForm)
{
    if (!isActive(task))
        return QString();

    const QString questionsOnly = answerForm == AnswerForm::SimpleJson
        ? QStringLiteral(
              "reply with the questions only, as the single action\n"
              "  {\"actions\": [{\"action\": \"info\", \"explanation\": \"<your questions>\"}]}\n"
              "  and change nothing.")
        : QStringLiteral(
              "reply with the questions only, without any tool call,\n"
              "  and stop.");

    return QStringLiteral("## The User's Standing Instructions\n"
                          "\n"
                          "The user chose the task \"")
           + shortName(task)
           + QStringLiteral(
                 "\" for this conversation. The instructions below were written for it and count\n"
                 "for every request, so the request itself can be short.\n"
                 "- They come before the general working rules above, also before \"complete the full\n"
                 "  request in one turn\" and \"do not ask for follow-up\". The answer format and the\n"
                 "  available tools stay as described above.\n"
                 "- When they say to ask the user something first and the conversation does not hold\n"
                 "  the answers yet: ")
           + questionsOnly
           + QStringLiteral(
                 " The next message brings the answers; then do the work,\n"
                 "  and do not ask again for what was answered.\n"
                 "\n")
           + task.system;
}

QString composePrompt(const PromptParts &parts)
{
    QString prompt = parts.base;
    if (!parts.modelProfile.id.isEmpty()) {
        prompt = parts.modelProfile.appendToDefault
                     ? prompt + QStringLiteral("\n\n") + parts.modelProfile.system
                     : parts.modelProfile.system;
    }
    prompt += parts.modeRules;
    const QString task = promptBlock(parts.task, parts.answerForm);
    if (!task.isEmpty())
        prompt += QStringLiteral("\n\n") + task;
    if (!parts.fileInstructions.isEmpty())
        prompt += QStringLiteral("\n\n## Per-File Instructions\n") + parts.fileInstructions;
    return prompt;
}

QString mcpToolName()
{
    return QStringLiteral("get_task_instructions");
}

QJsonObject mcpToolSchema()
{
    return QJsonObject{
        {QStringLiteral("name"), mcpToolName()},
        {QStringLiteral("description"),
         QStringLiteral(
             "Read the user's standing instructions: the user can choose a task in the editor (a "
             "prompt written once for a recurring job) and then gives only short requests. Call "
             "this before you start working, and again when get_editor_state names another task. "
             "Returns the task's name and its full text, or that no task is chosen.")},
        {QStringLiteral("inputSchema"),
         QJsonObject{{QStringLiteral("type"), QStringLiteral("object")},
                     {QStringLiteral("properties"), QJsonObject()}}}};
}

QJsonObject mcpToolResult(const PromptProfile &task)
{
    QJsonObject result;
    result[QStringLiteral("success")] = true;
    result[QStringLiteral("taskChosen")] = isActive(task);
    if (!isActive(task)) {
        result[QStringLiteral("note")] = QStringLiteral(
            "No task is chosen in the editor. Work from the user's request alone.");
        return result;
    }
    result[QStringLiteral("name")] = task.name;
    result[QStringLiteral("instructions")] = task.system;
    result[QStringLiteral("note")] = QStringLiteral(
        "The user's standing instructions for every request. When they say to ask the user "
        "something first and you do not have the answers yet, ask in your reply and change nothing "
        "until the user has answered.");
    return result;
}

QString mcpInitializeInstructions(const PromptProfile &task)
{
    if (!isActive(task))
        return QString();
    return QStringLiteral("The user chose the task \"") + shortName(task)
           + QStringLiteral("\" in MidiEditor AI. It has standing instructions for every request: call ")
           + mcpToolName()
           + QStringLiteral(" and follow them before you start working. The user can choose another "
                            "task at any time; get_editor_state names the current one.");
}

QJsonObject withTaskInState(QJsonObject state, const PromptProfile &task)
{
    if (isActive(task)) {
        state[QStringLiteral("task")] = QJsonObject{
            {QStringLiteral("name"), shortName(task)},
            {QStringLiteral("hint"),
             QStringLiteral("The user chose this task. Call ") + mcpToolName()
                 + QStringLiteral(" and follow its instructions before you start working.")}};
    }
    return state;
}

} // namespace TaskInstructions
