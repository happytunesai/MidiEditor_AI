#include "PromptProfileStore.h"

#include "../AppPaths.h"

#include <QSettings>
#include <QStringList>
#include <QUuid>

namespace {
constexpr const char *kRoot          = "AI/prompt_profiles/";
constexpr const char *kOrderKey      = "AI/prompt_profiles/order";
constexpr const char *kBuiltinSeeded = "AI/prompt_profiles/builtins_seeded";
constexpr const char *kBuiltinVersion = "AI/prompt_profiles/builtins_version";
constexpr const char *kCurrentBuiltinVersion = "2026-12-05.ffxiv-octet-v4";
constexpr const char *kBuiltinIdGpt55 = "builtin.gpt55_decisive";
constexpr const char *kBuiltinIdFfxivOctet = "builtin.ffxiv_octet";
constexpr const char *kChosenTaskKey = "AI/task_profile";

// Phase 45 / PORTABLE-SPLIT-001: through AppPaths (the old function-static
// hard-wired the registry, so portable installs forked profiles per machine).
// Callers hold the unique_ptr for their statement's lifetime.
std::unique_ptr<QSettings> settings()
{
    return AppPaths::settings();
}

QString gpt55DecisiveBody()
{
    return QStringLiteral(
    "## GPT-5.5 MIDI TOOL MODE\n"
    "Goal: complete the user's MIDI edit in the fewest useful tool loops.\n"
    "Success criteria:\n"
    "- For melody/composition requests, the first write tool call contains\n"
    "  a program_change at tick 0 (unless drums) and at least one note.\n"
    "- Use this exact note shape: {\"type\":\"note\",\"tick\":0,\"note\":60,\n"
    "  \"velocity\":80,\"duration\":192,\"channel\":null}. Use channel:null\n"
    "  unless you intentionally need a per-note channel override.\n"
    "- Do not use pitch_bend as a placeholder. Use pitch_bend only when\n"
    "  the user explicitly asks for bends, vibrato, or pitch automation.\n"
    "- NEVER call insert_events or replace_events with an `events` array\n"
    "  that contains only pitch_bend items. Such calls are auto-rejected.\n"
    "  If a track already contains a stray pitch_bend you do not need,\n"
    "  simply omit it from your replace_events array \u2014 do NOT copy it\n"
    "  into the new events list as a placeholder.\n"
    "- After a successful write tool result, stop if the requested music now\n"
    "  exists. Do not repeat the same write call or re-create applied data.\n"
    "- If you accidentally wrote only pitch_bend for a melody request, fix it\n"
    "  once with replace_events containing program_change + notes, then stop\n"
    "  after that tool succeeds.\n");
}

PromptProfile makeGpt55Decisive()
{
    PromptProfile p;
    p.id = QString::fromLatin1(kBuiltinIdGpt55);
    p.name = QStringLiteral("GPT-5.5 Decisive");
    p.system = gpt55DecisiveBody();
    p.appendToDefault = true;
    p.builtin = true;
    p.enabled = true;
    // Explicitly OFF: gpt-5.5* already loses the pitch_bend branch through
    // AgentToolPolicy::buildPolicyFor() for composition/edit tasks. Setting
    // it here too would strip the branch for analysis/repair tasks as well,
    // i.e. change what this built-in means.
    p.disallowPitchBend = false;
    p.models = QStringList{
        QStringLiteral("openai:gpt-5.5*"),
        QStringLiteral("openrouter:openai/gpt-5.5*"),
    };
    return p;
}

// The example task. It names no rule of its own: the FFXIV guide holds them
// (EditorContext::ffxivContext, for MCP clients midi://ffxiv-guide).
PromptProfile makeFfxivOctet()
{
    PromptProfile p;
    p.id = QString::fromLatin1(kBuiltinIdFfxivOctet);
    p.name = QStringLiteral("FFXIV Octet");
    p.system = QStringLiteral(R"TASK(Arrange the open piece for a Final Fantasy XIV bard ensemble (up to 8 players).

STEP 1 - LOOK, THEN PROPOSE (before any change)
Inspect the piece first: list_documents, get_editor_state and get_document_overview for
tracks, length, tempo and meter changes. To learn which track carries the melody, vocals,
solos, bass and drums, read short excerpts with query_events (a few bars per track, never
a whole track at once - long results push the request out of view). MCP clients read
midi://ffxiv-guide too.
Then send ONE short proposal in the user's language and stop:
- What you found: length, tempo, sections, where melody, vocals or solos are.
- The version: faithful to the original, or the style the user asked for (see STYLE).
- A table: player - FFXIV instrument - which original voices it takes over.
- Where you work: in a new tab with a copy of the piece (the default), or in a tab the
  user named. The original tab stays open and is never edited.
- At most three multiple-choice questions, only where a real choice exists: numbered,
  with lettered options, your recommendation first and marked, for example
  "2) Drums: A) Bass Drum + Snare (recommended)  B) with Cymbal  C) none".
Close with: reply "ok" to start, answer like "1B 2A", or say what to change.
Skip the proposal only when the request already settles everything or says to start at
once; then state the plan in one line and start.
After the user's answer, work through to the end without asking again, unless something
blocks the work. First make the working tab: clone_document copies the piece into a new
tab, then switch_document to its index (MCP clients bind to it with get_editor_state).
Every change goes there; never use save_document_as on the original tab.

STYLE
- Faithful (the default): keep main melody, counter-melodies, solos, bass, groove and
  transitions. A guitar solo goes to an electric guitar when the arrangement has one.
- A style the user names (for example "make it a Viking metal version"): keep melody and
  harmony recognizable; change instruments, groove, drum pattern, guitar colours and
  register to fit the style. Change the tempo only when the proposal said so.

ARRANGING
- Keep every player busy: fill longer gaps with fitting original voices from the same
  section. Keep deliberate rests and quiet passages.
- Play doubled themes in another octave where possible; accompaniment mostly lower. Move
  whole phrases, not single notes.
- A vocal line on Oboe preferably below C5; Viola rather than Oboe for accordion-like
  parts; Trombone not too dull in the bass.
- Guitar colours by section: Clean, Overdriven, PowerChords. Muted only for short
  strokes, Special/Harmonics sparingly.
- Drums: Bass Drum and Snare unless the user wants more (convert_drums_ffxiv for a GM
  drum track). Keep the original rhythm; Cymbal and transferred hi-hats only on purpose.
- Chordal parts: split_chords_to_tracks, then keep the voices that matter.

TECHNICAL RULES
- At most 8 player tracks, valid FFXIV instrument names (follow the FFXIV guide), notes
  48-84 (C3-C6).
- One voice per track; the Lute may play deliberate two-note chords as the guide allows.
- No sustain longer than two bars: re-strike longer notes where it makes sense. No pitch
  bends. Keep tempo and time signature changes. Keep the original ticks (no quantizing).
- One shared channel per guitar variant: run setup_channel_pattern after setting up the
  tracks and again whenever guitar switches change.
- When you replace a range, keep the non-note events it needs.

CHECK AND REPORT
- Run validate_ffxiv and analyze_voice_load (judge by the raw values and the note rate
  per player). Repair with delete_ffxiv_collisions, or auto_fit_voice_load after the
  user agreed, and check again. Judge intended Lute two-note chords separately.
- Compare with the original tab (get_document_overview reads it without switching):
  melody and important voices present, range, overlaps, guitar switches.
- Save the working tab as its own file with save_document_as (a name such as
  "<title> FFXIV"), then check the written file: open_document with the returned path
  gives its index, get_document_overview reads it.
- Report briefly: who plays what, what was left out or simplified, the checks, and where
  it is saved. Never claim you listened to the result.
)TASK");
    p.builtin = true;
    p.task = true;
    p.taskFfxivMode = true;
    return p;
}
} // namespace

