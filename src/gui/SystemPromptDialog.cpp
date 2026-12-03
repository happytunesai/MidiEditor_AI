#include "SystemPromptDialog.h"
#include "../ai/EditorContext.h"
#include "../AppPaths.h"

#include <QTabWidget>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFont>
#include <QFileDialog>
#include <QMessageBox>
#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

SystemPromptDialog::SystemPromptDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("System Prompt Editor"));
    resize(800, 600);

    auto *mainLayout = new QVBoxLayout(this);

    // Tab widget with 4 prompt editors
    _tabs = new QTabWidget(this);

    QFont monoFont("Consolas", 10);
    monoFont.setStyleHint(QFont::Monospace);

    _simpleEdit = new QPlainTextEdit(this);
    _simpleEdit->setFont(monoFont);
    _tabs->addTab(_simpleEdit, tr("Simple"));

    _agentEdit = new QPlainTextEdit(this);
    _agentEdit->setFont(monoFont);
    _tabs->addTab(_agentEdit, tr("Agent"));

    _ffxivEdit = new QPlainTextEdit(this);
    _ffxivEdit->setFont(monoFont);
    _tabs->addTab(_ffxivEdit, "FFXIV");

    _ffxivCompactEdit = new QPlainTextEdit(this);
    _ffxivCompactEdit->setFont(monoFont);
    _tabs->addTab(_ffxivCompactEdit, tr("FFXIV Compact"));

    mainLayout->addWidget(_tabs);

    // Middle button row
    auto *midRow = new QHBoxLayout();
    auto *loadDefaultBtn = new QPushButton(tr("Load Default"), this);
    loadDefaultBtn->setToolTip(tr("Restore the hardcoded default for the current tab"));
    connect(loadDefaultBtn, &QPushButton::clicked, this, &SystemPromptDialog::onLoadDefault);
    midRow->addWidget(loadDefaultBtn);

    auto *exportBtn = new QPushButton(tr("Export to JSON"), this);
    exportBtn->setToolTip(tr("Save all prompts to a JSON file"));
    connect(exportBtn, &QPushButton::clicked, this, &SystemPromptDialog::onExportJson);
    midRow->addWidget(exportBtn);

    auto *importBtn = new QPushButton(tr("Import from JSON"), this);
    importBtn->setToolTip(tr("Load prompts from a JSON file"));
    connect(importBtn, &QPushButton::clicked, this, &SystemPromptDialog::onImportJson);
    midRow->addWidget(importBtn);

    midRow->addStretch();
    mainLayout->addLayout(midRow);

    // Info label
    _statusLabel = new QLabel(this);
    _statusLabel->setWordWrap(true);
    if (EditorContext::hasCustomPrompts()) {
        _statusLabel->setText(QString::fromUtf8("\u2139 ")
                              + tr("Custom prompts active from: %1").arg(EditorContext::customPromptsPath()));
    } else {
        _statusLabel->setText(QString::fromUtf8("\u2139 ")
                              + tr("Using hardcoded default prompts. "
                                   "Edit and save to create a custom system_prompts.json."));
    }
    mainLayout->addWidget(_statusLabel);

    // Bottom button row
    auto *bottomRow = new QHBoxLayout();
    auto *resetAllBtn = new QPushButton(tr("Reset All to Defaults"), this);
    resetAllBtn->setToolTip(tr("Restore all prompts to hardcoded defaults and delete the JSON file"));
    connect(resetAllBtn, &QPushButton::clicked, this, &SystemPromptDialog::onResetAll);
    bottomRow->addWidget(resetAllBtn);

    bottomRow->addStretch();

    auto *cancelBtn = new QPushButton(tr("Cancel"), this);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    bottomRow->addWidget(cancelBtn);

    auto *saveBtn = new QPushButton(tr("Save"), this);
    saveBtn->setDefault(true);
    connect(saveBtn, &QPushButton::clicked, this, &SystemPromptDialog::onSave);
    bottomRow->addWidget(saveBtn);

    mainLayout->addLayout(bottomRow);

    loadCurrentPrompts();
}

void SystemPromptDialog::loadCurrentPrompts()
{
    _simpleEdit->setPlainText(EditorContext::systemPrompt());
    _agentEdit->setPlainText(EditorContext::agentSystemPrompt());
    _ffxivEdit->setPlainText(EditorContext::ffxivContext());
    _ffxivCompactEdit->setPlainText(EditorContext::ffxivContextCompact());
}

QString SystemPromptDialog::promptsFilePath() const
{
    return AppPaths::dataFilePath(QStringLiteral("system_prompts.json"));
}

void SystemPromptDialog::onLoadDefault()
{
    int idx = _tabs->currentIndex();
    switch (idx) {
    case 0: _simpleEdit->setPlainText(EditorContext::defaultPrompt("simple")); break;
    case 1: _agentEdit->setPlainText(EditorContext::defaultPrompt("agent")); break;
    case 2: _ffxivEdit->setPlainText(EditorContext::defaultPrompt("ffxiv")); break;
    case 3: _ffxivCompactEdit->setPlainText(EditorContext::defaultPrompt("ffxiv_compact")); break;
    }
}