PromptProfileNotifier *PromptProfileNotifier::instance()
{
    static PromptProfileNotifier notifier;
    return &notifier;
}

PromptProfileStore::PromptProfileStore(QObject *parent)
    : QObject(parent)
{
    ensureBuiltinsSeeded(/*force=*/false);
}

QString PromptProfileStore::newId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

QString PromptProfileStore::idKey(const QString &id, const QString &leaf)
{
    return QString::fromLatin1(kRoot) + id + QLatin1Char('/') + leaf;
}

QStringList PromptProfileStore::persistedOrder() const
{
    return settings()->value(QString::fromLatin1(kOrderKey)).toStringList();
}

void PromptProfileStore::persistOrder(const QStringList &ids) const
{
    if (ids.isEmpty())
        settings()->remove(QString::fromLatin1(kOrderKey));
    else
        settings()->setValue(QString::fromLatin1(kOrderKey), ids);
}

bool PromptProfileStore::patternMatches(const QString &pattern,
                                        const QString &providerColonModel)
{
    if (pattern.isEmpty() || providerColonModel.isEmpty())
        return false;
    const Qt::CaseSensitivity cs = Qt::CaseInsensitive;
    if (pattern.endsWith(QLatin1Char('*'))) {
        QStringView prefix(pattern.constData(), pattern.size() - 1);
        return QStringView(providerColonModel).startsWith(prefix, cs);
    }
    return providerColonModel.compare(pattern, cs) == 0;
}