void SystemPromptDialog::onResetAll()
{
    auto result = QMessageBox::question(this, tr("Reset to Defaults"),
        tr("This will restore all prompts to hardcoded defaults and delete the custom JSON file.\n\nContinue?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (result != QMessageBox::Yes)
        return;

    EditorContext::resetToDefaults();

    // Delete the JSON file
    QString path = promptsFilePath();
    if (QFile::exists(path))
        QFile::remove(path);

    loadCurrentPrompts();
    _statusLabel->setText(QString::fromUtf8("\u2139 ") + tr("Reset to defaults. Custom prompts file removed."));
}

void SystemPromptDialog::onExportJson()
{
    QString path = QFileDialog::getSaveFileName(this, tr("Export System Prompts"),
        promptsFilePath(), tr("JSON Files (*.json)"));
    if (path.isEmpty())
        return;

    // Temporarily apply editor content so savePromptsToJson captures it
    // Save & restore approach not needed — we write directly
    QJsonObject prompts;
    prompts[QStringLiteral("simple")] = _simpleEdit->toPlainText();
    prompts[QStringLiteral("agent")] = _agentEdit->toPlainText();
    prompts[QStringLiteral("ffxiv")] = _ffxivEdit->toPlainText();
    prompts[QStringLiteral("ffxiv_compact")] = _ffxivCompactEdit->toPlainText();

    QJsonObject root;
    root[QStringLiteral("version")] = 1;
    root[QStringLiteral("prompts")] = prompts;

    QJsonDocument doc(root);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Export Failed"),
            tr("Could not write to:\n%1").arg(path));
        return;
    }
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    _statusLabel->setText(QString::fromUtf8("\u2705 ") + tr("Exported to: %1").arg(path));
}

void SystemPromptDialog::onImportJson()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Import System Prompts"),
        AppPaths::dataDir(), tr("JSON Files (*.json)"));
    if (path.isEmpty())
        return;

    if (EditorContext::loadCustomPrompts(path)) {
        loadCurrentPrompts();
        _statusLabel->setText(QString::fromUtf8("\u2705 ") + tr("Imported from: %1").arg(path));
    } else {
        QMessageBox::warning(this, tr("Import Failed"),
            tr("Could not load the JSON file. Make sure it has:\n"
               "- Valid JSON syntax\n"
               "- \"version\": 1\n"
               "- \"prompts\" object with prompt keys"));
    }
}

void SystemPromptDialog::onSave()
{
    // Validate: all prompts must be non-empty
    if (_simpleEdit->toPlainText().trimmed().isEmpty() ||
        _agentEdit->toPlainText().trimmed().isEmpty() ||
        _ffxivEdit->toPlainText().trimmed().isEmpty() ||
        _ffxivCompactEdit->toPlainText().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Validation Error"),
            //: 'Load Default' is the button of this dialog
            tr("All prompts must be non-empty. Use 'Load Default' to restore a default prompt."));
        return;
    }

    QString path = promptsFilePath();

    QJsonObject prompts;
    prompts[QStringLiteral("simple")] = _simpleEdit->toPlainText();
    prompts[QStringLiteral("agent")] = _agentEdit->toPlainText();
    prompts[QStringLiteral("ffxiv")] = _ffxivEdit->toPlainText();
    prompts[QStringLiteral("ffxiv_compact")] = _ffxivCompactEdit->toPlainText();

    QJsonObject root;
    root[QStringLiteral("version")] = 1;
    root[QStringLiteral("prompts")] = prompts;

    QJsonDocument doc(root);

    // Write to a temporary file first and only rotate the backup once the new
    // content is safely on disk - moving the old file to .bak up front meant a
    // failed write left no prompts file at all. (The .bak is this file's own
    // rollback copy; the updater's start-up cleanup only removes backups it
    // created itself.)
    const QString tmpPath = path + QStringLiteral(".tmp");
    QFile::remove(tmpPath);
    const QByteArray json = doc.toJson(QJsonDocument::Indented);
    QFile tmpFile(tmpPath);
    if (!tmpFile.open(QIODevice::WriteOnly | QIODevice::Text) ||
        tmpFile.write(json) != json.size() || !tmpFile.flush()) {
        tmpFile.close();
        QFile::remove(tmpPath);
        QMessageBox::warning(this, tr("Save Failed"),
            tr("Could not write to:\n%1\n\nCheck file permissions.").arg(path));
        return;
    }
    tmpFile.close();

    // Rotate: current file -> .bak, temp -> live. If the final rename fails,
    // the backup is put back so the existing customisation is never lost.
    const QString bakPath = path + QStringLiteral(".bak");
    bool haveBackup = false;
    if (QFile::exists(path)) {
        QFile::remove(bakPath);
        haveBackup = QFile::rename(path, bakPath);
        if (!haveBackup && !QFile::remove(path)) {
            QFile::remove(tmpPath);
            QMessageBox::warning(this, tr("Save Failed"),
                tr("Could not write to:\n%1\n\nCheck file permissions.").arg(path));
            return;
        }
    }
    if (!QFile::rename(tmpPath, path)) {
        if (haveBackup) QFile::rename(bakPath, path);
        QFile::remove(tmpPath);
        QMessageBox::warning(this, tr("Save Failed"),
            tr("Could not write to:\n%1\n\nCheck file permissions.").arg(path));
        return;
    }

    // Reload the saved prompts so they take effect immediately
    EditorContext::loadCustomPrompts(path);

    accept();
}