PromptProfile PromptProfileStore::loadProfile(const QString &id) const
{
    PromptProfile p;
    p.id = id;
    p.name = settings()->value(idKey(id, QStringLiteral("name"))).toString();
    p.system = settings()->value(idKey(id, QStringLiteral("system"))).toString();
    p.appendToDefault =
        settings()->value(idKey(id, QStringLiteral("append_to_default")), true).toBool();
    p.builtin =
        settings()->value(idKey(id, QStringLiteral("builtin")), false).toBool();
    p.enabled =
        settings()->value(idKey(id, QStringLiteral("enabled")), true).toBool();
    p.disallowPitchBend =
        settings()->value(idKey(id, QStringLiteral("disallowPitchBend")), false).toBool();
    p.models =
        settings()->value(idKey(id, QStringLiteral("models"))).toStringList();
    p.task = settings()->value(idKey(id, QStringLiteral("task")), false).toBool();
    p.taskFfxivMode =
        settings()->value(idKey(id, QStringLiteral("task_ffxiv_mode")), false).toBool();
    return p;
}

void PromptProfileStore::saveProfile(const PromptProfile &p) const
{
    settings()->setValue(idKey(p.id, QStringLiteral("name")), p.name);
    settings()->setValue(idKey(p.id, QStringLiteral("system")), p.system);
    settings()->setValue(idKey(p.id, QStringLiteral("append_to_default")),
                          p.appendToDefault);
    settings()->setValue(idKey(p.id, QStringLiteral("builtin")), p.builtin);
    settings()->setValue(idKey(p.id, QStringLiteral("enabled")), p.enabled);
    settings()->setValue(idKey(p.id, QStringLiteral("disallowPitchBend")),
                          p.disallowPitchBend);
    settings()->setValue(idKey(p.id, QStringLiteral("models")), p.models);
    settings()->setValue(idKey(p.id, QStringLiteral("task")), p.task);
    settings()->setValue(idKey(p.id, QStringLiteral("task_ffxiv_mode")), p.taskFfxivMode);
}

void PromptProfileStore::ensureBuiltinsSeeded(bool force)
{
    auto s = settings();
    const bool seeded = s->value(QString::fromLatin1(kBuiltinSeeded), false).toBool();
    const QString version = s->value(QString::fromLatin1(kBuiltinVersion)).toString();
    if (!force && seeded && version == QString::fromLatin1(kCurrentBuiltinVersion))
        return;

    QStringList order = persistedOrder();
    int position = 0;
    const QList<PromptProfile> builtins{makeGpt55Decisive(), makeFfxivOctet()};
    for (PromptProfile p : builtins) {
        // Preserve user's enabled state if the built-in already exists.
        p.enabled = s->value(idKey(p.id, QStringLiteral("enabled")), true).toBool();
        saveProfile(p);

        if (!order.contains(p.id))
            order.insert(position, p.id);
        position = int(order.indexOf(p.id)) + 1;
    }
    persistOrder(order);

    s->setValue(QString::fromLatin1(kBuiltinSeeded), true);
    s->setValue(QString::fromLatin1(kBuiltinVersion), QString::fromLatin1(kCurrentBuiltinVersion));
}

QList<PromptProfile> PromptProfileStore::profiles() const
{
    QStringList order = persistedOrder();

    // Discover any ids that have at least a name key but aren't in order
    // (e.g. legacy / hand-written entries). Walk the prefix keys.
    auto s = settings();
    s->beginGroup(QStringLiteral("AI/prompt_profiles"));
    const QStringList groups = s->childGroups();
    s->endGroup();
    for (const QString &id : groups) {
        if (!order.contains(id))
            order.append(id);
    }

    QList<PromptProfile> out;
    for (const QString &id : order) {
        PromptProfile p = loadProfile(id);
        if (p.id.isEmpty() || (p.name.isEmpty() && p.system.isEmpty()))
            continue;
        out.append(p);
    }
    return out;
}

PromptProfile PromptProfileStore::resolveForModel(const QString &provider,
                                                  const QString &model) const
{
    if (provider.isEmpty() || model.isEmpty())
        return PromptProfile{};
    const QList<PromptProfile> all = profiles();
    auto firstMatch = [&all](const QString &key) -> PromptProfile {
        for (const PromptProfile &p : all) {
            if (!p.enabled || p.task)
                continue;
            for (const QString &pat : p.models) {
                if (patternMatches(pat, key))
                    return p;
            }
        }
        return PromptProfile{};
    };
    const PromptProfile direct = firstMatch(provider + QLatin1Char(':') + model);
    if (!direct.id.isEmpty())
        return direct;
    // The ChatGPT plan runs OpenAI's own models: a profile bound to
    // "openai:<model>" (the built-in "GPT-5.5 Decisive") applies to the same
    // model on the plan, unless a profile names "chatgpt:" itself (above).
    if (provider == QStringLiteral("chatgpt"))
        return firstMatch(QStringLiteral("openai:") + model);
    return PromptProfile{};
}

QString PromptProfileStore::resolvePromptForModel(const QString &provider,
                                                  const QString &model,
                                                  const QString &defaultPrompt,
                                                  const QString &userCustom) const
{
    const PromptProfile p = resolveForModel(provider, model);
    if (!p.id.isEmpty()) {
        if (p.appendToDefault) {
            // Prefer the user's customised "default" if they wrote one,
            // since that's what the editor would otherwise feed in.
            const QString base = !userCustom.trimmed().isEmpty()
                                     ? userCustom
                                     : defaultPrompt;
            return base + QStringLiteral("\n\n") + p.system;
        }
        return p.system;
    }
    if (!userCustom.trimmed().isEmpty())
        return userCustom;
    return defaultPrompt;
}

QList<PromptProfile> PromptProfileStore::tasks() const
{
    QList<PromptProfile> out;
    const QList<PromptProfile> all = profiles();
    for (const PromptProfile &p : all) {
        if (p.task && p.enabled)
            out.append(p);
    }
    return out;
}

PromptProfile PromptProfileStore::chosenTask() const
{
    const QString id = settings()->value(QString::fromLatin1(kChosenTaskKey)).toString();
    if (id.isEmpty())
        return PromptProfile{};
    const PromptProfile p = loadProfile(id);
    return p.task && p.enabled ? p : PromptProfile{};
}

void PromptProfileStore::setChosenTask(const QString &id)
{
    const PromptProfile p = id.isEmpty() ? PromptProfile{} : loadProfile(id);
    const bool usable = p.task && p.enabled;
    if (usable)
        settings()->setValue(QString::fromLatin1(kChosenTaskKey), id);
    else
        settings()->remove(QString::fromLatin1(kChosenTaskKey));
    emit PromptProfileNotifier::instance()->taskChosen(usable ? id : QString());
}

// A task that was deleted, disabled or bound to models is no longer chosen:
// were the id kept, enabling it again later would bring its instructions back
// without anybody choosing them.
void PromptProfileStore::forgetChoiceOf(const QString &id)
{
    if (settings()->value(QString::fromLatin1(kChosenTaskKey)).toString() == id)
        setChosenTask(QString());
}

void PromptProfileStore::upsert(const PromptProfile &p)
{
    if (p.id.isEmpty())
        return;

    PromptProfile toWrite = p;
    PromptProfile existing = loadProfile(p.id);
    if (existing.builtin) {
        // Built-ins are read-only except for the enabled flag and binding
        // edits the user explicitly opts into via Duplicate. Keep body and
        // builtin marker intact.
        toWrite.builtin = true;
        toWrite.name = existing.name;
        toWrite.system = existing.system;
        toWrite.appendToDefault = existing.appendToDefault;
        toWrite.disallowPitchBend = existing.disallowPitchBend;
        toWrite.models = existing.models;
        toWrite.task = existing.task;
        toWrite.taskFfxivMode = existing.taskFfxivMode;
    }
    saveProfile(toWrite);
    if (!toWrite.task || !toWrite.enabled)
        forgetChoiceOf(toWrite.id);

    QStringList order = persistedOrder();
    if (!order.contains(p.id)) {
        order.append(p.id);
        persistOrder(order);
    }
}

bool PromptProfileStore::remove(const QString &id)
{
    if (id.isEmpty())
        return false;
    PromptProfile existing = loadProfile(id);
    if (existing.builtin)
        return false;

    auto s = settings();
    s->beginGroup(QString::fromLatin1(kRoot) + id);
    s->remove(QString());
    s->endGroup();

    QStringList order = persistedOrder();
    order.removeAll(id);
    persistOrder(order);
    forgetChoiceOf(id);
    return true;
}

void PromptProfileStore::setOrder(const QStringList &orderedIds)
{
    QStringList valid;
    auto s = settings();
    s->beginGroup(QStringLiteral("AI/prompt_profiles"));
    const QStringList groups = s->childGroups();
    s->endGroup();
    for (const QString &id : orderedIds) {
        if (groups.contains(id))
            valid.append(id);
    }
    persistOrder(valid);
}
