# Changelog - MidiEditor AI

All notable changes to MidiEditor AI are documented here.
Releases: https://github.com/happytunesai/MidiEditor_AI/releases

---

## [3.1.0] - 2026-12-12 - Interface Languages, Hugging Face & Tasks

### Summary
* **[Interface languages](https://midieditor-ai.de/themes.html#language)** - menus, dialogs and messages in German, Spanish, French or Simplified Chinese: *Settings > Appearance > Languages...* downloads the language you choose, and the editor uses it after a restart. English stays built in, and a text that has no translation yet is shown in English.
* **The website and the manual in German, Spanish and French** - a language list in the navigation of midieditor-ai.de shows every page in one of the three languages. They are machine translations; the English page stays the reference.
* **[Hugging Face as a MidiPilot provider](https://midieditor-ai.de/midipilot-settings.html#huggingface)** - one Hugging Face access token gives MidiPilot many open models, such as the Qwen, DeepSeek and GLM families and gpt-oss. The model list tells the editor which models can call tools and work in Agent mode, and the same token can go with the MIDI models' runs on Spaces.
* **[Tasks](https://midieditor-ai.de/midipilot-settings.html#tasks)** - write once how a recurring job is done, choose that text as the task, and from then on a short request is enough ("do this song"). A task can ask you questions before it starts, and connected MCP clients work by the same task.
* **[FFXIV Octet](https://midieditor-ai.de/midipilot-settings.html#tasks)** - a built-in task that arranges the open piece for a bard ensemble of up to eight players: it looks at the piece, proposes players and instruments for your confirmation, arranges in a copy tab, checks the result and saves it as its own file.
* **[Copy tabs for the AI](https://midieditor-ai.de/midipilot-tools.html#files)** - with the new tool `clone_document`, MidiPilot's Agent mode and MCP clients duplicate a document into a new tab like the *Clone* button and work on the copy; the original tab stays open and unchanged.
* **Fixes for Transcribe, MidiPilot and live sessions** - Transcribe no longer ends every job with "No transcription model is installed" when models are there but none was chosen yet; MidiPilot keeps chat messages that contain the word "Thinking"; stopping an Agent run is no longer shown as an error; and *Pass the hat to...* reaches the right peer when two peers have the same name.

<details>
<summary>Full Changelog - Interface Languages, Hugging Face & Tasks</summary>

### New Features
* **[Interface languages](https://midieditor-ai.de/themes.html#language)** - *Language*, at the top of *Settings > Appearance*, sets the language of the editor's menus, dialogs and messages. The list holds English and every language installed on this computer, each by its own name; a change applies after a restart, which the editor offers (*Restart now* asks about unsaved documents and opens your tabs again).
  * **[Downloading a language](https://midieditor-ai.de/themes.html#language-download)** - *Languages...* lists the languages offered for this version of the editor with how complete each one is, its download size and its status (available, installed, update available, installed by hand). *Download* or *Update* fetches the selected language, checks each file against the size and checksum the list names and only then puts it into place; an update replaces all files of a language or none. *Remove* deletes a language, *Open folder* shows where they are.
  * **The languages of this release** - German, Spanish and French are complete; Simplified Chinese, contributed through a pull request, has 3,453 of the 4,798 texts. Spanish and French are machine translations that no native speaker has read yet - the download list says so behind their names.
  * **What stays English** - the log, and everything the AI reads or that is written into a file: MidiPilot's instructions, its tool results and the manual it looks things up in, track and document names (the title of a new Song Plan tab follows the interface language), and what the peers of a live session and MCP clients receive. An interface language changes only what is displayed.
  * **[The languages folder](https://midieditor-ai.de/themes.html#language-folder)** - languages live in the `languages` folder next to `MidiEditorAI.exe`, in portable mode as well. A language file put there by hand is listed too; one that is damaged and cannot be loaded is marked *(cannot be loaded)*, and choosing it says how to download it again.
  * **Translating the editor** - a language is one `.ts` file, sent as a pull request. [translations/README.md](https://github.com/happytunesai/MidiEditor_AI/blob/main/translations/README.md) describes how to start one, the rules a translation keeps and how to try it locally; each release page offers `midieditor_en.ts` (that release's texts) and `check_translations.py` to check a file.
* **The website and the manual in German, Spanish and French** - a language list in the navigation of midieditor-ai.de switches the website and the manual to German, Spanish or French and leads to the same page in the other language.
  * **Machine translations** - the English page is the reference; every translated page says so at its top and links to it. A sentence that has no translation yet is shown in English.
  * **What stays English there** - the changelog, the screenshots, and everything written the way the program spells it: file names, settings, commands and tool names.
  * **Translating or correcting a page** - the texts of a page are one file per language, sent as a pull request. [manual_i18n/README.md](https://github.com/happytunesai/MidiEditor_AI/blob/main/manual_i18n/README.md) describes the files, the rules a translation keeps and how to look at the result locally. Simplified Chinese is prepared there and has no translations yet.
* **[Hugging Face provider](https://midieditor-ai.de/midipilot-settings.html#huggingface)** - *Hugging Face* is an entry of its own in the Provider list of *Settings > MidiPilot AI* and of the MidiPilot footer, with an access token that has the permission *Make calls to Inference Providers*. The requests run at Hugging Face's inference partners, and the account's free monthly credits pay for them first.
  * **The model list** is loaded the first time you choose the provider. It holds the text models and tells the editor which ones can call tools (Agent mode needs them), how much text each one can read and which thinking levels it has. A model the list reports without tool calling is refused for Agent mode with that reason.
  * **Choosing the partner** - a suffix on the model name (`:fastest`, or the name of a partner) influences which inference partner answers.
  * **Clear errors** - when the credits are used up or the token lacks the permission, MidiPilot says so in the chat, together with the page where you can change it.
  * **The token for the MIDI models** - *Use the token of* on the Settings page [MIDI Models](https://midieditor-ai.de/midipilot-settings.html#midi-models) offers the Hugging Face provider's token next to those of the provider profiles. A token entered on the MidiPilot AI page is sent to a Space only after you choose it there.
  * Saved *Custom* profiles that point at Hugging Face keep working as they are.
* **[Tasks](https://midieditor-ai.de/midipilot-settings.html#tasks)** - a prompt profile can be a task: the instructions for a job that comes up again and again, for example how you want a song arranged for your band.
  * **Writing a task** - *Prompt Profiles...* > *Add*, set *Applies* to *When I choose it as the task*, and write the instructions as the prompt text. Profiles that belong to models work as before (*For the chosen models*).
  * **Choosing it** - in the task list next to the mode selector of the MidiPilot panel, or under *Settings > MidiPilot AI > Task*. It is one choice for the whole editor and applies from your next message; *None* works without a task.
  * **Letting the AI ask first** - the text can tell the AI to ask you something before it starts, such as which instruments or how many players. MidiPilot then answers with the questions only, and your reply continues the job.
  * **FFXIV mode** - with *Turn on FFXIV mode when this task is chosen* ticked, choosing the task also turns FFXIV mode on.
  * **Everywhere** - a task is added on top of the mode's prompt in Simple, Agent and Creator mode; in Simple and Agent mode it also comes on top of the model's own profile.
  * **[For MCP clients](https://midieditor-ai.de/mcp-server.html#tasks)** - the server's answer to `initialize` names the chosen task, the new tool `get_task_instructions` returns its text, and `get_editor_state` and the resource `midi://state` name it too, so a client that was connected before you chose it finds out. This works without an AI provider set up in the editor.
* **[FFXIV Octet](https://midieditor-ai.de/midipilot-settings.html#tasks)** - a built-in task for a bard ensemble of up to eight players. It first looks at the piece and proposes a version: what it found, which player takes which voices on which instrument, and up to three multiple-choice questions where a real choice exists. Reply *ok*, answer like *1B 2A*, or say what to change - then it arranges in a new tab with a copy of the piece, checks playability, voice load and the saved file, and reports. A request can also name a style ("make it a Viking metal version"): melody and harmony stay recognizable, instruments, groove and drums follow the style. The task is read-only; *Duplicate* gives you a copy to change.
* **[`clone_document`](https://midieditor-ai.de/midipilot-tools.html#files)** - a tool for MidiPilot's Agent mode and MCP clients that duplicates a document into a new tab, like the *Clone* button: an untitled copy titled like the original plus "(copy)". The original stays open and is not changed; the copy is saved later under a name of its own.

### Changed
* **Numbers, sizes and dates** follow the chosen interface language.
* **The lists next to the lane editor** (what the lane shows, the controller, the channel) use the full width of their column and show their whole text as a tooltip.
* **MCP tool list** - an MCP client sees 35 tools by default (the 33 core tools, `switch_document` and `get_task_instructions`), 41 with FFXIV mode on.

### Bug Fixes
* **[Transcribe had no model selected when none was saved](https://midieditor-ai.de/transcribe.html#setup) (MODEL-SEL-001)** - with models installed and no choice saved yet, the model list stayed empty and every job ended with "No transcription model is installed". The first installed model is now selected.
* **The first click on the Transcribe tab held the editor up for about a second** - the tab loaded the audio decoders when it was first shown, only to name the readable formats in the tool tip of its file field. The tab now opens without that wait; the formats are looked up when the tool tip is first asked for.
* **MidiPilot removed a chat message that contained the word "Thinking"** - in Simple mode the newest message was taken for the thinking indicator when its text contained that word, and disappeared with the next answer. Messages stay; every answer gets its own thoughts label, and its spinner stops when the answer is there.
* **Stopping an Agent run was shown as an error** - after *Stop* the panel showed a red *Error* status and an "Agent error" line. A stopped run now ends with *Ready*.
* **MidiPilot looked busy while nothing was running** - a hint in the status bar, such as *Not configured* without an API key, was replaced after a moment by the rotating "working" phrases and the moving dots. Hints now stay as they are; the animation runs only while a request or an Agent run is in progress.
* **Show mode: *Pass the hat to...* with two peers of the same name** - the hat always went to the first of them. The list now tells them apart, and the hat goes to the one you pick.
* **Building from source without the FluidSynth SDK failed** - the MusicXML export action and the audio export slots were declared on the wrong side of the FluidSynth switch. Such a build compiles and links again.
* **The website on a phone** - on a narrow screen the top of a page, with its first heading, lay under the fixed navigation, and the open menu could be taller than the screen without scrolling, which left its last entries out of reach. A page now starts below the navigation, and the menu scrolls.
* **Manual corrections** - menu paths and names that did not match the program: the result texts of the connection test in the collaboration pages, posting a pull request to Discord (the button *Post to Discord* in the Create-PR dialog), the paths to *Customize Toolbar* and to *FFXIV SoundFont Mode*, the button name *Fix X|V Channels*, the tab name *Collaboration*, the menu entry *Show FFXIV Voice Lane*, and the [setting of the FFXIV Voice Limiter](https://midieditor-ai.de/ffxiv-voice-limiter.html#settings), which is one list with *Auto*, *Always On* and *Always Off*.

### Files Modified
* `src/AppLanguage.h/.cpp`, `src/LanguageManifest.h/.cpp`, `src/gui/LanguagesDialog.h/.cpp` (new), `src/gui/AppearanceSettingsWidget.cpp`, `src/main.cpp` - the language loaded at start, the list of a release's languages, the Languages window with download, update and remove, the Language setting
* `src/UiText.h/.cpp`, `src/UiTextJoin.h`, `src/ai/AiError.h` (new) - a message with an English and a displayed rendering, errors classed by kind
* `src/midi/GmNames.h/.cpp`, `src/midi/TrackNames.h`, `src/tool/ToolNames.h/.cpp`, `src/protocol/UndoNames.h`, `src/protocol/ProtocolOrigin.h`, `src/gui/TrackChoice.h`, `src/gui/ExportFormatSetting.h`, `src/collab/LiveRejection.h/.cpp`, `src/collab/WanTestFailure.h/.cpp` (new) - the names and codes that stay English in files, for the AI and between peers
* `src/gui/`, `src/generator/`, `src/ai/`, `src/tool/`, `src/midi/`, `src/collab/`, `src/converter/`, `src/protocol/`, `src/MidiEvent/` - texts made translatable (whole sentences, plural forms, numbers and dates by language); what is displayed kept apart from what files, the AI and peers get
* `translations/` (new) - `midieditor_en.ts` (the source texts), `midieditor_de.ts`, `midieditor_es.ts`, `midieditor_fr.ts`, `midieditor_zh_CN.ts`, `english_plurals.ts`, `README.md` (the guide for translators)
* `scripts/update_translations.py`, `scripts/check_translations.py`, `scripts/build_language_assets.py`, `scripts/build_language.bat` (new), `scripts/release.bat`, `scripts/fresh_copy.ps1` - the text catalog, the check of a language file, a release's language files, one language file for a local try; packages without language files
* `manual_i18n/` (new), `scripts/manual_i18n.py` (new), `manual/site.js`, `manual/site.css`, `manual/style.css`, `manual/download.html`, `.github/workflows/deploy-pages.yml` - the texts of the website and manual in German, Spanish and French with the guide for translators, the tool that checks them and builds the language pages and their sitemap entries at deployment, the language list in the navigation, the page top and the menu on a phone
* `.github/workflows/ci.yml`, `.github/workflows/languages.yml` (new), `CMakeLists.txt` - the language check before every build, a release's language files as release assets, a workflow that refreshes them for an existing release; `lrelease` in the build
* `src/ai/HuggingFace.h` (new), `src/ai/AiClient.h/.cpp`, `src/ai/ModelListFetcher.h/.cpp`, `src/ai/ModelListCache.h/.cpp`, `src/ai/ProviderProfileStore.h`, `src/gui/AiSettingsWidget.h/.cpp`, `src/gui/ModelFavoritesDialog.cpp`, `src/generator/GeneratorAccount.h/.cpp`, `src/generator/MidiModelsSettingsWidget.cpp` - the Hugging Face provider, its model list and errors, its token for the MIDI models
* `src/ai/TaskInstructions.h/.cpp` (new), `src/ai/PromptProfile.h`, `src/ai/PromptProfileStore.h/.cpp`, `src/gui/PromptProfilesDialog.h/.cpp`, `src/ai/AgentRunner.h/.cpp`, `src/ai/McpServer.cpp`, `src/gui/MidiPilotWidget.h/.cpp` - tasks, the task choice, the built-in FFXIV Octet task, the task for MCP clients
* `src/ai/ToolDefinitions.h/.cpp`, `src/ai/EditorContext.cpp`, `src/gui/MainWindow.h/.cpp` - `clone_document`, shared with the *Clone* button; the lane editor's lists; the hat for peers of the same name; the FluidSynth switch around the export actions
* `src/gui/MidiPilotWidget.cpp`, `src/gui/MidiPilotAuthHelpers.h` - the status bar's animation only for work in progress
* `src/generator/TranscribeWidget.h/.cpp`, `src/collab/LanLiveSession.h/.cpp` - the model selected without a saved choice, the file field's tool tip filled when first asked for, peer names on the wire and on screen
* `tests/` - tests for the language loader, the language list and its install step, the message type and error kinds, document names, the task and Hugging Face paths; the whole suite also runs with a pseudo language (`tests/support/`, `tests/pseudo_language_exclusions.txt`)
* `manual/themes.html`, `manual/midipilot-settings.html`, `manual/mcp-server.html`, `manual/midipilot-tools.html`, `manual/midipilot.html`, `manual/midipilot-ffxiv.html`, `manual/midipilot-modes.html`, `manual/midicreator.html`, `manual/docs-index.html`, `manual/index.html`, `manual/download.html`, `README.md`, `run_environment/help_db.json` - the Language setting and the Languages window, Hugging Face, tasks, `clone_document`, tool counts
* `manual/collab-wan.html`, `manual/collab-cloudflare.html`, `manual/collab-discord.html`, `manual/collab-chat.html`, `manual/collab-pr.html`, `manual/collaboration.html`, `manual/ffxiv-voice-limiter.html`, `manual/cursor-time-display.html`, `manual/editing-midi-files.html`, `manual/editor-and-components.html`, `manual/ffxiv-channel-fixer.html`, `manual/menu-tools.html`, `manual/midi-overview.html`, `manual/soundfont.html` - corrected paths and names

</details>

---

## [3.0.0] - 2026-11-28 - MidiCreator, Song Plan & Transcribe

> Re-released on the evening of 2026-11-28 (UTC): the first package of that day closed the editor when an MP3 with a cover picture was transcribed. Transcribe now reads recordings with Windows' own decoder (WAV, MP3, FLAC, M4A, AAC, WMA), which takes such files. If your download or update is from before that evening, download the package again - the version number is the same.

### Summary
* **[MidiCreator](https://midieditor-ai.de/midicreator.html)** - MIDI-generation models write the notes themselves: midi-composer and the Orpheus Music Transformer continue a passage of your music, compose inside a frame of instruments, tempo, meter and key, or give a selection new pitches on the same rhythm. Every run returns several variants to play, compare, insert or open as a tab.
* **[Song Plan](https://midieditor-ai.de/song-plan.html)** - describe a song in words: a language model plans tempo, key, band, lead and sections - visible live in the tab - and the MIDI model builds it section by section into a new tab. A score, the language model or you pick each section's variant; you listen first, alone or in context.
* **[Transcribe](https://midieditor-ai.de/transcribe.html)** - a recording becomes MIDI with the MuScriptor model inside the editor: tempo and bars detected, several readings that must agree, the instruments found for you, and a check of a document against the recording.
* **[MidiPilot Creator mode](https://midieditor-ai.de/midipilot-modes.html#creator-mode)** - a third MidiPilot mode: describe bars ("again, with more drive", "a string part for the intro"), MidiPilot steers the MIDI model, and you keep one of the variants or none. Right-click selected notes or the timeline to start.
* **[Models on this PC](https://midieditor-ai.de/native-models.html)** - download midi-composer, Orpheus, MuScriptor and the beat tracker from Hugging Face and run them inside the editor on the processor or the graphics card, nothing sent anywhere. Downloads are checked and continue where they stopped; the runtime is offered with the first model download.
* **[Monitor](https://midieditor-ai.de/resource-monitor.html)** - a tab with processor, memory and video memory while a model works, the model servers, video memory by process, and a button that frees the models' memory.
* **[Generator, planner and transcription tools](https://midieditor-ai.de/midipilot-tools.html#generator-tools)** - MidiPilot's Agent mode and MCP clients can generate, plan and build songs, and transcribe; a job that takes minutes answers with its progress, and `get_job_status` reports on.
* **[Your ChatGPT plan in MidiPilot](https://midieditor-ai.de/midipilot-settings.html#chatgpt-plan)** - *Continue with ChatGPT* signs in with your ChatGPT account, and MidiPilot then uses your plan instead of an OpenAI API key. One switch chooses between the plan and an API key, and the panel always shows which one the next request uses.
* **Fixes for live sessions, auto-save and MidiPilot** - live sessions keep every edit (also the moment before a collaborator's change arrives), a joiner gets the song with its unsaved edits, a shorter length from a peer no longer cuts off notes, and a returning peer's merge adds nothing twice; auto-save backs up untitled documents in every tab and keeps the tab session when it recovers them; closing a tab while MidiPilot or an MCP client works can no longer hit the wrong tab, and links in MidiPilot's answers open only web pages.

<details>
<summary>Full Changelog - MidiCreator, Song Plan & Transcribe</summary>

### New Features
* **[MidiCreator](https://midieditor-ai.de/midicreator.html)** - a tab in the MidiPilot dock for MIDI-generation models, which read no words: they are steered by the music given to them and the panel's settings.
  * **[Continue](https://midieditor-ai.de/midicreator.html#continue)** carries on after the selected notes or the bars before the cursor, in their key, meter, tempo and instruments; a variant goes into the document as new tracks in one undo step.
  * **[Compose new](https://midieditor-ai.de/midicreator.html#compose)** writes inside a frame of instruments, drum kit, tempo, meter and key.
  * **[Re-pitch](https://midieditor-ai.de/midicreator.html#repitch)** gives the selected notes new pitches from Orpheus on this PC - rhythm, lengths and instruments stay.
  * **[Variants](https://midieditor-ai.de/midicreator.html#variants)** - each run returns 8 (midi-composer) or 10 (Orpheus) variants with their notes and bars; *Play* and *Play New Part* listen to one straight from the generated MIDI, *Open as tab* and *Insert into source* use it.
  * **[Models](https://midieditor-ai.de/midicreator.html#models)** - midi-composer (skytnt) and its fine-tunes, and the Orpheus Music Transformer (Project Los Angeles), on their Hugging Face Spaces or as *(native)* models on this PC; Orpheus works in milliseconds, its notes are placed on the song's own grid.
  * **Your Hugging Face account** - a Space run counts against your own GPU quota when a Hugging Face provider profile is chosen under *Use the token of* on the Settings page [MIDI Models](https://midieditor-ai.de/midipilot-settings.html#midi-models); the token goes over https only, to the Spaces set on that page and to huggingface.co. With *Nobody* chosen the runs are anonymous.
  * Right-click the timeline (*Continue from Here with MidiCreator...*) or a selection (*Continue Selection with MidiCreator...*, *Re-pitch Selection with Orpheus...*).
* **[Song Plan](https://midieditor-ai.de/song-plan.html)** - a tab between MidiPilot and MidiCreator for whole songs.
  * **[Describing the song](https://midieditor-ai.de/song-plan.html#describe)** - style, story, what to exclude, length, weirdness and accuracy; the language model is chosen from the provider profiles of the Settings.
  * **The planner in view** - the request, the model's thinking summary and every section as soon as it is written appear as chat bubbles while the plan streams in; the plan table fills at the same time.
  * **[The plan](https://midieditor-ai.de/song-plan.html#plan)** - title, tempo, meter, key, band with drum kit, the lead that carries the tune, and sections that are composed, continued, repeated or varied; [changed in words](https://midieditor-ai.de/song-plan.html#change) or as JSON, kept in the recent plans.
  * **[Building](https://midieditor-ai.de/song-plan.html#build)** - one track per instrument, a marker per section, each section one undo step; Stop and Resume. A section whose kept variant stops short of its end is continued there by up to two more runs of the same model, still one undo step.
  * **[Picking the variants yourself](https://midieditor-ai.de/song-plan.html#pick)** - with *You pick* the build waits after every section and the *Pick a Variant* window places each variant in the song: *Play Alone*, *Play in Context* (bars before it), auto-play with the arrow keys, *Use This Variant*, *Generate Again*, *Let the Score Pick the Rest* (or *Let the Language Model Pick the Rest*). A variant that is only placed for listening is never saved or backed up with the song, and notes you write into the same bars meanwhile stay.
  * **The score** - bars covered, the wanted instruments, a full beat (kick, snare and hi-hats or cymbals), a lead that carries a tune and does not loop a short figure, voices that do not double each other, notes on the song's grid, the key, and how well a section fits the song so far; strictest with the first section, which everything after it grows from.
* **[Transcribe](https://midieditor-ai.de/transcribe.html)** - audio to MIDI with the MuScriptor model (small or medium) inside the editor. A transcription that MidiPilot or an MCP client starts shows its recording, model and options in the tab while it runs.
  * **[Tempo and bars](https://midieditor-ai.de/transcribe.html#tempo)** from a beat tracker, a fixed tempo, or the recording's own time; snapping to a grid.
  * **[Readings](https://midieditor-ai.de/transcribe.html#accuracy)** - several readings of the recording, and how many must agree on a note; notes not every reading heard are written quieter, and *Select Unsure* picks them out.
  * **[Instruments](https://midieditor-ai.de/transcribe.html#instruments)** - named by hand, or found by the first reading; *Use Found Instruments* checks what a run found, to add what it missed and transcribe again.
  * **[Checking a document against the recording](https://midieditor-ai.de/transcribe.html#compare)** - which notes the readings have, which ones several readings heard that are missing; on request MidiPilot removes and adds them in one undo step.
* **[MidiPilot Creator mode](https://midieditor-ai.de/midipilot-modes.html#creator-mode)** - a mode next to Simple and Agent: the language model understands the request and steers the MIDI model of the MidiCreator tab; the notes come from that model. Bars are written anew or continued from the music before them; a part for a new instrument goes over bars whose notes stay (MidiPilot adds the track with the instrument first). The *Pick a Variant* window places each variant in the document, *Play in Context* also plays bars after it, *Keep None* leaves everything as it was; a kept variant is one undo step. Right-click *Regenerate These Bars with MidiPilot...* and *Continue from Here with MidiPilot...*.
* **[Models on this PC](https://midieditor-ai.de/native-models.html)** - a model manager for midi-composer, Orpheus, MuScriptor and the beat tracker: downloads from the Hugging Face accounts that host them (with the MuScriptor conditions confirmed in the editor), [models from your own folder](https://midieditor-ai.de/native-models.html#own-folder), [the graphics card](https://midieditor-ai.de/native-models.html#gpu) when one can run them, every file checked against its published size and checksum, downloads that continue after a broken connection, and the [runtime](https://midieditor-ai.de/native-models.html#runtime) offered with the first model download, together with its license texts. A model chosen to run on this PC never sends anything to a Space: what it cannot do on its own is refused with a hint instead. The panel that opened the manager chooses the model that was just installed. The first look at the Transcribe tab without a model [offers to set it up](https://midieditor-ai.de/transcribe.html#setup): one confirmation, then the runtime, MuScriptor medium (or the smaller model, for an older PC) and the beat tracker are downloaded in turn with a progress bar. The list says what every model is for (MidiCreator and Song Plan, or Transcribe) and marks the ones to start with; opened from a tab it shows that tab's models first, and a box names the models that come from the project's Hugging Face account. A graphics card that runs out of memory says so and names the way out.
* **[Settings - MIDI Models](https://midieditor-ai.de/midipilot-settings.html#midi-models)** - a page next to MidiPilot AI for what the model tabs share: the Space servers, the Hugging Face profile whose token goes with Space runs, the switch for the generator tools, the graphics card and its status, the models folder, the runtime and the model manager, and *Fill sections to the end*.
* **[Monitor](https://midieditor-ai.de/resource-monitor.html)** - processor, memory, graphics card and video memory while a model works, the model servers, [video memory by process](https://midieditor-ai.de/resource-monitor.html#vram), and [Free Model Memory](https://midieditor-ai.de/resource-monitor.html#free).
* **[Generator and transcription tools](https://midieditor-ai.de/midipilot-tools.html#generator-tools)** - with *Let MidiPilot and MCP clients use the generator and the transcriber* ticked: `generate_midi`, `get_generated_variant`, `apply_generated_variant`, `plan_song`, `change_song_plan`, `build_song`, `get_transcription_options`, `transcribe_audio` and `compare_with_recording`, plus a guide on steering models that read no text. Variant summaries carry the numbers a choice needs - distinct pitches, repeated figures, drum parts, doublings, notes off the grid.
* **[ChatGPT plan for MidiPilot](https://midieditor-ai.de/midipilot-settings.html#chatgpt-plan)** - *Continue with ChatGPT* in Settings > MidiPilot AI opens ChatGPT's own sign-in page in the browser; afterwards MidiPilot uses your ChatGPT plan (where OpenAI offers plan usage to apps) instead of an API key, in Simple and Agent mode, with the models your plan lists. The OpenAI entry has a switch *ChatGPT plan | API key* in Settings and in the MidiPilot footer; both can be set up at once, and a change applies to the next request, never in the middle of a run. The panel shows *Using ChatGPT plan* with *Manage usage*, or *Using API key*. The account card shows the signed-in name and verified email, whether plan access is granted, the plan's models and the requests and tokens MidiEditor AI itself used today and this week - OpenAI gives apps no figures for plan limits, so *Manage usage* opens ChatGPT's own usage page. When the plan's limit is reached MidiPilot says so and offers your API key as an explicit choice; nothing switches by itself. Sign out revokes the session. The sign-in is stored encrypted for your Windows user in your own profile and is never written to logs or settings.
* **[Long jobs over MCP](https://midieditor-ai.de/midipilot-tools.html#long-jobs)** - a tool that takes minutes answers with the status *running*, its progress and a job number after 45 seconds, and `get_job_status` waits for the end and hands over the result.

### Changed
* **The MidiPilot dock** holds the tabs MidiPilot, Song Plan, MidiCreator, Transcribe and Monitor.
* **[Dropping files shows what happens](https://midieditor-ai.de/supported-files.html#drop)** - a file dragged over the piano roll or the Transcribe tab gets a card over the frosted view: *Drop to open*, *Drop to transcribe*, or in red why it cannot be used. A file of a type the editor does not open (a PDF, a video) is no longer tried as a MIDI file - the status line names the formats it opens.
* **[No step limit for the Agent by default](https://midieditor-ai.de/midipilot-settings.html#settings)** - the Agent works until the task is done (Stop ends it at any time). *Agent Max Steps* is now a checkbox: ticked, the Agent asks whether to continue after the number of steps set (1-999, was 5-100).
* **Live collaboration sessions** - MidiCreator, Song Plan, Transcribe and Creator mode are not available while a session is running.
* **[Links in rich text](https://midieditor-ai.de/themes.html#themes)** take the theme's accent colour.
* **Generated documents are named like the file they become** - a variant, a song or a transcription opens as a tab named with the model that wrote it, and *Save As* suggests the tab's title for any document without a file name.

### Bug Fixes
* **[Untitled documents in other tabs had no auto-save backup](https://midieditor-ai.de/midipilot-settings.html#auto-save)** - only the active document without a file name was backed up; an untitled document in another tab was lost in a crash. Every unsaved untitled document now has its own backup, also when it is not the active tab, and after a crash all of them are offered, each in its own tab.
* **Recovering an auto-save backup lost the tab session** - accepting the recovery after a crash opened only the recovered document: the tabs of the last session and a file the editor was started with stayed closed, and the next quit overwrote the stored session. The recovered documents now open next to the restored session.
* **No auto-save backup while the editing never paused** - a backup waited for a pause of the set length in all open documents, so a running agent or steady editing in any tab postponed it indefinitely. A backup is now written after twice the set time at the latest.
* **The pencil or the resize tool stayed active after a drag** - with the standard tool, a note drawn with Ctrl and the right mouse button or a note end dragged, whose button was released outside the piano roll, after Ctrl, or while playback ran, left the New Note or resize tool current: the next click drew a note or resized again. Both hand back to the standard tool now.
* **[Live sessions: edits made just before a collaborator's change arrived were never sent](https://midieditor-ai.de/collab-lan.html)** - an incoming change made the editor take the whole document as already sent, so notes written in the moment before it arrived stayed on your PC only and the documents drifted apart. Your own edits now always go out, also around a merge and a catch-up of the history.
* **Live sessions: a peer joining a running session got the host's last saved file** - the host's unsaved edits were missing on the joiner's side, and changes made afterwards did not fit. The joiner now gets the song as it stands in the session, including edits nobody has saved yet.
* **Live sessions: notes past the end of the song could be deleted** - a collaborator's change that arrived with an older song length cut the song back to it, deleting notes written past that point in the meantime (a passage added at the end, for example). A shorter length from another peer no longer cuts off notes.
* **Live sessions: a returning peer's merged notes came in twice** - after the host merged the offline edits of a peer that rejoined, that peer had every merged note twice, and with *Review...* the host did as well. Notes that are already there are no longer added again.
* **Live sessions: the other peers were treated as the returning peer** - when the host merged a returning peer's offline edits, every other peer saw a *welcome back* summary, got a `_diverged` copy of its file, and had the edits the host rejected undone on its side as well, which could delete a matching note of its own. The other peers now receive only the accepted changes, as an ordinary live change.
* **Notes merged from a pull request lost their orange outline on a tab switch** - the outline and the *From PR* tooltip of a peer's merged notes are meant to last the session, but switching to another tab and back, or opening or closing another document, removed them. Every document now keeps its own outlines until that document is closed or loaded again.
* **Closing a tab while MidiPilot or an MCP client worked on other tabs could close the wrong one** - the *Save before closing?* question kept the tab's position and document from before it opened; when another tab was saved, closed or opened in the meantime, the wrong tab could be removed or the editor could crash. Closing a tab or the second editor group now looks the document up again after the question.
* **Quitting while MidiPilot or an MCP client closed the active tab could crash** - with the *Save before closing?* question open for another tab (on quit or *Close All Tabs*), a tool that closed the active tab left the editor working on the closed document: a crash when the quit went on, or at the next action after *Cancel*. The editor now goes on with a tab that is still open.
* **Saving from the *Save before closing?* question skipped part of a normal save** - the save was not recorded in the collaboration history, its auto-save backup stayed behind, and a file that could not be written kept the tab open without a message. It now saves like *Save* and shows the same error.
* **Saving one of two tabs with the same file deleted the other tab's backup** - with the file open twice, saving one tab removed the auto-save backup the other, still unsaved tab relied on. That tab's backup is now written again at once.
* **Auto-save recovery said nothing about a backup it could not read** - a damaged backup was deleted silently and fewer documents opened than were offered. The recovery now says how many backups could not be read.
* **Move or copy from the piano roll's right-click menu could hit the wrong document** - *Move to Track*, *Move to Channel*, *Copy to Track* and *Copy to Channel* applied their track or channel to whichever document was active when the entry was picked; when an MCP client switched or closed documents while the menu was open, notes could move into the wrong track or the editor could crash. The entries now act only on the document the menu was opened for.
* **[MidiPilot replies could open more than web pages](https://midieditor-ai.de/midipilot.html)** - a link in an answer opened through Windows whatever it pointed to, also a file on the PC or a program's own link type. Links in MidiPilot's answers now open only web addresses (http and https).
* **[Convert Tempo (Preserve Duration) did not keep the duration](https://midieditor-ai.de/tempo-conversion.html)** - the tempo it converted from was read as a whole number, so a song at 90 BPM (stored as 89.99996) was taken as 89 and stretched by more than one percent; the dialog also proposed 89 as the source tempo. And the file's length was not converted along with the notes, so the quiet tail after the last note changed its length. Both now use the exact stored tempo and convert the length with the whole project, for the dialog and for MidiPilot's `convert_tempo_preserve_duration` alike.
* **[*Always save a copy* could still let the AI overwrite your file](https://midieditor-ai.de/midipilot-settings.html#settings)** - with *AI saves your file* set to *Always save a copy*, an AI that asked whether to overwrite and passed on a yes overwrote the document's MIDI file anyway. The setting now always wins: the AI saves a copy and is told that overwriting is turned off in Settings.
* **MidiPilot and MCP clients could open and save files on network paths** - a path like `\\server\share\song.mid` made Windows connect to that machine with your account. The AI tools now refuse network and device paths when they open or save a document.
* **A provider change during a failing streamed answer sent the new key to the old address** - when a streamed answer failed and MidiPilot retried it without streaming, the retry went to the previous provider's address with the key read anew from Settings. The retry now uses the key it started with; if the key changed, the request ends and asks to be sent again.
* **A tool call cut off at the output limit ran with default settings** - when the model's tool call was cut off, the agent ran the tool with no arguments (for example `save_document` with its defaults). Such a call is now refused and the model is asked to send it again; `transpose_events` also refuses shifts beyond the MIDI range instead of freezing the window on a huge number.
* **Switching MidiPilot's mode during a request stopped the agent** - the mode list stayed active while a request ran; a switch stopped the run and left its chat under the new mode. The list is now locked while a request runs, and stopping and sending again at once no longer lets the old run send one more request into the new one.
* **A ticked check box looked empty while it was disabled** - in the Dark, AMOLED, Material Dark, MidiEditor AI and Pink themes a check box that is on but greyed out (for example while a job runs) showed no fill. It shows the theme's colour, dimmed.
* **MidiPilot could not read the start of many manual pages** - `get_help_section` with an empty anchor (the page's intro, as the tool describes it) failed on every page whose title has an anchor of its own - about half of them. It reads the intro there now, and a wrong anchor gets the page's real ones named.
* **MCP server robustness** - a request with an unreadable `Content-Length`, a header block over 64 KB or a header line with a stray line break is now answered with an error instead of being misread; a client that sends its next request before the answer to the last one arrived gets both answered (the second was dropped); the server keeps at most 32 sessions and closes the one idle longest when a new one starts (every `initialize` used to add a session that lived for an hour); step labels show a model's tool name as plain text.

### Files Modified
* `src/generator/` (new) - MidiCreator, Song Plan (`SongPlan`, `SongBuilder`, `SongAssembly`, `SongPlanWidget`), the pick window (`VariantPicker`, `VariantPickDialog`, `VariantPreview`), the Creator mode (`CreatorSession`, `CreatorTools`), Transcribe (`TranscribeService`, `TranscribeMidi`, `TranscribeCheck`, `TranscribeCompare`, `TranscribeWidget`, `TranscribeTools`), the native models (`NativeModels`, `NativeModelsDialog`, `NativeRuntime`, `NativeDevice`, `NativeBackend`, `NativeGenerator`, `OrpheusBackend`, `OrpheusGenerator`, `OrpheusConvert`, `OrpheusTokenizer`, `MidiTokenizer`, `MuScriptorGenerator`, `MuScriptorTokens`, `BeatTracker`, `BeatGrid`, `AudioResample`), the Monitor (`ResourceMonitorWidget`, `ResourceSampler`, `ResourceStats`), the shared service and tools (`GeneratorService`, `GeneratorTools`, `GeneratorGuide`, `GeneratorAccount`, `MidiComposerBackend`, `GradioClient`, `MidiSnippet`, `GeneratedSplice`), the tab and the settings page (`MidiCreatorWidget`, `MidiModelsSettingsWidget`)
* `src/generator/TentativePlacement`, `ModelChoice`, `ComposeFrame`, `OrtShared.h` (new) - variants placed for listening, the model a run uses, the built-in compose frame, what the models on this PC share
* `src/midi/TrackImport.h/.cpp` (new) - the track import engine as its own unit
* `src/midi/MidiFile.h/.cpp`, `src/protocol/Protocol.h/.cpp`, `src/protocol/ProtocolStep.h/.cpp` - reading and writing a MIDI file in memory, joining undo steps
* `src/collab/LanLiveSession.h/.cpp`, `src/collab/MidiDiff.h/.cpp`, `src/collab/PrApply.h/.cpp`, `src/collab/LiveSyncRules.h` (new), `src/collab/CollabService.h/.cpp`, `src/gui/collab/PrReviewDialog.h/.cpp`, `src/gui/collab/ReturningPeerDialog.cpp` - the sync baseline across an incoming change, the live document for a joiner, the song length from a peer, merges that add nothing twice and reach only the returning peer, the merge outlines across tab switches
* `src/tool/NewNoteTool.cpp`, `src/tool/SizeChangeTool.cpp` - handing back to the standard tool after a late release
* `src/converter/TempoConversionService.cpp`, `src/gui/TempoConversionDialog.cpp` - the exact source tempo, the file length converted with the project
* `src/gui/AutoSaveScheduler.h/.cpp` - a backup per untitled document, the maximum wait
* `src/gui/AiSettingsWidget.h/.cpp`, `src/gui/AboutDialog.cpp`, `src/gui/KnobWidget.h/.cpp` (new), `src/main.cpp`, `src/ai/AiClient.h/.cpp`, `src/ai/AgentToolPolicy.h` - the hint on the token a profile lends, the licenses, the knob, the DLL search, picks with low effort, the tool check
* `src/gui/SettingsDialog.h/.cpp`, `src/gui/PerformanceSettingsWidget.cpp` - the MIDI Models page and the way a link reaches it; the auto-save texts
* `src/gui/Appearance.h/.cpp` - the accent colour of links in rich text
* `src/ai/AiFileNaming.h/.cpp` - the model in the suggested file name of a generated document, network and device paths refused
* `src/ai/ChatGptAuth`, `ChatGptOAuth`, `ChatGptLoopbackServer`, `JwtVerify`, `SecureTokenStore`, `ChatGptUsageCounter`, `ChatGptResponses`, `ChatGptCredentials.h`, `AiProviderIds.h` (new), `src/gui/ChatGptAccountCard`, `src/gui/MidiPilotAuthHelpers.h` (new), `src/ai/AiClient`, `ModelListFetcher`, `SecretRedactor.h`, `AgentToolPolicy`, `PromptProfileStore`, `ProviderProfileStore`, `src/gui/AiSettingsWidget`, `ModelFavoritesDialog`, `PromptProfilesDialog`, `MidiPilotWidget`, `MainWindow`, `CMakeLists.txt` (bcrypt, crypt32) - the ChatGPT plan: sign-in, ID-token check, encrypted session, the plan's request format, the auth switch, the account card and the panel indicator
* `src/ai/McpAsyncJobs.h/.cpp` (new), `src/ai/McpServer.h/.cpp`, `src/ai/McpSessionTable.h/.cpp` - long jobs and `get_job_status`, header limits, pipelined requests, session limit
* `src/ai/AgentStepLimit.h` (new), `src/gui/AiSettingsWidget.h/.cpp` - the Agent step limit as a checkbox, off by default
* `src/ai/HelpDatabase.h/.cpp`, `src/ai/ToolDefinitions.cpp` - an empty anchor reads the page intro; the anchors of a page in the error
* `src/generator/NativeModelsDialog.h/.cpp`, `NativeModels.h/.cpp`, `TranscribeWidget.h/.cpp` - what a model is for, the ones to start with, the first set-up of Transcribe; `scripts/fresh_copy.ps1` (new) - a copy of the build without runtime, models and settings, for testing what a new user sees
* `src/gui/DropOverlay.h` (new), `src/gui/MainWindow.h/.cpp`, `src/generator/TranscribeWidget.h/.cpp` - the drop card; unknown file types are not read as MIDI
* `src/gui/themes/*.qss` - checked and disabled check boxes; `src/generator/TranscribeWidget.h/.cpp`, `TranscribeService.h` - the tab shows a job a tool started
* `src/ai/AgentRunner.h/.cpp`, `src/ai/ToolDefinitions.h/.cpp`, `src/gui/MidiPilotWidget.h/.cpp`, `src/ai/AiClient.h/.cpp` - the Creator mode and its tools; cut-off tool calls refused, the run guarded across the event pump, web-only links, the mode list locked during a request, the retry key
* `src/gui/MainWindow.h/.cpp`, `src/gui/MatrixWidget.cpp` - the dock tabs and the right-click entries; tab and group close after the save question, saving from it, backups of a file open twice, unreadable backups, move/copy entries tied to their document
* `CMakeLists.txt`, `.github/workflows/ci.yml`, `scripts/release.bat`, `scripts/check_runtime_assets.ps1` (new), `.gitignore` - the generator sources, ONNX Runtime (delay-loaded, downloaded from the model manager, its version tied to the hosted files)
* `scripts/build_changelog.py` - version references the What's New card keeps as written, checked for markers that do not pair up
* `tests/` - tests for the song plan and score, the generator tools, Orpheus, the tokenizers, transcription, the native models, the MCP jobs, the live sync (`tests/test_live_sync.cpp`, new); golden files from the Python originals and the scripts that make them (`tests/golden/`)
* `manual/midicreator.html`, `manual/song-plan.html`, `manual/transcribe.html`, `manual/native-models.html`, `manual/resource-monitor.html` (new), `manual/midipilot-modes.html`, `manual/midipilot-tools.html`, `manual/mcp-server.html`, `manual/midipilot-settings.html`, `manual/midipilot.html`, `manual/collab-lan.html`, `manual/prompt-examples.html` (rebuilt: every example with its clip, MIDI file and audio; `manual/screenshots/prompt-examples/`, `manual/midi/prompt-examples/`, `manual/wav/prompt-examples/`, new), `manual/index.html`, `manual/docs-index.html`, `manual/navigation.js`, `manual/sitemap.xml`, `manual/midi/` and `manual/wav/` (the model comparison, new), screenshots, `README.md`, `run_environment/help_db.json`

</details>

---

## [2.5.4] - 2026-11-10 - Claude in MidiPilot

### Summary
* **[Claude as a MidiPilot provider](https://midieditor-ai.de/midipilot-settings.html#claude)** - *Anthropic Claude* is a provider entry of its own in Settings and in the MidiPilot footer: Claude's models (Opus 5.5, Sonnet 5.5, Haiku 5.5, Fable 5.2 and older ones) work in Simple and Agent mode through Anthropic's own Messages API, with text, reasoning summaries and tool calls streamed live (CLAUDE-001).
* **Uses the API credits of a Claude Max or Team plan** - an API key from the Console organization linked to the plan draws on the plan's monthly API credits (CLAUDE-001).
* **Agent runs pay full price only for each new step** - the tool list, the system prompt and the conversation so far are cached between the steps of a run (CLAUDE-001).
* **[Token limit in steps, matched to today's models](https://midieditor-ai.de/midipilot-settings.html#settings)** - the limit is now *Automatic* or one of five steps from 8,000 to 128,000 tokens, the page shows what the selected model can write, and a step above that is lowered to it. With the limit on, Simple mode failed on OpenAI's GPT-5 models; Gemini's Agent mode now uses the model's 65,536 tokens where it worked with 16,384 (TOKENLIMIT-001).

<details>
<summary>Full Changelog - Claude in MidiPilot</summary>

### New Features
* **[Claude as a MidiPilot provider](https://midieditor-ai.de/midipilot-settings.html#claude)** - *Anthropic Claude* in the provider list of Settings, the MidiPilot footer, the model favourites and the prompt profiles. MidiPilot talks to Claude through Anthropic's native Messages API (`/v1/messages`), not through an OpenAI compatibility layer, in both modes and in Test Connection. *Refresh models* lists every Claude model the key can use with its name and context window (1M tokens on current models). The token counter counts cached prompt tokens as part of the prompt.
* **Thinking and effort per model** - with *Thinking* on, Claude's summarized reasoning streams into the chat and the selected *Reasoning Effort* is sent (Low to Max; a level a model does not have is sent as the next lower one). With Thinking off or effort *None*, the models that always think run at Low effort and the others do not think.
* **Agent mode built for Claude** - Claude's thinking blocks go back unchanged with the tool results, and the agent's state notes are added at the end of the conversation instead of after the system prompt, so a run's reasoning and its cache stay valid from step to step - Fable 5.2 requires this of every account. Tool-call arguments stream as Claude writes them; a call whose arguments are not valid JSON, or that the output limit cut off, is never run, and an answer whose connection closed before its end is retried instead of being taken as complete.
* **Declined requests** - when a safety check of Opus 5.5, Sonnet 5.5 or Fable 5.2 declines a request, Anthropic answers it with another Claude model; a request no model answers is reported with its category.
* **Attachments for Claude** - images are sent as images, PDFs and other files as documents.
* **Claude's own error texts** - the chat shows what Claude's API says (an unknown model name, a rejected attachment, an empty credit balance - with a hint where the Max/Team credits live); a rate limit or an overload is retried with a short wait first.

### Changed
* **[Token Limit: Automatic or a step](https://midieditor-ai.de/midipilot-settings.html#settings)** - the checkbox with a free number field (default 16,384 - the output limit of GPT-4o) became one list: *Automatic (the model's maximum)*, 8,000, 16,000, 32,000, 64,000 or 128,000 tokens. Next to it the page shows what the selected model can write in one answer - 128,000 for GPT-5 and later and for Claude from Opus 4.6 on, 65,536 for Gemini 2.5 and 3.x - taken from the refreshed model list where the provider states it. A limit set with the old number field is kept and shown as its own entry.
* **Reasoning Effort *Max*** - the settings entry now names Claude next to GPT-6 Astra as models that take it.

### Bug Fixes
* **The token limit broke Simple mode with OpenAI's GPT-5 models (TOKENLIMIT-001)** - with *Token Limit* on, chat requests carried the limit as `max_tokens`, which OpenAI's reasoning models (GPT-5, GPT-6, o-series) answer with HTTP 400 "Unsupported parameter". Requests to OpenAI now use `max_completion_tokens`; every other provider keeps `max_tokens`.
* **A limit above what the model can write failed the request (TOKENLIMIT-001)** - 32,768 tokens on GPT-4o, for example, came back as HTTP 400 "supports at most 16384 completion tokens". A limit is now lowered to the model's own maximum where that is known.
* **Gemini's Agent mode wrote at most 16,384 tokens per answer (TOKENLIMIT-001)** - the native Gemini requests carried a fixed 16,384 as their output limit although Gemini 2.5 and 3.x take 65,536, so a thinking model had little room left for a large tool call ("response cut off"). On *Automatic* they now carry the model's own limit.

### Files Modified
* `src/ai/AnthropicMessages.h/.cpp` (new) - Claude's wire format: model traits and effort levels, Chat-Completions -> Messages conversion (system prompt, tool_use/tool_result, notes appended to the current user turn, replayed content blocks), the request body (three cache breakpoints, thinking and effort, eager tool streaming, refusal fallback, beta header), the answer from a full message or from SSE events (usage, refusal, fallback boundary, broken tool JSON), error texts
* `src/ai/AiClient.h/.cpp` - the Claude transport in every entry point (non-streamed, streamed Simple and Agent mode, connection test), `x-api-key` and `anthropic-version` headers, its SSE parser, retries and error texts; context window and effort picker for Claude models; the output limit through one helper (`outputTokenCeilingForModel()`, `outputLimitToSend()`, `outputLimitField()`) on the Chat Completions, Gemini and Claude requests
* `src/ai/AgentRunner.h/.cpp` - `withAppendedStateLayer()`: for Claude the state notes are appended and kept, and an FFXIV mode notice is added without removing the earlier one; the stored assistant turn keeps Claude's content blocks, which stay off every other provider's requests
* `src/ai/ChatAttachments.h/.cpp` - `toAnthropicContent()`: text, image and document blocks
* `src/ai/ModelListFetcher.h/.cpp`, `src/ai/ModelListCache.h/.cpp` - Anthropic's `/v1/models` and `normaliseAnthropic()`; Claude context windows by id; the output limit of a model (`maxOutputTokens`) from the Anthropic, Gemini and OpenRouter lists
* `src/ai/ProviderProfileStore.h` - provider id list
* `src/gui/AiSettingsWidget.h/.cpp`, `src/gui/MidiPilotWidget.cpp` - the *Anthropic Claude* entry, its base URL and starter models; *Token Limit* as a list of steps with the selected model's maximum beside it
* `src/gui/ModelFavoritesDialog.cpp`, `src/gui/PromptProfilesDialog.cpp` - a Claude tab / provider row
* `tests/test_anthropic_messages.cpp` (new) - conversion, request body, full and streamed answers, fallback boundary, broken tool JSON, an append-only agent loop
* `tests/test_agent_runner_state.cpp`, `tests/test_model_list_fetcher.cpp`, `tests/test_streaming_fallback.cpp`, `tests/test_shutdown_guards.cpp`, `tests/test_provider_matrix.cpp`, `tests/CMakeLists.txt` - the appended state layer, the Claude model list, the error texts that steer the retries, the output limit's field and ceiling, guards for the agent loop, the transport routing, the output-limit helper and the settings provider list; a live Claude row (`MIDIPILOT_TEST_ANTHROPIC_KEY`)
* `README.md`, `manual/midipilot-settings.html`, `manual/midipilot.html`, `manual/midipilot-modes.html`, `manual/download.html`, `run_environment/help_db.json`

</details>

---

## [2.5.3] - 2026-10-25 - Audio Export With Any MIDI Output, Zoom Out to the Whole Song

### Summary
* **[Audio export works with every MIDI output](https://midieditor-ai.de/export-audio.html#other-outputs)** - with Microsoft GS Wavetable Synth, VirtualMIDISynth or a hardware synthesizer selected for playback, *Export Audio* rendered nothing: its Export button stayed greyed out. It now renders with the built-in FluidSynth and the SoundFonts from Settings, whatever output plays live ([#17](https://github.com/happytunesai/MidiEditor_AI/issues/17), EXPORT-OUT-001).
* **Exported audio ends with the song** - an export carried up to 16 seconds of silence after the music where the reverb tail promises 2; it now ends 2 seconds after the last note (EXPORT-TAIL-001).
* **[Zoom out until the whole song fits](https://midieditor-ai.de/editor-and-components.html#view)** - horizontal zoom stopped at 10 pixels per second, so a song longer than about two minutes never fit the editor; zooming out now goes on until the song fits, and far out the measure numbers and the division raster are thinned so the notes stay readable (ZOOM-FIT-001).
* **[Zoom to fit](https://midieditor-ai.de/shortcuts.html#view)** - one click (Ctrl+Shift+F, View > Zoom, or right-click on the measure ruler) shows the whole song and the range of its notes (ZOOM-FIT-001).

<details>
<summary>Full Changelog - Audio Export With Any MIDI Output, Zoom Out to the Whole Song</summary>

### New Features
* **[Zoom to fit](https://midieditor-ai.de/shortcuts.html#view)** - *View > Zoom > Zoom to fit* (Ctrl+Shift+F, also in the right-click menu of the measure ruler) zooms the editor to the whole song horizontally and to the range of the shown notes vertically, with a little room on each side. In split view with synchronised views the second view follows.

### Changed
* **[Zooming out reaches the whole song](https://midieditor-ai.de/editor-and-components.html#view)** - the horizontal zoom-out used to stop at 10 pixels per second (about two minutes in a typical window); it now goes on until the song plus a little room fits, down to 1 pixel per second, in steps of a fifth below the old floor. Short songs keep the old limit. Far out, the measure bars are drawn only where they have room, the measure numbers appear on every 2nd, 4th, 8th ... measure, and the dashed division raster is left out below 6 pixels per division - the snap points stay.

### Bug Fixes
* **Export Audio was greyed out with any MIDI output but FluidSynth (EXPORT-OUT-001, [#17](https://github.com/happytunesai/MidiEditor_AI/issues/17))** - selecting another MIDI output shuts the built-in synthesizer down and unloads its SoundFonts, and the export dialog enabled its Export button only for SoundFonts loaded in that live synthesizer - the render itself, which always runs on a separate offline synthesizer, refused to start as well. The export now takes the enabled SoundFonts from Settings when the live synthesizer is off, and the dialog says that it renders with FluidSynth while the selected output only plays live. The selected output itself (VirtualMIDISynth and the like) cannot be recorded offline; adding the same SoundFont files to the list gives its sound.
* **Exported audio had up to 16 seconds of silence at the end (EXPORT-TAIL-001)** - the "2 s" reverb tail counted render blocks of 64 samples, but FluidSynth renders blocks of 512, so the tail was eight times as long: a 3:01 song exported as 3:19, the last 18 seconds silent. The tail is now 2 seconds, and with it the render stops at the song's last tick instead of waiting for inaudible release envelopes; without the tail option the file ends as soon as the last notes have faded (at most 10 seconds after the song) instead of 2 more seconds of silence. The export progress bar also counts against the real song length now (it jumped to 100 % at once).

### Files Modified
* `src/midi/FluidSynthEngine.h/.cpp` - `exportSoundFontPaths()`: the enabled SoundFonts for the offline render, from the live stack or from Settings; `exportAudio()` no longer needs the live engine; the reverb tail in blocks of the real render size, with the tail the render ends at the song's last tick, without it once no voice sounds any more (at most 10 s of release), progress against the real song length; no synth reset inside the tail; an export with no loadable SoundFont fails instead of writing silence
* `src/gui/ExportDialog.cpp` - Export button and SoundFont line from the export list, a note when another MIDI output plays live
* `src/gui/MatrixWidget.h/.cpp` - `zoomToFit()`, `minScaleX()` from the song length, fifth steps below 0.2, `fitToFocus()` floor 0.01 and never more lines than exist; thinned measure bars, numbers, lines and division raster; time <-> pixel conversion in 64 bit
* `src/gui/OpenGLMatrixWidget.h` - `zoomToFit()` for the OpenGL view
* `src/gui/MainWindow.h/.cpp` - *Zoom to fit* action (Ctrl+Shift+F, `zoom_fit`) and slot
* `src/gui/KeybindsSettingsWidget.cpp` - `zoom_fit` in the keybinding list
* `tests/test_shutdown_guards.cpp` - neither the dialog nor the render depends on the live synthesizer; the tail and the song end of the render; the zoom floor, Zoom to fit and the 64-bit pixel conversion
* `README.md` - Zoom to Fit, export with any MIDI output, the real Export Audio shortcut (Ctrl+Shift+X)
* `manual/export-audio.html`, `manual/editor-and-components.html`, `manual/shortcuts.html`, `run_environment/help_db.json`

</details>

---

## [2.5.2] - 2026-10-12 - Hotfix: Moving Notes Keeps Every Channel's Instrument

### Summary
* **[Moving, copying or pasting events onto another channel keeps every channel's instrument](https://midieditor-ai.de/editing-midi-files.html#context_menu)** - program changes stay on their channel, so Select All + Move to Channel in a file set up by Fix X|V Channels no longer stacks the programs onto the target channel or leaves a channel without its instrument; the status bar says how many stayed (MOVE-PC-001).
* **Importing tracks from another tab leaves the other channels' instruments alone** - `import_tracks_from_document` brings a program change along only on a channel the track plays notes on (MOVE-PC-001).
* **Tempo, meter, key and text events stay on their channels** - moving a selection to a channel or pasting with *Same as selected for new events* no longer puts them onto a MIDI channel, where the tempo map and the meter no longer saw them.

<details>
<summary>Full Changelog - Hotfix: Moving Notes Keeps Every Channel's Instrument</summary>

### Bug Fixes
* **Move to Channel took the program changes along (MOVE-PC-001)** - Select All picks up the program changes of the visible channels as well, and a file set up by Fix X|V Channels holds the programs of several channels in every track. Moving such a selection - or a whole track with *Move Events to Channel* in the track menu - put all of them onto the target channel at tick 0, where one of them took over the instrument (a Distortion guitar channel could end up as Harmonics), and a channel whose program change sat only in the moved track fell back to piano. A Fix X|V Channels run afterwards worked from those wrong instruments. Program changes now stay on their channel; everything else - notes with their note-offs, controllers, pitch bends, aftertouch - moves, and the status bar says how many program changes stayed. *Copy to Channel*, a channel or *Same as selected for new events* under *Paste options > Paste to channel*, and Paste Special's *Paste to current edit track + channel* leave program changes of other channels out as well, and `import_tracks_from_document` brings a program change along only on a channel its track plays notes on (`programChangesLeftOut` counts the rest). A selected tempo, time signature, key signature or text event is never moved onto a MIDI channel, and a paste with *Same as selected for new events* keeps them on their own channels.

### Files Modified
* `src/midi/MidiFile.h/.cpp` - `moveEventsToChannel()`: the shared channel move (program changes and meta events stay, one snapshot per touched channel for the undo); the rules every move, copy, paste and import uses: `isForeignProgramChange()`, `pasteTargetChannel()`, `withoutProgramsOfUnplayedChannels()`
* `src/gui/MainWindow.cpp` - Move to Channel for the selection and for a whole track through the shared move, no undo step when nothing moves; status bar notes for Move and Copy to Channel
* `src/tool/EventTool.cpp` - Copy to Channel, Paste to channel and Paste Special's Paste to current edit track + channel leave program changes of other channels out (no undo step when nothing is copied); meta events keep their channel on paste
* `src/ai/ToolDefinitions.cpp` - `import_tracks_from_document`: program changes only on channels the track plays notes on, `programChangesLeftOut`
* `tests/test_ffxiv_fixer_resync.cpp` - moving a track onto a guitar channel after Rebuild and a re-sync (the programs stay, undo and redo, Preserve afterwards keeps the guitar); copy and paste onto a channel; the paste target channel; the import keeps the programs of the played channels
* `tests/test_shutdown_guards.cpp` - every move, copy, paste and import path uses the program change rules
* `manual/editing-midi-files.html`, `manual/editor-and-components.html`, `manual/menu-tools.html`, `manual/mcp-server.html`, `manual/midipilot-tools.html`, `README.md`, `run_environment/help_db.json`

</details>

---

## [2.5.1] - 2026-10-11 - Fix X|V Channels: The Editor Sounds Like the Game

### Summary
* **[Fix X|V Channels removes what FFXIV ignores](https://midieditor-ai.de/ffxiv-channel-fixer.html)** - both modes remove controllers, pitch bend, aftertouch and SysEx, so the editor plays the song the way the bards do; a GM, GS or XG reset in a file no longer turns every instrument into a piano when the song plays from the start (FIX-SYSEX-001).
* **[Re-sync gives a renamed guitar track a channel of its own](https://midieditor-ai.de/ffxiv-channel-fixer.html#resync)** - a guitar track renamed to Cello moves to a free channel with the Cello's program; the guitar tracks keep their channels and programs (FIX-CELLO-001).
* **[Check FFXIV Playability finds editor-only events](https://midieditor-ai.de/ffxiv-playability.html#playability-checks)** - a new check lists the events FFXIV ignores and the mid-song program changes of non-guitar channels, which change the editor's playback but not the game's.
* **[The playability repairs for MidiPilot and MCP](https://midieditor-ai.de/ffxiv-playability.html#playability-ai)** - the new `delete_ffxiv_collisions` tool removes stacked duplicates (and chords on request) like *Delete colliding notes*, `validate_ffxiv` runs single checks, and `setup_channel_pattern` takes the dialog's mode and re-sync (TOOLS-PLAYABILITY-001).
* **MCP clients connected to `localhost` answer at once** - every tool call waited about two seconds before; the server now listens on the IPv6 loopback as well (MCP-IPV6-001).

<details>
<summary>Full Changelog - Fix X|V Channels: The Editor Sounds Like the Game</summary>

### New Features
* **[Editor-only events check](https://midieditor-ai.de/ffxiv-playability.html#playability-checks)** - the new **Editor-only events** checkbox in Check FFXIV Playability lists, per track, the controllers (bank selects named), pitch bends, aftertouch and SysEx messages FFXIV ignores, and every program change after a channel's first note that switches the instrument of a non-guitar channel. Raised only for files with a track that is named after an FFXIV instrument and has notes; the Channel Fixer button appears for the first kind. `validate_ffxiv` counts the same events as `eventsFfxivIgnores` (SysEx included, which no other tool shows) without changing its verdict.

* **[delete_ffxiv_collisions](https://midieditor-ai.de/ffxiv-playability.html#playability-ai)** - MidiPilot's and MCP's version of the playability check's *Delete colliding notes*: the same findings, the same rule for the note that stays and one undo step. `kinds` picks stacked duplicates (the default) and/or chords, `trackIndex`, `startTick` and `endTick` narrow it down; the result counts the removed notes and the collisions left.
* **[validate_ffxiv runs single checks](https://midieditor-ai.de/mcp-server.html#tools)** - the optional `checks` list (chords, duplicates, range, trackNames) picks the in-game checks to run, like the checkboxes of the playability check; the result names them in `checksRun`.
* **[setup_channel_pattern takes the dialog's choices](https://midieditor-ai.de/mcp-server.html#tools)** - optional `mode` (auto, rebuild, preserve) and `resyncNonGuitar`, which the AI could not choose before: a file whose guitar program happened to sit at tick 0 always ran as Preserve, and the re-sync of non-guitar instruments was out of reach.

### Changed
* **Preserve removes the events FFXIV ignores, like Rebuild** - controllers, pitch bend and aftertouch are removed in both modes now; program changes of non-guitar channels stay where they are.
* **Delete colliding notes keeps the longer duplicate** - of two equally loud stacked copies the longer one stays; files set up by Fix X|V Channels have every velocity at 127, so the choice used to fall on whichever copy came first.
* The Fix X|V Channels dialog shows how many events FFXIV ignores the file holds, and its mode descriptions say what each mode removes; the result window lists the removed events and the moved notes.

### Bug Fixes
* **MCP calls over `localhost` took two seconds each** - `localhost` resolves to the IPv6 loopback first, and the server listened on IPv4 only, so on Windows every call waited for the refused IPv6 connection before falling back. The server now listens on `::1` as well, on the same port and still on the loopback addresses only.
* **list_documents and switch_document over MCP failed while the MidiPilot panel floated** - with the panel undocked they answered "Main window not available"; they find the editor window now, as MidiPilot's own tools do.
* **Undo or redo of a program change could switch the instrument** - with two program changes of different programs at the same tick on one channel, undoing or redoing an edit of the older one made it the one in effect, so the channel list and playback changed instrument while the saved file did not. An edited event now keeps its place among the events of its tick.
* **A tempo drawn in the controller lane belonged to the edit track** - the saved file keeps tempo changes in the first track, so the tempo moved there on save; it is created in the first track right away, like the tempos the tempo tool, the tempo dialog and MidiPilot create.
* **Piano sound after a GM/GS/XG reset** - a file with a reset message after the start (GM System On, GS Reset, XG System On) played every instrument as a piano when played from the start, while playback from later in the song sounded right: the reset undid the program changes Fix X|V Channels writes at tick 0. Both modes now remove every SysEx message; Rebuild was described as doing so but kept them.
* **[A guitar track renamed to another instrument kept the guitar's channel](https://midieditor-ai.de/ffxiv-channel-fixer.html#resync)** - with "Re-sync non-guitar channel instruments" on, Preserve skipped the track because its channel is a guitar channel, so a guitar renamed to Cello went on playing the guitar's sound on the guitar channel and the switch channels. It now gets the first free channel, its notes move there and the channel gets the Cello's program; the guitar channels keep their programs for the other guitars. Notes a non-guitar track left on a guitar channel go back to its own channel. Without a free channel nothing moves and the result names the track.

### Files Modified
#### FFXIV tools
* `src/ai/FFXIVChannelFixer.h/.cpp` - removal of controllers, pitch bend, aftertouch and SysEx in both modes (with its own undo snapshot for the SysEx); non-guitar notes off guitar channels in the Preserve re-sync; system-reset and editor-only event helpers; analysis counts
* `src/ai/FfxivPlayabilityValidator.h/.cpp` - the editor-only events and mid-song program change findings; the longer duplicate survives; the note removal shared by Delete colliding notes and delete_ffxiv_collisions
* `src/gui/FfxivPlayabilityDialog.h/.cpp` - Editor-only events checkbox, groups, Channel Fixer button
* `src/gui/FFXIVFixerDialog.cpp` - analysis line, mode descriptions, re-sync tooltip
* `src/gui/MainWindow.cpp` - result window lines for removed events and moved notes; Delete colliding notes through the shared removal
* `src/ai/AgentRunner.cpp`, `src/ai/EditorContext.cpp` - the new tool in the FFXIV tool list, step label and rules
* `src/ai/ToolDefinitions.h/.cpp` - `setup_channel_pattern` description, `validate_ffxiv` `eventsFfxivIgnores`; the floating-dock aware main window lookup shared with the MCP server; `delete_ffxiv_collisions`, `validate_ffxiv` checks, `setup_channel_pattern` mode and re-sync

#### MCP, editing
* `src/ai/McpServer.h/.cpp` - a second listener on the IPv6 loopback; document intercept through the shared lookup
* `src/MidiEvent/MidiEvent.cpp` - an event restored by undo/redo keeps its place at its tick
* `src/gui/MiscWidget.cpp` - tempos drawn in the controller lane go to the first track

#### Tests
* `tests/test_ffxiv_fixer_resync.cpp`, `tests/test_ffxiv_playability.cpp`, `tests/test_shutdown_guards.cpp`, `tests/test_tool_definitions.cpp`

#### Manual and docs
* `manual/ffxiv-channel-fixer.html`, `manual/ffxiv-playability.html`, `manual/midipilot-tools.html`, `manual/mcp-server.html`, `manual/midipilot-ffxiv.html`, `manual/midipilot-modes.html`, `manual/midipilot.html`, `manual/docs-index.html`, `README.md`
* `run_environment/help_db.json` - the manual index regenerated for the AI's help tools

</details>

---

## [2.5.0] - 2026-10-01 - Document Tools and Attachments for MidiPilot and MCP

### Summary
* **[MidiPilot and MCP clients save, open, create and close documents](https://midieditor-ai.de/midipilot-tools.html#files)** - five new tools finish a workflow without the GUI, silently and without a dialog (Phase 51).
* **[You decide whether the AI overwrites your file](https://midieditor-ai.de/midipilot-tools.html#files)** - before saving a file you opened, the AI asks: overwrite it, or keep it and save a marked copy next to it (`mozart.mid` -> `mozart.midipilot.mid`, over MCP `mozart.mcp.mid`). The answer counts for the tab, and a setting can make it for good. Any other existing file is never written over; a taken name gets a counter.
* **[Exact tempos](https://midieditor-ai.de/mcp-server.html#tools)** - `set_tempo` takes fractional BPM or the exact microseconds per quarter note MIDI files store, and the new `get_timing_map` reads every tempo, meter, key signature and marker with exact values (51.2).
* **Stricter tool arguments** - a tool call with a parameter the tool does not have is refused and names the real parameters, and `delete_events` / `query_events` can act on one event kind only, e.g. just the program change at tick 0 (MCP-ARGS-001).
* **MCP calls show up in the status bar** - one short line per tool call with the client name, the path of a file operation or the error of a failed call.
* **[Attachments in MidiPilot](https://midieditor-ai.de/midipilot.html#attachments)** - send pictures, PDFs and text files with a message, for example sheet music for the AI to write into the editor: paperclip, drag & drop or Ctrl+V of a screenshot; saved with the conversation (Phase 52).
* **[Fix X|V Channels, sharpened](https://midieditor-ai.de/ffxiv-channel-fixer.html)** - Preserve no longer stacks guitar switch program changes with every run, keeps the octave suffix when it renames a guitar track, keeps drum tracks on their channel and leaves a channel to the instrument that plays there; Rebuild keeps channel 9 for percussion; the dialog proposes the mode MidiPilot and MCP run.
* **One instrument per channel and tick** - with several program changes at one tick, the channel list, playback and the saved file agree on the one in effect, the instrument dialog changes all of them at the start of the song, and a program change is saved and played before the notes that start with it.
* **[Every tab comes back where you left it](https://midieditor-ai.de/editor-groups.html)** - switching to another tab and back keeps the zoom and scroll position of each document, also when a tab moves to the other editor group; an update or a theme change that restarts the editor brings every tab back with its zoom, scroll position and cursor.
* **[Every track can be moved, the first one too](https://midieditor-ai.de/editor-and-components.html#track_editor)** - drag any track anywhere in the list; the first track keeps the song-wide data (tempo, time and key signatures, markers) and hands it on when another track takes its place. Removing, merging or cloning tracks no longer loses or doubles that data.

<details>
<summary>Full Changelog - Document Tools and Attachments for MidiPilot and MCP</summary>

### New Features
* **[Document tools](https://midieditor-ai.de/midipilot-tools.html#files)** - `save_document`, `save_document_as`, `new_document`, `open_document` and `close_document` for MidiPilot's agent and for MCP clients. None of them opens a dialog, so an MCP call never waits on the user. For a document you opened from a MIDI file the AI asks you first - in its chat - whether to overwrite that file or keep it and save a marked copy (`<name>.midipilot.mid` from MidiPilot, `<name>.mcp.mid` over MCP; always `.mid`, and the only choice for an imported Guitar Pro, MusicXML, MuseScore or MML file) next to the source. Your answer counts for that file in that tab until it is closed - after a Save As to another MIDI file, or for another tab, the AI asks again - and **Settings -> MidiPilot AI -> AI saves your file** (Ask each time / Always save a copy / Always overwrite) can settle it for good, for MidiPilot and MCP clients alike. The AI's own marked copy is saved in place, a taken name gets a counter, and no other existing file is ever written over. After a copy the tab continues on it, so a later Ctrl+S lands there too. An untitled document takes a short name from the request - the agent asks when there is nothing to go on. A tab with unsaved changes is never closed by the AI. Saving is not an undo step; it shows in the tab title, the status bar and - for MidiPilot - a chat line with the saved path. File -> Save and Save As keep their dialogs.
* **[Restarts keep your place](https://midieditor-ai.de/editor-groups.html)** - when the editor restarts itself for an update (Update Now) or a theme change, every tab comes back with its zoom, scroll position, cursor and pause position, not only the list of open tabs. Quitting and starting the editor again still opens the tabs at the default view.
* **The window remembers its monitor** - the editor opens on the monitor and at the position it was closed on, maximized if it was, instead of wherever Windows places it; a restart for an update or a theme change comes back there too. A monitor that is no longer connected is replaced by one that is.
* **New documents at a chosen resolution** - `new_document` creates an empty document with the requested ticks per quarter note.
* **[Exact tempo](https://midieditor-ai.de/mcp-server.html#tools)** - `set_tempo` accepts fractional BPM or `microsecondsPerQuarter`, returns the stored value and writes it unrounded (a 120.5 BPM tempo used to become 120). `get_timing_map` returns the resolution, every tempo change (microseconds per quarter note, derived BPM, time in ms), every time and key signature, and marker, text and cue events with their ticks.
* **Event-kind filter** - `delete_events` and `query_events` take an optional `types` list (`note`, `cc`, `pitch_bend`, `program_change`).
* **Status-bar line per MCP tool call** - client name and tool, plus the path of a file operation or the error of a failed call.
* **[Attachments in MidiPilot](https://midieditor-ai.de/midipilot.html#attachments)** - the paperclip in the input bar, drag & drop onto the panel and Ctrl+V of a screenshot or of copied files add attachments to the next message; they show as chips above the input (thumbnail or icon, name, remove button) with a rough token estimate, and the sent bubble lists them. Pictures are sent as images (BMP and other formats converted to PNG), PDFs and other files as files, text files (.txt, .md, .csv, .json, .xml, .musicxml, .abc, .mml, .lrc, .srt, .log) inline as text. The same message works over Chat Completions, OpenAI's Responses API and Gemini's native endpoint; whether a model can read a file is up to the model, and its provider's answer is shown when it cannot; the pictures and files of a message the provider refused are then taken out of the conversation, so the next message goes through. Limits: 10 MB per file, 14 MB and 10 files per message, 512 KB per text file. Attachments are saved as files in a folder next to the saved conversation (the conversation JSON only refers to them), come back when the conversation is reopened and are deleted with it.

### Changed
* **Unknown tool arguments are refused (MCP-ARGS-001)** - an argument a tool does not declare used to be ignored: a `types` filter sent to `delete_events` was dropped and the call deleted every event in the range. Such a call is now refused with the tool's real parameter list, and nothing is changed.
* **`setup_channel_pattern` describes what it does** - the tool description now names both modes it chooses between (Rebuild for files not set up yet, Preserve for files already set up), says that every note is set to velocity 127 and that the count comes back as `velocityNormalized`, and points at the new `guitarNotesOnOtherChannels` list.
* **[The first track can be moved](https://midieditor-ai.de/editor-and-components.html#track_editor)** - dragging and Move Track work for every track. The first track holds the song-wide data - tempo changes, time and key signatures, markers, cue points, copyright - and when another track takes the first place it takes that data over; notes, program changes, controllers, the name and lyrics stay with their track. Merge, Remove Events and Move Events to Channel are available for the first track as well, since none of them touches the song-wide data any more.
* Saved files keep the song-wide data in their first track whichever track holds it, as the MIDI file convention and most programs expect.
* The split tools' option to remove the emptied source track also removes a first track that only kept the tempo map; the tempo map moves on to the new first track.

### Bug Fixes
#### Editing & Tracks
* **The controller lane stayed flat unless its row was on screen** - the lane under the piano roll (Control Change, Pitch Bend, Key and Channel Pressure, Tempo) only knew the events whose row at the bottom of the piano roll was scrolled into view. Otherwise it showed a flat line, and drawing in it left the old values in place next to the new ones. It now shows and edits every value in the visible time range.
* **New notes went into the wrong track after reordering** - the track chosen for new events (and a "Paste to track" target) was kept by position, so after a drag, Move Track, Clone Track, the split tools, a MidiPilot or MCP track change or an undo the next notes landed in whatever track had moved into that place. Both now follow their track.
* **A dragged track landed next to the insertion line** - in half of the drops the track ended one place above or below the line the list showed, and dropping it right below the first track did nothing. It now lands exactly at the line, and a drop below the last track moves it to the end.
* **Track menus kept the old track order** - after Move Track Up/Down, Clone Track, the split tools or a MidiPilot/MCP track change, the "Add new events to" track box and the move/copy/select-by-track menus showed the previous order; they now follow at once.
* **Removing the first track kept only the first tempo** - its later tempo changes, time and key signatures and markers were deleted with it, without a warning. They now move to the new first track; the same goes for any other track that held a tempo change.
* **Clone Track doubled the tempo map** - cloning the first track copied every tempo change, time and key signature and marker onto the clone.
* Garbled characters in the title of the Fix X|V Channels result window, the tooltip of the MIDI activity visualizer, the pitch bend range choices and the Split Channels message for a track with one channel.

#### Playback & Audio
* **Several program changes at one tick** - Fix X|V Channels writes one per track. The channel list and the instrument dialog showed the oldest of them while playback and the saved file used the newest, and playback started in the middle of the song used the oldest again. The newest now counts everywhere, and the instrument dialog changes every program change at the start of the channel instead of only one - so Preserve keeps the instrument you chose there instead of reverting it.
* **Program changes come before their notes** - a program change added after the notes of the same tick (Fix X|V Channels' programs at tick 0 and its guitar switches) was saved and played behind them, and the first note sounded with the previous instrument. It now comes first; a bank select keeps its place in front of its program change.
* **Audio export with a muted first track rendered at 120 BPM** - an export of the audible tracks left out the tempo map when the track holding it was muted.

#### Files, Import & Export
* **An interrupted save no longer damages the file** - a save that failed while writing (a full disk, a vanished network drive) marked the document saved, and the file on disk had already been emptied. The file is now written in full before it replaces the previous one, and a failed save leaves the document unsaved and the previous file as it was.
* **Files with the tempo map in a later track played at 120 BPM** - the loader added a default 120 BPM and 4/4 at the start before it reached the file's own, and the default won. The default is now only added when the file has none.
* **Tracks load with the channel of their notes** - a loaded track was assigned the channel with the most events of any kind, so program changes could outvote the notes: after Fix X|V Channels a track with few notes came back assigned to the drum channel, and new notes drawn on it landed there. Tracks without notes keep the old rule.
* **MusicXML export gave every part of a Fix X|V Channels file the same instrument** - each part took the first program change its track owned, and the fixer gives every track one per channel. A part now takes the instrument of the channel its notes play on.

#### Tabs & Editor Groups
* **[Switching tabs reset the view](https://midieditor-ai.de/editor-groups.html)** - returning to a tab showed the song from the start at the default zoom, so the place you had been working on had to be found again. Each tab now keeps its zoom and scroll position, also when it is moved to the other editor group, and a tempo change made meanwhile (for example by MidiPilot or an MCP client) keeps the same music in view.

#### MidiPilot & MCP
* **New Chat could drop the last reply from the saved conversation** - the conversation is saved two seconds after each reply, and New Chat cleared it before its own final save, so a reply that arrived within those two seconds was missing when the conversation was reopened from the history. New Chat now saves first.
* A damaged MidiPilot history file could make deleting a conversation remove a file outside the history folder.

#### FFXIV Tools
* **[Fix X|V Channels: guitar switches no longer pile up](https://midieditor-ai.de/ffxiv-channel-fixer.html#guitar)** - Preserve wrote the switch program changes on a reserved guitar channel again on every run without removing the old ones, so each run added another copy, and once the channel had been given another variant the old switches still played the old one. They are now written anew on every run, like on the other guitar channels.
* **Fix X|V Channels keeps the octave suffix** - Preserve renamed `ElectricGuitarClean+1` to `ElectricGuitarOverdriven` and dropped the `+1` the game reads as the octave; the suffix now stays.
* **[Fix X|V Channels keeps channel 9 for the drums](https://midieditor-ai.de/ffxiv-channel-fixer.html#modes)** - Rebuild put a melodic track at track index 9 on the percussion channel (next to drum tracks the channel got two different programs, and the editor played the track as a drum) and could reserve a guitar variant there. Such a track now takes the next free channel, and no guitar variant is reserved on channel 9.
* **Fix X|V Channels leaves another instrument's channel alone** - a guitar track playing on a channel another instrument plays on (for example one created while the Flute's channel was the edit channel) made Preserve replace the Flute's program with a guitar program and delete its later program changes. The channel now keeps its instrument, and the dialog and the result name the guitar track.
* **Fix X|V Channels reports guitar notes it cannot switch** - guitar notes on a channel without a guitar program get no switch program change; Preserve now lists them with track, channel and the instrument playing there, in the result window and for MidiPilot and MCP (`guitarNotesOnOtherChannels`).
* **Fix X|V Channels keeps drum tracks on their channel in Preserve** - Preserve re-pointed every percussion track at channel 9 without moving its notes.
* **The Fix X|V Channels dialog proposes the mode MidiPilot and MCP run** - its pre-selection treated a guitar program anywhere in the song as "already set up" and ignored guitar notes spread over several guitar channels; it now follows the rules `setup_channel_pattern` uses.

#### Updates
* **A failed Update Now skipped the save questions later** - when an update could not be installed, the editor kept running, but closing it afterwards discarded unsaved changes without asking.

### Files Modified
#### MidiPilot / MCP
* `src/ai/AiFileNaming.h/.cpp` (new) - the naming rules for AI saves: marks, counter, overwrite only the document's own MIDI file and only on the user's decision
* `src/ai/EventKindFilter.h` (new) - the `types` filter
* `src/ai/ToolDefinitions.h/.cpp` - the new tools, `set_tempo` exact input, unknown-argument check, `types` filter, `setup_channel_pattern` description
* `src/ai/McpServer.h/.cpp` - window-level new/open/close, tool-call signal with client, result and detail; a save waiting for the user's decision is no error
* `src/ai/AgentRunner.cpp`, `src/gui/MidiPilotWidget.cpp`, `src/ai/EditorContext.cpp` - step labels, saved-path chat line, exact tempo, agent prompt
* `src/ai/ChatAttachments.h/.cpp` (new) - attachment parts per file kind and transport, limits, token estimate, storage references
* `src/ai/AiClient.h/.cpp` - user message as text or part array; Responses and native Gemini translations; attachment summary in the API log
* `src/ai/ConversationStore.h/.cpp` - attachment folder per conversation, removed with it; ids checked before a file is read or deleted
* `src/gui/MidiPilotWidget.h/.cpp` - paperclip, chips, drag & drop, paste; attachments in send, retry, budget, save and reload; refused pictures and files leave the conversation; New Chat saves before clearing
* `src/gui/AiSettingsWidget.h/.cpp` - the "AI saves your file" setting
* `run_environment/graphics/tool/attach.png` (new), `resources.qrc`

#### MIDI engine & playback
* `src/midi/MidiFile.h/.cpp` - resolution of a new document; a failed write is not a save; channel assignment on load, the player's start program, program changes before their notes; song-wide data kept in the first track on load, move, removal and save, loader defaults only when the file has none
* `src/midi/MidiChannel.h/.cpp`, `src/midi/PlayerThread.cpp` - the program change in effect at a tick; program changes played before their notes

#### FFXIV tools
* `src/ai/FFXIVChannelFixer.h/.cpp`, `src/gui/FFXIVFixerDialog.cpp`, `src/gui/InstrumentChooser.h/.cpp` - the Fix X|V Channels fixes; the instrument dialog changes every program change at the start of the channel
* `src/ai/FfxivVoiceAnalyzer.cpp` - the FFXIV voice load analysis applies the program changes of a tick the same way

#### Editor & tabs
* `src/gui/MainWindow.h/.cpp` - per-document save core shared by the menu and the tools; the AI document operations; MCP status-bar line; a tab moved to the other group keeps its view; an update or theme restart keeps every tab's view and cursor in the session; the window's monitor, position and maximized state saved with the session; Fix X|V Channels result warnings and title; edit and paste track follow their track, Merge/Clone keep the song-wide data; garbled characters in the visualizer tooltip, the pitch bend range choices and a Split Channels message
* `src/gui/MatrixWidget.h/.cpp` - zoom and scroll position kept per document and restored when its tab returns; the controller lane gets every controller value in the visible time range
* `src/gui/TrackPositionFollow.h` (new) - the edit track and the paste target follow their track
* `src/gui/TrackListWidget.cpp`, `src/gui/TrackDropTarget.h` (new) - drops land at the insertion line; the first track can be moved, its context menu entries enabled
* `src/main.cpp` - the window opens where it was closed
* `src/gui/AutoUpdater.h/.cpp` - Update Now reports an update that did not start
* `CMakeLists.txt` - version 2.5.0, the new source files

#### Import / export
* `src/converter/Score/MidiToScoreExtract.cpp` - a MusicXML part's instrument from its notes' channel
* `src/converter/GuitarPro/Gp345Parser.cpp`, `src/midi/LameEncoder.cpp` - garbled characters in comments

#### Tests
* `tests/test_ai_file_naming.cpp` (new), `tests/test_chat_attachments.cpp` (new), `tests/test_document_timing.cpp` (new), `tests/test_tool_definitions.cpp`, `tests/test_conversation_store.cpp`, `tests/test_streaming_fallback.cpp`, `tests/test_ffxiv_fixer_resync.cpp`, `tests/test_midi_channel.cpp`, `tests/test_track_order.cpp` (new), `tests/test_agent_runner_state.cpp`
* `tests/CMakeLists.txt` - the new tests registered

#### Manual and docs
* `manual/midipilot-tools.html`, `manual/mcp-server.html`, `manual/midipilot.html`, `manual/midipilot-modes.html`, `manual/midipilot-settings.html`, `manual/docs-index.html`, `manual/ffxiv-channel-fixer.html`, `manual/editing-midi-files.html`, `manual/editor-and-components.html`, `manual/editor-groups.html`, `manual/playback.html`, `manual/soundfont.html`, `README.md`
* `manual/index.html`, `manual/download.html` - What's New for 2.5.0, version references

</details>

---

## [2.4.0] - 2026-09-12 - Stability Pass, Cross-Tab MidiPilot, GPT-6 Astra

### Summary
* **A stability pass across the whole editor** - more than 200 fixes for defects that were present in every release so far: crashes when closing a tab or switching the MIDI output during playback, undo steps that restored nothing after Fix X|V Channels or a track reorder, Guitar Pro and MusicXML imports that wrote wrong notes and meters, MidiPilot runs that lost their tool calls on streaming providers, and an MCP origin check that let a web page drive the editor.
* **[MidiPilot sees across tabs](https://midieditor-ai.de/midipilot-modes.html#cross-tab)** - the agent can list every open document, read another tab's overview, import whole tracks from another tab as one undoable step, and - when you explicitly ask - re-point a running agent at another tab.
* **[GPT-6 Astra works in MidiPilot](https://midieditor-ai.de/midipilot-settings.html#settings)** - OpenAI's new model needs its tool calls on the Responses API; MidiPilot routes it accordingly in both modes, knows its 1.05M context and offers its new Max reasoning effort.
* **The Agent Steps panel behaves** - it scrolls in a pane of its own below the chat instead of pushing MidiPilot off screen, follows the step that is running, and the divider can be dragged to the height you like.
* **Quitting is reliable again** - an MCP client with an open event stream could leave the editor hanging invisibly after its window had closed, a tab switch arriving during the teardown could crash it, and the GPU views cleaned up against the wrong OpenGL context. All three are fixed.
* **Files that used to lose notes now load completely** - sysex dumps split into packets, files whose sysex was written by an earlier version of this editor, and notes whose note-off sat in another track.
* **Live sessions keep one history** - every participant's edits are committed under the host's ids, so histories agree when a peer rejoins, and the host no longer re-sends its whole history after every edit.
* **Small things that add up** - Fix X|V Channels gives a renamed guitar track its program in Preserve mode, rendering options apply the moment you change them, switching auto-save off really stops it, and DPI overrides no longer survive an in-app restart after being switched off.

<details>
<summary>Full Changelog - Stability Pass, Cross-Tab MidiPilot, GPT-6 Astra</summary>

### New Features
* **[MidiPilot can see across tabs](https://midieditor-ai.de/midipilot-modes.html#cross-tab)** - new `list_documents` and `get_document_overview` tools let the AI inspect every open document (both editor groups) without leaving the one it is working on. Until now only external MCP clients could do this; asked to merge files from several tabs, the agent had to decline.
* **[Import tracks from another open tab](https://midieditor-ai.de/midipilot-modes.html#cross-tab)** - the new `import_tracks_from_document` tool copies whole tracks from another open document into the current one as one undoable step: track names preserved, ticks rescaled automatically when the two files use different resolutions, channel collisions and tempo-map differences reported up front. Dry run first - the agent shows what would arrive and applies only after confirmation. The source document is never modified.
* **[The agent can be re-pointed at another tab](https://midieditor-ai.de/midipilot-modes.html#cross-tab)** - `switch_document` re-binds a running agent to another open document when you explicitly ask for cross-tab work. The visible tab and the chat stay where they are, the switch appears as its own step and chat line, every step taken in another document is labeled with that document's name, and a run that touched several documents ends with a summary of all of them. Undo lands in the edited document's own tab. Closing a tab during a run follows the run's current target: closing the document the agent is working on stops the run; closing the tab it merely started on does not.
* MidiPilot's document tools also work while the MidiPilot panel is floating as its own window.
* MCP: the new tools are exposed to MCP clients automatically; MCP's own `list_documents` / `switch_document` behaviour is unchanged for existing clients (MCP's switch keeps activating the tab - an external client has no chat panel that needs to stay in view).
* **[GPT-6 Astra works in MidiPilot](https://midieditor-ai.de/midipilot-settings.html#settings)** - OpenAI's new model serves function tools only through its Responses API and refuses sampling parameters, so Agent Mode failed with "Function tools with reasoning_effort are not supported ... use /v1/responses". The gpt-6 family is now routed like gpt-5 (Responses API for tools in both modes, live streaming included, developer role, no temperature), its 1.05M context is known to the token budget, the model list flags it as a reasoning model, and the new **Max** reasoning effort is offered - other models are sent Extra High instead, and GPT-6 runs at Low when None is selected, since it has no None level.

### Changed
* **Live sessions record every participant's own edits as history commits** - each edit made in a LAN/WAN live session is now committed to the collaboration history on every participant under the host's commit ids (the Collaboration log and the Create PR summary therefore list the live edits, not only saves), so histories agree when a peer rejoins; and the host no longer re-sends its complete history after every edit, so long sessions no longer grow their traffic with each change.
* **Closing a tab in the second editor group stops playback** - the closing document is released, so playback is stopped once the close is confirmed; cancelling the save prompt leaves playback running.

### Bug Fixes

#### Editing & Undo

* **Selecting a key signature with seven sharps or flats crashed the editor** - the Event editor's key list stopped at six accidentals, so a legal key such as C sharp minor ran past the end of the list as soon as the event was selected, and picking the topmost minor entry silently stored a major key while the row kept showing the minor name. The list now covers seven flats to seven sharps, and the key you pick is the key that is stored.
* **Undo did not undo a track reorder in the Tracks dock** - dragging a track to a new place and pressing Ctrl+Z put the track numbers back but left the list in the dragged order, so rename and delete acted on a different track than the one clicked, lyrics and AI edits landed on the wrong track, and saving kept the reordered tracks. A drag could also push another track into the first slot, which carries the tempo and time signatures, so "Merge Track Into" and "Remove Events" became available on the tempo data while an ordinary track had them greyed out. A reorder is now undone completely, the track menus follow the new order right away, and drags that would change the first slot are refused, exactly like the Move Track menu.
* **Moving a large selection to another channel, Delete Overlaps / Delete Doubles and Glue Notes could freeze the editor for minutes** - each of them pinned one or two full channel snapshots per note in its undo entry, which meant huge memory use and, on big arrangements, a frozen window or an out-of-memory abort. They are now fast, each is a single undo step that restores exactly the previous state, and Glue Notes also restores the selection (and leaves it alone when nothing was merged).
* **Deleted notes could come back** - after "Remove Events" on a track or "Convert pitch bends to notes", the removed notes stayed selected, so the next move, navigate or quantize silently re-inserted them and corrupted the undo history. Removed notes now drop out of the selection.
* **Notes could be pushed out of range or turned inside out** - scaling a selection by a very large factor, or Equalize on a very large selection in a long file, could move notes to negative positions where they were invisible and produced a corrupt file on save; nudging a note's start forward with the Tweak tool could move it past its own end, and the inverted note vanished when the file was reopened. Positions are now clamped to the valid range and the note end moves along with the start.
* **Shortening a song cut off notes that reached past the new end** - the note-off was deleted, so the saved file contained notes that never stopped in other players; the same happened on every peer when the host shortened a shared file in a live session. Such notes are now shortened to the new end instead.
* **Pasting a tempo or time-signature change could leave a note without its end** - the note played forever in other players while the editor still showed it correctly, and notes pasted together with such a change were nudged off the position they were pasted at. Note ends and positions are now preserved.
* **Cross-instance clipboard fixes** - a corrupt or foreign clipboard buffer could crash the editor on paste (such buffers are now rejected); cancelling the close prompt cleared the clipboard, so a copied selection could no longer be pasted into a second running editor; and pasting material that was already present at the target position threw away the current selection. All three are fixed.
* **Mouse gestures that started on the piano keys or the time ruler acted on the note grid** - with the move tools, Size Change or the Tempo tool, a press outside the grid that was released inside it moved and transposed the whole selection, lengthened or shifted every selected note, or opened the tempo dialog in range mode; with the Eraser, clicking a piano key and releasing over a note erased that note. Such releases are now ignored, a resize only happens after a real edge drag and a plain Size Change click no longer creates an empty undo step, and an Eraser click that hits nothing leaves the file untouched instead of marking it as changed.
* **Grabbing an unselected note that touched a selected one dragged the old selection** - with the Standard tool, the clicked note is now selected and dragged instead.
* **Right-clicking with a selection tool active replaced the selection before the menu opened** - so the command picked from the context menu ran on the wrong events. The selection now stays untouched.
* **Lane editing fixes** - a right or middle click in the Control Change, Pitch Bend, Key/Channel Pressure or Tempo lane inserted a new event and an undo entry without any editing gesture; and drawing a tempo curve from the very start of the song added the drawn value on top of the undeletable tempo at bar 1, so both ended up in the saved file and after reloading playback could fall back to the tempo you thought you had replaced. Only the left button edits a lane now, and the tempo at bar 1 is changed in place.
* **Strum grouped chords wrongly and the controller lane hid channel 15** - Strum treated every chord that started while a longer note was still sounding as part of one huge chord, dragging later chords off their beats; chords are now grouped by when their notes start, so each chord is strummed on its own. The velocity/controller lane's channel list ended at channel 14, so data on channel 15 could not be shown or edited there; all 16 channels are now selectable.
* **Actions that changed nothing corrupted the undo history** - cancelling "Spread events" still spread the selected notes by 1 ms; cancelling the track rename dialog wiped the Redo history and marked the file as modified; a time-signature change rejected because the next meter change would not land on a downbeat left an unfinished undo step open that unrelated later edits were filed under; every automatic backup inserted an empty step, so the first Ctrl+Z after it did nothing; and a rename confirmed while an AI edit landed in the background could go missing from the undo history. None of these touch the undo history any more.
* **Convert Tempo could change the song's length** - a fractional target tempo (128.50, say) moved the notes by the exact ratio while the file was told to play at a rounded tempo, so the piece drifted out of its original length; a target outside 1-999 BPM (reachable through the AI tools) silently produced a file whose length no longer matched, or scrambled event positions; and the dialog offered "Selected tracks/channels/events" scopes from the Tools menu, where they matched nothing and "converted" zero events. The conversion now uses the tempo that is really written and says when it had to round, out-of-range requests are refused with a clear message (a tempo curve that cannot be scaled inside the range is reported instead of clamped in silence), and the selection scopes are greyed out unless the dialog was opened from the matching context menu.
* **The measure tool could act on the wrong file** - a measure range picked in one tab stayed armed after switching to another tab, where pressing Delete removed that bar number from the wrong file; and inserting measures while an AI or collaboration step switched the active document could insert them into the other document. The range is now dropped as soon as another document becomes active, and the insert is abandoned if the document changes while the dialog is open.
* **Plus smaller fixes** - a large selection made the editor stutter while moving the mouse or during playback, because the piano keyboard rescanned the whole selection for every visible key on every repaint; Undo entries showed a garbled label for tracks whose name contains a percent sign; the "Split Channels to Tracks" dialog drew an unlabelled drum-preset box over its description for tracks without a drum channel; and box selections, Standard-tool clicks, left/right selections, selection changes, discarded redo history, track menu rebuilds and the tuplet quantization dialog each leaked a little memory per use. All of that is now corrected and released.
* **Hiding or showing a channel could not be undone** - Ctrl+Z after Hide/Show channel (also Show all / Hide all) consumed the undo step, wiped the redo history and marked the file modified while the piano roll did not change. Channel visibility is now restored exactly by undo and redo.
* **A cleared keyboard shortcut came back after a restart** - clearing a shortcut on the Keybinds page looked like an unbind, but the compiled-in default was reapplied on the next start. A cleared shortcut now stays cleared.
* **Pasting leaked memory for every pasted note** - long arranging sessions with many pastes grew the editor's memory use without limit; the copies are now freed.

#### Playback & Audio

* **Switching the MIDI output port while a song was playing could crash the editor** - both the port switch in the settings dialog and a direct port change tore the audio backend or the built-in synthesizer down while playback was still sending notes to it. Playback is now stopped and notes in flight are waited for before the output is handed over, and port switches are safe during playback and MIDI Thru.
* **Output ports that could not be opened were handled badly** - on systems where the MIDI backend cannot be opened at all, the editor could crash while listing output ports; selecting a port that had vanished (an unplugged USB interface, for example) silently left the editor with no sound while still showing the built-in synthesizer as active; and turning FFXIV SoundFont Mode off could report a switch to the Windows GS synth and store that choice even though the port could not be opened, leaving playback silent on the next start. The editor now starts with MIDI output disabled and the built-in synthesizer available when the backend is missing, and a failed switch keeps the previous output and shows a warning.
* **Stopping playback immediately after starting it could freeze the editor** - a Stop issued while playback was still preparing (typical when a large file is started from the middle of the song) was swallowed, and the window stayed frozen until the song reached its end - forever while recording. Stop is now always honoured.
* **Soloing more than one channel left all but the lowest-numbered one silent** - even though their Solo buttons were lit. Every soloed channel is now audible.
* **System-exclusive messages were ignored during playback** - a GM reset or a GS/XG master-volume message at the start of a file had no effect on the built-in synth, although the same file exported to WAV or MP3 did apply it, so preview and export could sound different. Those messages now reach the synth during playback too.
* **Recording MIDI input after playing a note on the on-screen piano could store a note-off for the wrong pitch** - stray note-offs are now discarded correctly.
* **SoundFont downloads and loads could fail silently** - the download progress window closed itself at 100 percent before the transfer was actually finished, so the editor became clickable again with no completion message and a click in that gap could tear down the running download; a download that could not be written to disk (out of space, or any write error) was treated exactly like pressing Cancel; and adding a SoundFont that could not be read or decoded did nothing at all, with no explanation. The progress window now stays up until the download is really done, write failures are reported with the file path and the system error (a truncated download is never announced as saved), and fonts that fail to load are named in a warning.
* **Memory and CPU use grew steadily during long sessions** - playback allocated a small internal list about 66 times a second and never released it, and with a saved MIDI input port that was not connected the console retried every second for the whole session, re-copying its entire text on every line. The list is now reused, the port lookup stops after ten attempts, and console output is appended cheaply.
* **Renaming a drum track during playback in FFXIV SoundFont mode could crash the player** - the FFXIV drum presets are now resolved once when playback starts, so edits to track names during playback cannot affect the playing thread.

#### Files, Import & Export

* **Opening a file that could not be read could crash the editor** - a damaged auto-save backup, an import whose temporary file could not be reopened, or an .mml import while the temp folder was full or locked crashed instead of reporting the problem. The failed document is now discarded safely with an error message.
* **Malformed MIDI files could freeze or crash the editor** - a time signature with an out-of-range denominator froze the window as soon as it was drawn, crashed measure-based tools, and crashed playback when the playhead reached it; a zero or extremely small timing resolution in the header could freeze the editor and exhaust memory as soon as a quantize action was used. Such files now load with safe fallback values and behave normally.
* **Opening and re-saving could change a file** - a file containing a system-exclusive dump split into packets (as written by many hardware exporters) stopped loading at that point: every note after it was dropped with only a generic "Error in Track" line in the load log, and saving made the loss permanent. A fractional tempo (100.5 BPM, say) was also silently rounded down on save. Such files now load completely, and the exact tempo is preserved unless it is edited.
* **Edits to imported files could be lost** - closing a tab (or quitting) with an edited file imported from SID, Guitar Pro, MusicXML, MuseScore or MML and clicking "Save" overwrote the original file with MIDI data; and auto-save recovery for such files reported success but actually re-imported the unedited original, discarding the backed-up edits. The close prompt now saves as a new .mid file like Ctrl+S does and leaves the original untouched, and the backup is loaded for every file type.
* **Saving one tab could destroy another tab's auto-save backup** - saving deleted the backup of a different, still unsaved untitled tab and cancelled the pending automatic backup of every other unsaved tab; after Save As, the old file name's backup was left behind and kept offering a stale recovery every time that file was opened. Auto-save cleanup is now limited to the document that was saved, and the stale backup is removed when the save succeeds.
* **Export Audio rendered stale content and could report success on a broken file** - it rendered the last saved version of a .mid file and silently ignored unsaved edits (and marked the document as saved afterwards); an MP3 export that ran out of disk space mid-encode was reported as successful while leaving a truncated, unplayable file; and SID audio export (WAV/OGG/FLAC) failed on macOS and Linux with a misleading SoundFont or output-path error. Export now renders the current document state, a failed encode shows an error and removes the partial file, and SID export works on every platform.
* **MusicXML export wrote the wrong meter and could report success on a failed write** - exported scores carried 4/2 instead of 4/4 and packed two bars into every notated measure, and a file that could not be fully written (disk full, disconnected share) was still reported as exported. Scores now carry the correct meter and bar lengths, and a failed write shows an error and removes the incomplete file.
* **Audio export ranges were wrong at the edges** - with "Include reverb tail" switched on, exporting a selection or a bar range kept playing the notes that come after the chosen range instead of letting the last notes ring out; a custom measure range whose From value was larger than the To value produced an almost silent file and a negative size estimate. The tail is now the decay of what you exported, and a backwards range is refused.
* **Some Guitar Pro tabs crashed or froze the import** - a corrupted or maliciously crafted .gpx file could make the import allocate memory until the machine ran out; a Guitar Pro 5 file whose repeat or direction markers carried an invalid measure number crashed the editor; and a note that was very short (palm-muted plus staccato) or carried a grace note together with vibrato or a bend froze the import until it gave up. Decompression now stops at a size limit and reports the file as unreadable, invalid markers are ignored, and such notes import normally.
* **Guitar Pro tabs imported wrong notes** - tabs with more than eight tracks imported the extra tracks completely empty and could damage the import in progress; accented notes (very common in tabs) were written louder than MIDI allows, producing an out-of-spec file that other tools mis-read and notes that could go silent during playback; and grace notes in .gp3/.gp4/.gp5 tabs were far too long, silencing the note they belong to and pushing the rest of the track up to a full bar late. All of these now import correctly.
* **Guitar Pro 1 and 2 tabs and damaged files imported wrong values** - GP1/GP2 tabs written in a flat key refused to open at all and got a wrong minor key signature; an out-of-range note-duration byte or a zero or negative time-signature denominator in a damaged file produced undefined values. Such files now open with the correct key signature and fall back to valid values.
* **Files with a .gp6 extension were refused and large Guitar Pro 6/7/8 scores took minutes** - .gp6 files were reported as damaged although the format is supported, and every note and beat reference in a large score was resolved by scanning the whole file with the window unresponsive. .gp6 now imports like .gpx, and large scores import in a fraction of the time.
* **A meter change in a MuseScore file shifted everything after it** - importing a .mscz/.mscx that switches meter (4/4 to 3/4, say) still used the old bar length for the bar where the change happens, so every following bar started a beat too late and the music drifted away from its own bar grid. Bars now follow the meter that is actually in force.
* **Multi-part scores imported duplicate signatures, and corrupt durations scattered notes** - MusicXML and MuseScore files repeat the same time and key signatures in every part, and each copy was imported, so a four-part score got four identical signature events stacked at the same position (which also made the protected time signature at the very start deletable); a negative or absurdly large note duration in a corrupt MusicXML file was used as-is and mis-timed the rest of the file with no warning. Identical signatures at the same position are now imported once, and out-of-range durations are ignored.
* **Opening a file from Explorer failed for paths with umlauts, and Open recent asked to save** - a MIDI file opened from Explorer or the command line came up as an empty document when its path contained non-ASCII characters; File > Open recent asked "Save before closing?" although the recent file opens in a new tab and nothing is closed. The path now survives intact, and the misleading prompt is gone.
* **Exporting audio, cloning a tab or writing an auto-save backup could mark the document as saved** - closing it afterwards discarded every edit made since the last real save without asking, and hosting a live session on a copy did the same to the original. Temporary, backup and copy writes never clear the modified state any more.
* **Guitar Pro files with tracks on a second MIDI port imported as silent or corrupted tracks** - such tracks could also overwrite memory while importing a bent or tremolo note. They now import on a valid channel.
* **A Guitar Pro archive with an empty entry could abort the import** - a crafted or unusual .gp file whose archive lists a zero-length entry at the end of the file no longer trips the reader.
* **Opening a second file after a damaged one could misread it** - MIDI parsing kept the last running status of the previous file (or of a failed parse), so a second file whose track started with a data byte was read with the wrong event type. Every track now starts with a clean running status.
* **Sysex data was read by scanning for the end byte instead of the stored length** - a multi-packet sysex dump (a first packet without the end byte followed by continuation packets) made the rest of the track unreadable. Sysex is now read and written by its length field, continuation packets are kept as ignorable meta data so every note of such a file loads, and files whose sysex was written by an earlier version of this editor (without the length field) are recognised and load as before.
* **Guitar Pro tracks on MIDI port 2-4 imported onto shared channels** - scores with more than one port (typically nine or more tracks) mixed the instruments and pitch bends of a port-2 track with a port-1 track on the same channel. Every melodic track now gets its own channel while the 15 melodic channels last, drum tracks stay on channel 9, and only files with more than 15 melodic tracks share channels - each sharing is reported in the import log.
* **Switching auto-save off still wrote one more backup** - a backup scheduled by an earlier edit ran after the option was unticked. A pending backup is now dropped when auto-save is switched off.

#### Tabs & Editor Groups
* **The Agent Steps panel could push MidiPilot off screen** - the Steps list is pinned between the chat and the input bar, and a long agent run (90 or more steps) grew it taller than the window: the chat input and half the editor were shoved out of view until the window was resized or the list collapsed. The list now scrolls inside a pane of its own below the chat, follows the step that is running, and the divider between chat and pane can be dragged - the height you choose is remembered for later runs.
* **Closing the second editor group, or its last tab, while playback was running could crash the editor** - playback is now stopped before those documents are closed.
* **With a split editor during a live collaboration session, the second pane could edit the wrong document** - drawing or dragging in the pane silently changed the other pane's document and left no undo entry, and its right-click menu listed that pane's own tracks and channels but applied the chosen command to the session document, which could assign notes to a non-existent track and crash the editor on the next repaint. A pane now only accepts tool input and opens its menu while it is the active editing target.
* **Closing a tab in the unfocused second group silently made that group's document active** - so the next edit made in the focused pane went into the wrong file. The focused group's document now stays active.
* **Reopening the previous session lost the second editor group** - when the first group had no saved files left, the entire second group was discarded, and a file deleted between sessions could restore the wrong tab as the active one. Both groups are now restored and the active tab is remembered by file.
* **Opening a file or returning to a tab could scroll the piano roll to the wrong octave** - or fall back to the default range, because the previously shown document's visible range decided where to scroll. The view now scrolls to the notes of the file it is showing.
* **The second editor group did not follow the first** - the raster chosen under View > Raster only applied to the first group, so the second kept drawing and magnet-snapping to a quarter-note grid; and making a song longer in the second pane did not extend that pane's scroll range, so the new end of the song could not be reached until the window was resized. Both groups now honour the raster, and the scroll range grows with the song.
* **Editing a document in a background tab marked the active tab as modified** - an edit made by MidiPilot or an MCP tool in another tab put the modified marker on the active, already-saved tab's title. The marker now only reflects the active document.
* **Splitting, collapsing and switching tabs slowly cost memory and speed** - closing a group leaked its render buffer and event lists, and every tab switch stacked up another refresh connection in the Channels panel, so each edit got slower the longer a session ran. The memory is now released and the panel re-binds cleanly on each switch.
* **A crashed editor could freeze copy and paste in every other running editor** - the shared clipboard lock had no timeout, so a crash or kill in the middle of a copy left every other instance blocked on its next Copy or Paste until all of them were closed. The lock now waits at most two seconds and then falls back to the local clipboard, and a lock left behind by a crashed editor is cleared automatically.
* **After Split, the file moved into the new group could appear without its tab** - the new group's tab strip was filled before it had been laid out once, so its first tab could stay unpainted. The strip is now re-synced as soon as it is on screen.
* **Switching Sync on threw the left view back to the start of the song** - so did Play while the right pane was focused: binding the left view again to the document it was already showing reset its zoom and scroll position, and the place you wanted to play from had to be found again every time. A view now keeps its position when it is bound again to the same document, and switching Sync on gives the right pane the left view's zoom and position, so both show the same passage from the first moment.

#### MidiPilot & MCP

* **The MCP server accepted requests from pages with a "null" origin** - a sandboxed frame, a data: document or a downloaded HTML file could read the session id and drive the editing tools when no auth token was set, because every such request was answered with permissive cross-origin headers. Such origins are now rejected, and cross-origin headers are only ever sent back to a validated localhost origin.
* **Agent runs on streaming providers could stop applying edits after the first tool round** - with OpenRouter, Ollama, custom endpoints and non-GPT-5 OpenAI models, the model's tool calls from the second turn on were discarded, so the run reported success without changing anything, or wasted a full generation on a bogus "Streaming failed (empty stream)" retry that then disabled streaming for the rest of the session. Endpoints and reverse proxies that end their stream lines with Windows-style line breaks produced the same empty answer, a second billed request, and streaming staying off for the session. Every turn and every line ending is now read correctly.
* **Parallel tool calls could be merged or fanned out wrongly** - with Ollama and other OpenAI-compatible backends that report the same index for every tool call, two calls in one turn were merged into a single call with corrupted arguments, so the first edit was lost and the run failed with a tool-argument parse error; for GPT-5.5 the sequential-tool-call and low-reasoning-effort policy was applied only with streaming switched off, so the default configuration still let the model fan out into multiple incomplete tool calls at high reasoning effort. Parallel calls are now kept apart, and the policy applies on the streaming path as well.
* **Notes moved to another track by MidiPilot could vanish after saving** - the move-to-track chat command and the move_events_to_track tool moved only the note-on half of each note and left the note-off on the old track; the file saved a split note that was dropped on reload, and muting either track produced a hanging note. Both halves of a note now move together, and undo restores both.
* **Deleting a conversation in the history popup and then typing in its search box could crash the editor** - the filter now ignores deleted rows, and a date group whose last conversation was deleted disappears right away.
* **A retry left over from a failed or stopped request could fire into the wrong chat** - when MidiPilot retried a failed request on its own, starting a New Chat, opening a conversation from the history, or stopping and immediately sending a new prompt did not cancel the pending retry: it sent its message into the chat that was now on screen and applied its edits to the previously active file, or aborted the new run with "A request is already in progress". A superseded retry could also make a later Stop report "request was stopped" to the playability workbench, which latched that as its analysis result. Pending retries are now discarded in all of these cases, and Stop only reports a stop when something was really running.
* **Changing the provider or model while MidiPilot was working sent the rest of the run somewhere else** - the footer's provider, model, thinking-effort and refresh controls stayed usable during a request, and picking a different entry mid-run re-pointed the remaining steps at another model or endpoint, which could end the run with an error after part of its edits had already been applied. Those controls are now locked for the duration of a request and unlock again when it ends.
* **Working across tabs could stop a run** - switching to a tab whose saved AI preset used a different MidiPilot mode cancelled the running request (and, with no run active, popped up a "Start a new conversation?" question in the middle of the tab switch); and writing identical material into a second tab was refused, stopping the run with a message that the model was repeating itself. A file's preset no longer touches the mode, provider, model or FFXIV setting while a request is running, and the repeat guard now tracks which document a write targets, so duplicating content across tabs works.
* **With a small context window the model could repeat the previous instruction instead of the new one** - when the history did not fit the model's context, the trimming could drop the message you had just sent (and the notice that history was trimmed), so the earlier request was executed again. The newest message is now always kept and the trimming notice is always shown.
* **After stopping a Gemini request, the next one that stalled would hang silently** - no error, no retry, spinner running forever. Stopping a request no longer suppresses the timeout of the following one.
* **The AI's view of the file could report a wrong tempo or time signature** - 120 BPM was reported even when the file had a different tempo if a non-tempo event sat on the tempo channel, and an out-of-range time-signature denominator produced a nonsensical meter. The real tempo is now reported, and the denominator is clamped to a valid value.
* **AI tool edits had wrong side effects** - tempo, time-signature, key-signature and text events inserted through the AI tools without an explicit channel were placed on a voice channel, so the editor and playback ignored them until the file was saved and reloaded; and setup_channel_pattern on a file without FFXIV instrument names (or without tracks) cleared the Redo history and marked the untouched file as modified. Such events now land on their meta channel and take effect immediately, and a fix that changes nothing leaves undo, redo and the modified state alone.
* **The Agent Steps card landed inside the reply, and the step-limit question could contradict a cancelled run** - after a run finished, the collapsible steps list was inserted between the reply's timestamp and its text; and if a run was cancelled (Stop, or closing its tab) while the "step limit reached" dialog was still on screen, answering it added another assistant message and another history entry on top of the cancellation. The steps card now always sits under the finished reply, for successful and for failed runs, and the dialog's answer is ignored when its run is already over.
* **MidiPilot Settings fixes** - pressing Test connection immediately put the tested provider, endpoint, API key and model into use, even if the page was then closed with Cancel; refreshing the model list could replace the selected model with the label shown in the list (an Ollama entry with its size badge, an OpenRouter display name), which was then saved as the model name and made every request fail with "model not found"; refreshing the list for a Custom or Ollama endpoint entered without "http://" failed with a protocol error although chat with the same endpoint worked; and a failed save in the System Prompt Editor (read-only or full location) could permanently lose the existing custom prompts. A test now leaves the saved configuration untouched until the page is confirmed, the refresh keeps the model itself and accepts the address in the same forms the chat client does, and the previous prompt file stays untouched unless the new content was written successfully.
* **Closing the editor while an MCP client switched tabs could crash it** - the MCP server stayed reachable while the editor views were already being torn down, so a `switch_document` (or a tab click still queued) arriving in that moment addressed a view that no longer existed. The server and a running MidiPilot request are now stopped before the teardown, and tab activation is refused once closing has begun.
* **Quitting, or switching the MCP server off, while an MCP client kept its event stream open could hang the editor** - closing that stream re-entered the server's own session lock, so the editor sat there as an invisible process that never finished exiting (its MCP port still open) or froze when the server was disabled on the settings page; a session ending or expiring with a live stream did the same. Session bookkeeping now never closes a connection while locked.

#### FFXIV Tools

* **Undo after Fix X|V Channels did not fully undo the fix** - after a Tier 2 (Rebuild) run, Ctrl+Z put the notes back on their original channels in the editor, but the notes themselves still carried the new channel number (saving wrote the change you had just undone, Delete on such a note did nothing, and moving it could show it on two channels at once), and every velocity stayed at 127 on every channel, so the original dynamics were gone and written into the file on the next save. Pressing Esc, or letting an AI or collaboration step run while the progress bar was visible, could even leave the fix without any undo entry, so Ctrl+Z undid something else. The fix is now always a single undoable step that restores channels, program changes and velocities completely.
* **Fix X|V Channels could rename a guitar track differently on each app start** - when a guitar track's first two notes started on the same tick on two different guitar channels, which variant name the track was given, and where the variant switch program changes landed, depended on ordering that changes with every program start, so running the fixer on the same file twice could produce two different in-game performances. The choice is now deterministic: the lowest channel number wins.
* **The Fix X|V Channels result dialog garbled track names** - names containing "<", "&" or a "%" followed by a digit were shown mangled; they are now shown exactly as they are.
* **The note-rate check missed most real hotspots** - it only flagged passages above roughly 60 notes per second, so runs between 15 and 56 notes per second were reported as within the cap. Hotspots now appear as soon as a channel exceeds the 14 notes/sec ceiling within the 250 ms window.
* **The voice gauge and voice lane could show stale or blank data** - with more than one file open, turning the Voice Limiter off and on again left all but one document's gauge and lane blank (a misleading 0 of 16 voices); after a tab switch the voice-load lane could briefly draw the previous tab's visible-track curve on top of the new document; and the gauge copied the entire voice analysis on every repaint, causing stutter while playing back large arrangements. Every open document is now re-analysed, the lane draws the right document, and the lookup no longer copies.
* **Auto-Fit Voice Load lagged and lost track of the document** - the per-track eye buttons could fall out of step with the editor after an undo, so the next click did nothing except add an empty undo step; and dragging the thinning-intensity slider on a large arrangement stalled the dialog and the piano roll because the whole file was re-analysed for every intermediate value. The buttons now follow the document, and the preview keeps up with the drag and settles on the value you release.
* **A right-click action in the Playability workbench could act on notes from an outdated report** - if an AI or MCP edit finished while the menu was open, the chosen action could re-select notes that were already deleted. The action is now dropped and can simply be repeated on the refreshed list.
* **FFXIV SoundFont Equalizer fixes** - saving a preset with a slash in its name created a phantom preset that reset the mixer to defaults when selected (such names are now refused with a clear message, and leftover phantom entries are no longer listed); cancelling the equalizer after deleting the active preset reset the live mixer to the built-in defaults instead of restoring the gains from before the dialog was opened; and ticking or unticking an FFXIV SoundFont in the list left the "Open FFXIV SoundFont Equalizer..." button greyed out (or wrongly clickable) until the FFXIV mode checkbox was toggled by hand. The button now follows the mode straight away.
* **Undo of Fix X|V Channels could be split in two** - a MidiPilot or MCP step arriving while the fixer's progress dialog was open could run in the middle of the fix, so Ctrl+Z afterwards undid only part of it. The progress dialog no longer lets other work run while the fix is in progress.
* **Fix X|V Channels (Preserve) left a renamed guitar track on the piano sound** - a track renamed from another instrument to a guitar variant (for example Viola to ElectricGuitarOverdriven) kept its channel, but Preserve removed the channel's old program change and inserted no guitar program, so the editor played the track with program 0 (Acoustic Grand Piano) until the first variant switch. Preserve now gives such a channel the program of the track's own variant and reports it in the result, and the analysis dialog lists guitar tracks whose channel has no guitar program yet. An empty guitar track parked on another instrument's channel no longer strips that channel's program either. Files that were already configured are unaffected.
* **Fix X|V Channels now checks that the file is an FFXIV MIDI before it runs** - a single track renamed to an FFXIV instrument no longer lets Rebuild loose on a General MIDI file. Tracks that carry notes but are not named after an FFXIV instrument are listed in the warning so you can rename them first; tracks without notes are ignored, and a GM drum track on the percussion channel (CH9) is still accepted. Rebuild is only offered while every melodic note track sits within the first 16 tracks (MIDI has 16 channels); larger files can still use Preserve. The fixer dialog shows the note-track counts, and the MidiPilot/MCP setup_channel_pattern tool reports the same reason instead of running.

#### Collaboration

* **A Show mode viewer could forge the presenter's identity** - by faking the sender of its messages, a viewer could edit the shared file or control everyone's playback and view. The host now checks the sender against its actual connection.
* **Several crashes around session teardown** - closing a document while a WAN session was retrying its connection, closing the Settings dialog while a WAN connection test was still running, and leaving a LAN live session with several peers connected (which could also skip disconnecting some of them) could each crash the editor. All of these now tear down cleanly.
* **Joining a session with a file transfer could damage the file you already had open** - the host's document could silently modify or truncate your own file while the Yes/No prompt was still showing. Your own file is now left untouched, and the host's edits are applied to the shared file after you accept.
* **Synced edits could corrupt a peer's file** - deleting one of several events stacked at the same tick (program changes from a Guitar Pro import, for example) synced as a chain of spurious edits that could corrupt peers or PR merges; and a PR or live-sync edit whose replacement event was rejected (unsupported type, out-of-range channel or track) deleted the original event from your file. Stacked deletions now sync as a single removal, and a rejected replacement leaves the original in place.
* **Rejoining with offline edits did not work** - when a collaborator rejoined with edits made while offline, the host waited forever for their changes and the merge dialog never appeared; the merge dialog could also list commits the host already had when a file was saved, undone and saved again to an identical state. The returning peer now sends its history, and only genuinely new commits are offered.
* **Create PR could stamp the wrong name and freeze while typing** - creating a PR right after merging someone else's put their name on it, including the bundle file name and the Discord message; a PR merge that did not change the saved file left the next unrelated save attributed to the PR author in the history; and every keystroke in the message field re-collected the entire unshared history and re-compressed the whole bundle, so in a long session the dialog stalled for seconds at a time. A PR and a save are now always attributed to the person who made them, and the summary refreshes as soon as you pause typing.
* **Discord webhook posts could fail or expose the webhook secret** - when a post failed, the error shown in the Create PR dialog contained the complete webhook URL including its token; over-long PR messages were rejected outright; and a display name with quotes, slashes or semicolons could produce a garbled attachment name or a rejected post. The error now names only the server and the HTTP status, messages are shortened to the length Discord accepts, and those characters are replaced in the attachment name.
* **Joining a LAN session could fail or multiply connections** - a host display name containing a "|" character made the session impossible to find (its announcement was discarded as a code mismatch), and a dialog appearing while switching to the shared file could open several connections to the host at once, making the peer list flicker and multiplying the sync traffic. Joiners now find the session whatever the name contains, the name is shown correctly, and only one connection is opened.
* **Silent and clock-shifted peers were mishandled** - a peer that connected but never sent anything (laptop asleep, Wi-Fi lost right after joining) stayed in the host's peer list for the rest of the session; chat messages could be dropped for several minutes after a peer's system clock changed, while the anti-spam limit could be bypassed entirely. Dead connections are now dropped after 30 seconds like any other silent peer, and the chat limit is measured by the host itself, so it is reliable and no longer punishes clock corrections.
* **Cancelling session dialogs did not stop what they had started** - closing the host's Returning peer prompt with Escape or the window close button left the rejoining peer waiting forever; closing the Join WAN Live Session window mid-attempt kept the connection attempt alive in the background; cancelling Join LAN Live Session while it was still searching left the client listening, so a host starting later with the same code could silently attach a live session to the document; and pressing OK in Settings while a WAN "Test connection" was still running could silently revert the rendezvous URL to its previous value once the test finished. All of these now cancel or complete properly, and the test no longer writes the built-in default URL into the settings as an explicit override.
* **Read-only views were not fully read-only** - while viewing a live session in Show mode, the second editor pane (Compare View / Split) could still be opened and edited and the tab-tools toolbar could open new tabs during a locked session; the piano-roll right-click menu also stayed active in a Show mode viewer or the synced compare pane and could still delete, transpose, quantize or rewrite the tempo map. The viewer lock and the session tab lock now cover the second pane, the Compare View menu entry, the tab-tools toolbar and the context menu.
* **Ending a session while a returning peer's merge was pending could crash the host** - the merge dialog kept pointing at a peer that no longer existed; peers are now cleaned up when the session ends, and a merge after teardown is refused with a message instead of silently applying nothing.
* **Switching tabs no longer ends a live session** - any tab switch on the host or on a joined peer tore the LAN/WAN session down, dropping every peer and the pairing code. The session now stays bound to the document it was started on: peer edits, commit ids and the collaboration sidecar keep going to that document, and the session ends only when that document is closed.

#### Settings & Appearance

* **An update could leave the installation without a program to start** - an update package with an unexpected folder layout, or an executable a virus scanner blocked from being copied, left nothing to launch; leftover backup files in the program's subfolders were also never cleaned up and kept adding dead weight to the installation. The updater now finds the program inside the package, checks it really arrived, puts the previous version back if it did not, and removes its own leftover backups from the whole installation - a user's own .bak files below the program folder are left alone.
* **The "Update available" dialog could ignore or misread your choice** - "Update Now" could do nothing, and after a cancelled or failed download a later "After Exit" choice could be overridden so the app restarted immediately mid-session. The most recent choice is now always the one applied.
* **Custom controller and program names could be lost** - pressing "Clear" on the Instrument Definitions page also dropped every name given on the Control Change page, and OK wrote that loss to disk; program names renamed in a definition section whose header contains a slash (such as "Roland/GS") were gone after the next start. Clear now only drops the loaded definition file and its program names, and such sections survive a restart.
* **Some settings could not be cleared or broke silently in a damaged settings file** - clearing the start command in the additional MIDI settings had no effect, so the previous command was launched again on every start; a damaged or empty ticks-per-quarter or metronome-loudness entry in the settings file left newly created files with an invalid timing resolution and muted the metronome. The start command can now be switched off, and invalid values fall back to their defaults.
* **Application Style could disagree with what was saved** - switching styles quickly (mouse wheel or arrow keys over the style list) could silently drop the choice, so the list, the rendered style and the saved setting disagreed; and cancelling a theme change left the style dropdown enabled or greyed out for the theme you had just rejected. The selected style is now always the one applied and saved, and the dropdown follows the theme that is actually active.
* **Color presets and the color picker did not do what you chose** - after using a preset and switching back to "Default", the colors stayed pinned to one theme's defaults and no longer followed later Light/Dark theme changes; track 16 (and 33, 50, ...) kept its old color when a preset was applied; and clicking a channel or track color a second time opened the picker on the previous color, so simply confirming it silently reverted the color you had just chosen. "Default" now hands the colors back to the theme, presets recolor every slot, and the picker opens on the color currently in use.
* **Customize Toolbar was slow and hid several actions** - ticking an action on or off rebuilt the toolbar and wrote the settings file several times over (once more for every layout switch made while the dialog was open), causing stalls and flicker; and with the default double-row layout, Paste, Transpose Selection, Transpose Up/Down, Size Change and Glue Notes (All Channels) were missing from both row lists, so they could not be put on the toolbar at all, and enabling them in single-row mode lost them again after switching back. Each change is now applied exactly once, and every action is offered in both layouts.
* **Settings dialog housekeeping** - each time the dialog was opened it was rebuilt from scratch while the old one was only hidden, so a long session accumulated hidden copies of every settings page; and leaving the Keybinds page with a duplicate shortcut assigned jumped the category list to the new category while the panel stayed on Keybinds, and clicking that category again did nothing. The dialog is now released when it is closed, and the selection stays on the page that is actually shown.
* **Quitting with GPU acceleration on could log OpenGL errors and leave GPU resources behind** - the editor views released their resources against whatever OpenGL context happened to be current, and the teardown re-parented them first, which had already destroyed their own context. They now clean up on their own context, also when Qt recreates it.
* **Rendering options only took effect when the settings dialog was closed with its Close button** - anti-aliasing, smooth pixmap transforms and hardware smooth transforms were saved at once, but the editor kept drawing with the old values until the dialog was closed with Close (Esc or the window's X left them stale), and the MSAA level looked like a live option although it can only change on the next start. The options now apply the moment they are changed, and MSAA says that it applies on restart.
* **Switching "Ignore system UI scaling" (or the font and rounded-scaling options) off did not take effect after an in-app restart** - the restart after a theme change and the relaunch after an update inherited the scaling overrides of the previous instance, so the editor stayed unscaled until it was started fresh from the Explorer; a scaling value configured outside the editor was also lost once the option had been used. The inherited overrides are now undone on start, and an external value is put back.

#### Lyrics

* **Importing, exporting or clearing many lyrics froze the editor** - every imported line cloned the whole lyric list into the undo step, and "Export Lyrics to MIDI" and "Clear All Lyrics" rebuilt the undo entry once per lyric event, so a few thousand lines or syllables blocked the interface for seconds and could exhaust memory; lyrics beyond 99:59 in a long piece were also silently lost when an exported .lrc file was imported again. Import, export and clear are now a single undo step each and finish immediately, and three-digit minute timestamps import correctly.
* **Lyric edits could silently throw away the redo history** - resizing a lyric block, and editing or moving one that has no lyric event behind it, opened an undo step that recorded nothing: the step vanished again, but the redo history was already gone. Those edits no longer touch the undo history (the file is still marked as changed).
* **Dragging lyric blocks broke "Merge with Next" and exports** - a drag left the block list out of time order, so "Merge with Next" could destroy the wrong phrase and SRT/LRC exports could write descending timestamps. Blocks are now re-sorted when the drag ends, and the selection follows the blocks to their new positions.
* **Lyric import could land in the wrong document** - importing or syncing lyrics while an AI step switched tabs underneath the dialog could place lyrics at positions computed from the wrong document. The import now stays bound to the document it was started on.
* **Sync Lyrics lost its Play state after a seek** - seeking on the timeline during playback left the dialog showing "Stopped" with the Stop button disabled although audio kept playing, and Space taps were ignored until Play was pressed again. Seeking now keeps the dialog in step with playback.
* **Lyric Settings were never saved** - artist, title, album, lyrics-by and offset entered in the lyric editor were lost when the file was closed and did not mark the file as modified. They are now stored in the MIDI file, survive save and reload, and can be undone.

### Files Modified
* `src/ai/ToolDefinitions.h/.cpp` - three new core document tools (list, overview, import with dry run/tick rescaling/collision report) and the opt-in `switch_document` definition; main-window resolution that survives a floating MidiPilot dock
* `src/ai/AgentRunner.h/.cpp` - `switch_document` interception with atomic re-bind, per-document step labels, working-state facts for the document tools
* `src/ai/EditorContext.cpp` - the agent's default rule: work on the current document, switch only on explicit request
* `src/ai/McpServer.cpp` - `list_documents` served by the core definition (identical behaviour); MCP-only `switch_document` append unchanged
* `src/gui/MainWindow.h/.cpp`, `src/gui/MidiPilotWidget.h/.cpp` - document lookup by list index, run re-bind bookkeeping, "Switched to" chat line, multi-document run summary, per-document undo labels; the agent Steps list lives in a height-capped scroll area that follows the active step
* `tests/test_tool_definitions.cpp`, `tests/test_agent_runner_state.cpp` - contract cases for the four tools (strict schemas, opt-in gate, runtime-handled guard) and working-state cases (re-bind fact, dry-run summary survival)
* `manual/midipilot-tools.html`, `manual/mcp-server.html`, `manual/midipilot.html`, `manual/midipilot-modes.html`, `manual/editor-groups.html`, `manual/docs-index.html`, `README.md` - the four tools documented, tool counts updated, the MidiPilot-vs-MCP switch difference explained

#### MIDI engine & playback
* `src/midi/FfxivEqualizerService.cpp` - 1 fix (settings/persistence)
* `src/midi/FluidSynthEngine.cpp` - 2 fixes (logic)
* `src/midi/InstrumentDefinitions.h/.cpp` - 2 fixes (settings/persistence)
* `src/midi/LameEncoder.cpp` - 1 fix (settings/persistence)
* `src/midi/LyricManager.h/.cpp` - 3 fixes (undo, resource leaks)
* `src/midi/Metronome.cpp` - 1 fix (crash)
* `src/midi/MidiChannel.cpp` - supporting change for a cross-file fix
* `src/midi/MidiFile.h/.cpp` - 7 fixes (memory safety, settings/persistence, logic, resource leaks)
* `src/midi/MidiInput.cpp` - supporting change for a cross-file fix
* `src/midi/MidiOutput.h/.cpp` - 4 fixes (object lifetime, crash, state handling, thread safety)
* `src/midi/PlayerThread.h/.cpp` - 2 fixes (thread safety, resource leaks)
* `src/midi/SidAudioPlayer.cpp` - 1 fix (robustness)

#### MIDI events
* `src/MidiEvent/MidiEvent.h/.cpp` - 1 fix (logic)
* `src/MidiEvent/OffEvent.cpp` - 1 fix (state handling)
* `src/MidiEvent/SysExEvent.cpp` - supporting change for a cross-file fix
* `src/MidiEvent/TempoChangeEvent.h/.cpp` - 1 fix (settings/persistence)
* `src/MidiEvent/TimeSignatureEvent.cpp` - 1 fix (crash)

#### Undo protocol
* `src/protocol/ProtocolItem.h/.cpp` - 1 fix (resource leaks)
* `src/protocol/ProtocolStep.h/.cpp` - supporting change for a cross-file fix

#### Editor tools
* `src/tool/DeleteOverlapsTool.h/.cpp` - 1 fix (resource leaks)
* `src/tool/EraserTool.h/.cpp` - 2 fixes (state handling)
* `src/tool/EventMoveTool.cpp` - 1 fix (state handling)
* `src/tool/EventTool.h/.cpp` - 4 fixes (settings/persistence, logic, undo, memory safety)
* `src/tool/GlueTool.h/.cpp` - 2 fixes (resource leaks, undo)
* `src/tool/MeasureTool.h/.cpp` - 2 fixes (state handling)
* `src/tool/SelectTool.h/.cpp` - 2 fixes (state handling, resource leaks)
* `src/tool/SharedClipboard.h/.cpp` - 1 fix (security)
* `src/tool/SizeChangeTool.cpp` - 1 fix (state handling)
* `src/tool/StandardTool.cpp` - 1 fix (logic)
* `src/tool/StrummerTool.cpp` - 1 fix (logic)
* `src/tool/TempoTool.cpp` - 1 fix (logic)
* `src/tool/Tool.cpp` - 1 fix (memory safety)

#### MidiPilot / MCP / FFXIV analysis
* `src/ai/AgentRunner.h/.cpp` - 2 fixes (object lifetime, state handling)
* `src/ai/AiClient.h/.cpp` - 5 fixes (state handling, logic)
* `src/ai/EditorContext.cpp` - 2 fixes (logic, undefined behaviour)
* `src/ai/FFXIVChannelFixer.h/.cpp` - 3 fixes (undo, logic)
* `src/ai/FfxivVoiceAnalyzer.h/.cpp` - 2 fixes (resource leaks, state handling)
* `src/ai/FfxivVoiceLoadCore.cpp` - 1 fix (logic)
* `src/ai/McpServer.h/.cpp` - 1 fix (security)
* `src/ai/MidiEventSerializer.cpp` - 1 fix (settings/persistence)
* `src/ai/ModelListFetcher.cpp` - 1 fix (logic)
* `src/ai/ToolDefinitions.cpp` - 1 fix (undo)

#### Collaboration
* `src/collab/CollabService.h/.cpp` - 1 fix (state handling)
* `src/collab/HistoryReconciliation.cpp` - 1 fix (logic)
* `src/collab/LanDiscovery.cpp` - 2 fixes (logic)
* `src/collab/LanLiveSession.h/.cpp` - 9 fixes (resource leaks, object lifetime, state handling, security, logic)
* `src/collab/LanTransport.cpp` - 1 fix (object lifetime)
* `src/collab/MidiDiff.cpp` - 1 fix (logic)
* `src/collab/PrApply.cpp` - 1 fix (logic)
* `src/collab/RtcRendezvousClient.cpp` - 1 fix (resource leaks)
* `src/collab/WanConnectionTest.cpp` - 1 fix (object lifetime)
* `src/collab/WebRtcLiveServer.cpp` - 1 fix (object lifetime)
* `src/collab/WebRtcSmokeTest.cpp` - 1 fix (logic)
* `src/collab/WebhookClient.cpp` - 2 fixes (security)

#### Collaboration UI
* `src/gui/collab/CollabSettingsWidget.h/.cpp` - 1 fix (settings/persistence)
* `src/gui/collab/LanLiveJoinDialog.h/.cpp` - 1 fix (resource leaks)
* `src/gui/collab/PrCreateDialog.h/.cpp` - 2 fixes (logic)
* `src/gui/collab/ReturningPeerDialog.h/.cpp` - 1 fix (state handling)
* `src/gui/collab/WebRtcJoinDialog.h/.cpp` - 1 fix (resource leaks)

#### Import / export
* `src/converter/GuitarPro/Gp12Parser.cpp` - 1 fix (undefined behaviour)
* `src/converter/GuitarPro/Gp345Parser.cpp` - 1 fix (memory safety)
* `src/converter/GuitarPro/Gp678Parser.h/.cpp` - 2 fixes (resource leaks, robustness)
* `src/converter/GuitarPro/GpBinaryReader.cpp` - supporting change for a cross-file fix
* `src/converter/GuitarPro/GpImporter.cpp` - 1 fix (logic)
* `src/converter/GuitarPro/GpMidiExport.cpp` - 2 fixes (logic, undefined behaviour)
* `src/converter/GuitarPro/GpToNative.cpp` - 5 fixes (resource leaks, memory safety, logic)
* `src/converter/GuitarPro/GpUnzip.cpp` - 1 fix (undefined behaviour)
* `src/converter/LrcExporter.cpp` - 1 fix (settings/persistence)
* `src/converter/MML/MmlImporter.cpp` - 1 fix (crash)
* `src/converter/MusicXml/MsczImporter.cpp` - 2 fixes (logic)
* `src/converter/MusicXml/MusicXmlImporter.cpp` - 2 fixes (logic)
* `src/converter/Score/MidiToScoreExtract.cpp` - 1 fix (logic)
* `src/converter/TempoConversionService.cpp` - 2 fixes (logic)

#### GUI
* `src/gui/AiSettingsWidget.cpp` - 2 fixes (settings/persistence, state handling)
* `src/gui/Appearance.cpp` - 4 fixes (settings/persistence, state handling, logic)
* `src/gui/AppearanceSettingsWidget.h/.cpp` - 2 fixes (state handling)
* `src/gui/AutoFitVoiceLoadDialog.h/.cpp` - 2 fixes (state handling, thread safety)
* `src/gui/AutoUpdater.cpp` - 2 fixes (state handling, resource leaks)
* `src/gui/ChannelListWidget.cpp` - 1 fix (resource leaks)
* `src/gui/DownloadSoundFontDialog.h/.cpp` - 2 fixes (state handling, logic)
* `src/gui/EventWidget.cpp` - 2 fixes (crash, logic)
* `src/gui/ExportDialog.cpp` - 1 fix (logic)
* `src/gui/FfxivEqualizerDialog.cpp` - 1 fix (state handling)
* `src/gui/FfxivPlayabilityDialog.h/.cpp` - 1 fix (state handling)
* `src/gui/FfxivSoundFontHelper.cpp` - 1 fix (settings/persistence)
* `src/gui/FfxivVoiceLaneWidget.cpp` - 1 fix (state handling)
* `src/gui/KeybindsSettingsWidget.cpp` - supporting change for a cross-file fix
* `src/gui/LayoutSettingsWidget.cpp` - 4 fixes (state handling, resource leaks, logic)
* `src/gui/LyricSyncDialog.h/.cpp` - 1 fix (thread safety)
* `src/gui/LyricTimelineWidget.cpp` - 4 fixes (state handling, undo, settings/persistence)
* `src/gui/MainWindow.h/.cpp` - 34 fixes (settings/persistence, logic, state handling, object lifetime, undo, robustness, resource leaks)
* `src/gui/MatrixWidget.h/.cpp` - 7 fixes (resource leaks, crash, undefined behaviour, state handling)
* `src/gui/MidiPilotWidget.h/.cpp` - 10 fixes (state handling, logic, object lifetime)
* `src/gui/MidiSettingsWidget.cpp` - 4 fixes (thread safety, settings/persistence, logic, state handling)
* `src/gui/MiscWidget.cpp` - 2 fixes (logic, settings/persistence)
* `src/gui/SettingsDialog.cpp` - 4 fixes (resource leaks, state handling)
* `src/gui/SplitChannelsDialog.cpp` - 1 fix (robustness)
* `src/gui/SystemPromptDialog.cpp` - 1 fix (settings/persistence)
* `src/gui/TempoConversionDialog.cpp` - 1 fix (logic)
* `src/gui/TimeSignatureDialog.cpp` - 1 fix (undo)
* `src/gui/TrackListWidget.cpp` - 2 fixes (logic, undo)
* `src/gui/TweakTarget.cpp` - 1 fix (logic)

#### App core
* `src/Terminal.h/.cpp` - 1 fix (resource leaks)
* `src/main.cpp` - 1 fix (logic)

#### System & performance review (2026-09-06)
* `src/gui/MainWindow.h/.cpp`, `src/ai/McpServer.h/.cpp` - shutdown state: MCP server and MidiPilot request stopped before the teardown, tab activation refused once closing began, tolerant primary-view binding, client sockets dropped on stop
* `src/ai/McpSessionTable.h/.cpp` (new) - the MCP session bookkeeping, which never closes or writes a socket while holding its lock
* `src/gui/AutoSaveScheduler.h/.cpp` (new) - the auto-save debounce, re-reading its setting when it fires
* `src/DpiEnvOverrides.h/.cpp` (new), `src/main.cpp` - inherited scaling overrides restored before the current settings are applied
* `src/gui/PerformanceSettingsWidget.cpp` - MSAA marked as a restart option; the other rendering hints applied live through `MainWindow::updateRenderingMode()`
* `tests/test_shutdown_guards.cpp`, `tests/test_auto_save_scheduler.cpp`, `tests/test_dpi_env_overrides.cpp`, `tests/test_mcp_session_table.cpp` (new)
* `manual/setup.html` - which rendering options apply at once and which on the next start
* `src/gui/OpenGLPaintWidget.h/.cpp`, `src/gui/MainWindow.cpp` - the GPU views release their resources on their own OpenGL context (aboutToBeDestroyed + destructor), no re-parenting before the teardown

#### MidiPilot and editor groups (2026-09-07)
* `src/ai/AiClient.h/.cpp`, `src/ai/ModelListFetcher.h/.cpp`, `src/gui/AiSettingsWidget.cpp` - GPT-6 Astra: family predicates for the Responses-API transport, the reasoning family and the effort clamp; 1.05M context; "Max" effort in both combos
* `src/gui/MidiPilotWidget.h/.cpp` - the Agent Steps pane in a draggable splitter with a grip mark, following the running step, height remembered; "Max" effort in the footer
* `src/gui/MatrixWidget.h/.cpp`, `src/gui/MainWindow.cpp` - a view keeps zoom and position when it is bound again to the same document; Sync gives the right pane the left view's zoom and position
* `tests/test_streaming_fallback.cpp`, `tests/test_model_list_fetcher.cpp` - GPT-6 family cases
* `manual/midipilot-settings.html`, `manual/midipilot.html`, `manual/midipilot-modes.html` - reasoning effort levels, the resizable steps pane

</details>

---

## [2.3.0] - 2026-08-26 - Thin Tempo Map, Tempo Performance, Provider Profiles

### Summary
* **Files with a dense tempo map no longer freeze the editor** - a song carrying thousands of tempo changes took about ten seconds to start playing and dragged while scrolling; timing lookups no longer scale with the size of the tempo map (TEMPOMAP-PERF-001, Phase 48).
* **[Thin Tempo Map](https://midieditor-ai.de/tempo-conversion.html#thin-tempo-map)** - a new tool reduces a DAW-exported tempo ramp to the events that actually carry the timing, with a preview, a timing budget counted from the file as opened, and one undo step (Phase 49).
* **[Check FFXIV Playability spots heavy tempo maps](https://midieditor-ai.de/ffxiv-playability.html#playability-checks)** - a new check names the event count and the shape of the map and offers the thinning as its repair.
* **[Provider profiles](https://midieditor-ai.de/midipilot-settings.html#provider-profiles)** - save several AI endpoints under a name and switch with one click from the Provider dropdown, in both places the connection is configured (Phase 50).
* **Every endpoint keeps its own model list and favourites** - each custom profile gets its own tab in Manage favourites and its own remembered models, and per-file presets can name a profile without ever carrying a URL or a key.
* **A local server needs no API key** - a profile for llama.cpp or LM Studio on your own machine counts as configured, and locality is decided on the real address rather than on how it is spelled.
* **An API key could appear in the settings page** - a failed model refresh showed the error verbatim, and for Google Gemini that text can contain the key; error messages are now stripped of keys and tokens.
* **Sync Lyrics is readable in dark themes again** - the current-phrase box and the Upcoming list drew a white surface under every dark theme while the text stayed light; both now follow the active theme.

<details>
<summary>Full Changelog - Thin Tempo Map, Tempo Performance, Provider Profiles</summary>

### New Features
* **[Thin Tempo Map](https://midieditor-ai.de/tempo-conversion.html#thin-tempo-map) (Tools > Tempo Tools)** - a tempo ramp drawn in a DAW is exported as one tempo event every few ticks, tens of thousands over a song, and every one of them has to be read whenever the editor works out where a note sits in time; a player such as MidiBard pays for them too. The new tool keeps the events that carry the timing and drops the rest. You choose how far the music may move - the default 2 ms is far below anything you can hear - and the preview shows how many tempo events would survive, how many would go and the largest timing shift anywhere in the piece before anything changes. The corridor is honoured at every original tempo event and at the end of the file, so the error cannot creep up over the length of the song; notes, lyrics and markers are never touched, the surviving tempo events keep their own values, and the tempo event on tick 0 always stays. A dense ramp of 12,000 events comes out as 61 with under 2 ms of shift anywhere. The whole thinning is a single undo step, and running it again on an already thinned map removes nothing. Also reachable by right-clicking the measure ruler above the piano roll - the timeline is where the tempo lives. The allowed timing shift is counted from the file as it was opened, so running the tool again never moves the music twice, and it can be taken down to 0 ms - repeated identical tempo events still go, because dropping them changes nothing.
* **Check FFXIV Playability spots heavy tempo maps** - a new **Tempo map** check reports a map whose size is a property of the export rather than of the music, naming the event count, the shape (a one-way ramp, or automation going both ways), how many distinct tempos there really are and how many events there are per bar. **Thin Tempo Map...** appears as its repair button, and the check re-runs by itself once the repair is applied, so the finding disappears in front of you. A hand-written accelerando has a handful of events and stays quiet. MidiPilot gets the same repair as the `thin_tempo_map` tool (a general MIDI tool, no FFXIV mode needed): it reports how many events it would remove and how far the timing would move, waits for your confirmation and only then applies it as one undo step - and `validate_ffxiv` now also reports the file's tempo event count. MCP clients get the tool as well.
* **[Provider profiles](https://midieditor-ai.de/midipilot-settings.html#provider-profiles)** - save several AI endpoints (provider, base URL, API key and model) under a name and switch between them with one click. Two custom endpoints such as a Hugging Face router and a local OpenAI-compatible server can finally coexist instead of overwriting the single custom slot. A profile for a server on your own machine (llama.cpp, LM Studio) needs no API key: MidiPilot treats a genuinely local address as configured, and Test Connection works there too.
* Provider profiles are reachable from both places the connection is configured: a **Provider profile** row with **Save as...** and **Delete** in Settings -> MidiPilot AI, and the provider dropdown in the MidiPilot footer itself (plus **Save connection as provider profile...** in the footer gear menu).
* Per-file AI presets can name a provider profile. Only the name travels in the `.midipilot.json` sidecar - never a URL or an API key - so the same preset reconnects to the right endpoint on a machine that has that profile and falls back to its stored provider and model everywhere else.
* **Per-endpoint model favourites** - every custom provider profile gets its own tab in **Manage favourites**, its own remembered model list and its own favourites, so two custom endpoints no longer share one list. A **Refresh from endpoint** button fetches a profile's models without switching the active connection. Profiles of a built-in provider keep sharing that provider's tab.
* Saved custom provider profiles now appear in the **Provider** dropdown itself - in Settings -> MidiPilot AI and in the MidiPilot footer - listed below a separator after the built-in providers. Picking one switches the whole connection exactly as the profile picker does, and the two controls stay in step. A profile entry stays a Custom endpoint internally: only the connection it stands for is applied. The footer has a single connection picker: the separate profile combo next to it showed the same name a second time and is gone. There the plain **Custom** entry is listed only when an ad-hoc custom endpoint exists or is in use - saved profiles have their own entries, and Settings still always offers Custom, since that is where a custom endpoint is entered.
* **Save as...** in Settings now marks the newly saved profile as the active one, so its own model list and favourites take effect immediately instead of after the next switch; saving or deleting a profile refreshes the model dropdown and the "Models updated" line for the scope that is in force. A keyless profile for a local server (llama.cpp, LM Studio) counts as configured - locality is its authentication.
* **Profiles have an honest edit flow.** Choosing **Custom** loads the remembered ad-hoc endpoint, and **Save as...** pre-fills the name of the profile on screen, asks before updating an existing one and offers to delete the old name after a rename - saving under a new name is a copy, the rename offer makes it a move. An empty Custom URL is never committed over a working endpoint and never forgets the remembered ad-hoc endpoint.
* **The connection pickers show what you picked.** Choosing a built-in provider stays on that provider - even when a saved profile describes exactly the same endpoint - in Settings, in the footer, and still after closing and reopening the dialog. Choosing a profile keeps its entry while you switch models and steps back to the plain provider as soon as the endpoint itself is edited. The two pickers can never disagree about the connection in use.
* **A profile's API key never replaces your own.** The key remembered for a plain provider stays yours: leaving a profile for the provider's own entry, or applying a profile from the footer, leaves it untouched - a profile's key only fills the provider's key memory while that memory is empty.
* **A blank Custom is truly blank.** Picking Custom without a saved profile and without a remembered endpoint shows no inherited API key and no cached model list - a key and a model list belong to an endpoint, so nothing of the last hand-typed endpoint sits in the fields waiting to attach itself to whatever URL is typed next. The "(enter model name)" placeholder is an instruction, not a model, and is never committed or saved into profiles.
* **Saving an unsaved custom endpoint as a profile takes its state along.** The remembered ad-hoc endpoint and the models and favourites already fetched for it move into the new profile - its favourites tab starts with what was fetched instead of empty, and the plain Custom entry no longer keeps a ghost of an endpoint that now lives in a profile.

### Changed
* Switching the footer's provider to **Custom** no longer replaces the configured endpoint with the OpenAI default URL, and the footer's model dropdown no longer offers OpenAI's model ids for a custom endpoint. Switching provider also clears a connection-test result left over from the previous endpoint.
* Saving Manage favourites while a provider's model list was not loaded no longer wipes that provider's stored favourites.
* Opening Settings -> MidiPilot AI no longer replaces the selected model with the first entry of the provider's model list; the configured model stays selected.
* **Timing lookups no longer scale with the size of the tempo map** - note positions, the grid, the measure display, the time cursor and the preparation before playback all resolve their tick/millisecond conversions instantly, so opening and editing a file with a very long tempo map feels the same as any other file.

### Bug Fixes
* **An API key could appear in the settings page** - when refreshing the model list failed, the error line was shown verbatim, and for Google Gemini that text can contain the request URL with the key in it. Error messages are now stripped of keys and tokens before they are displayed.
* **Returning from Manage favourites reset the selected model** - closing the favourites dialog re-filled the model box and jumped to its first entry whenever a provider shows display names rather than model ids. The model you had chosen stays chosen.
* **Files with a dense tempo map froze the editor** - songs carrying thousands of tempo changes (typical of a tempo ramp exported from a DAW) took about ten seconds to start playing and dragged badly while scrolling or zooming. Playback now starts immediately and the view stays smooth no matter how many tempo changes a file contains.
* **Sync Lyrics was unreadable in dark themes** - the tap-to-sync window's current-phrase box and its Upcoming list kept a white background under every dark theme (including the MidiEditor AI brand theme) while the text used the theme's light color - white on white. Both surfaces now take their colors from the active theme, in all seven themes. The same background-without-text-color pattern was fixed in the Keybinds duplicate-shortcut highlight and in the channel-fixer report's table header.

### Files Modified
* `src/ai/ProviderProfileStore.h/.cpp` (new) - named endpoint configurations (list/load/save/remove/apply), endpoint-scope resolution, name encoding with a registry-safe id cap, scope cleanup on delete, key-memory rules on enter/leave, intent-selection helpers (validated hint, hint-from-selection), ad-hoc-state migration into a saved profile, endpoint-less blank-Custom rules
* `src/ai/ModelListCache.h/.cpp` - `forget(scope)` so a deleted profile takes its cached model list with it
* `src/ai/ModelListFetcher.h/.cpp` - per-scope fetches and redaction of keys/tokens out of error text
* `src/gui/ModelFavoritesDialog.h/.cpp` - one tab per custom provider profile, per-profile refresh, no longer wipes favourites when a list is unloaded
* `src/midi/TempoMapThinner.h/.cpp` (new) - the thinning engine: drift-bounded walk over channel 17 measured at every original tempo tick and the end tick, removal-only (surviving events keep their BPM), one Protocol action with the bulk channel-snapshot idiom, `tempoEventCount()`
* `src/ai/FfxivPlayabilityValidator.h/.cpp` - new `TempoMap` finding type and `tempoMap` check, threshold constants in `FfxivTempoMapRule` (500 absolute / 64 floor / 4 events per bar), shape classification with the distinct-tempo count
* `src/gui/FfxivPlayabilityDialog.h/.cpp` - "Tempo map" check row, group and presentation order, contextual "Thin Tempo Map..." repair button
* `src/gui/MainWindow.h/.cpp` - Tools > Tempo Tools > "Thin Tempo Map...", the confirm dialog with tolerance spinbox and live dry-run preview, status-bar result, workbench repair id `thin_tempo_map`
* `src/gui/MatrixWidget.cpp` - measure-ruler right-click menu with Convert Tempo and Thin Tempo Map, available with nothing selected
* `src/ai/ToolDefinitions.h/.cpp` - new CORE tool `thin_tempo_map` (strict schema, both arguments optional, source-attributed Protocol label); `validate_ffxiv` reports `tempoEventCount` without folding it into its playability verdict
* `tests/test_tempo_map_thinner.cpp` (new) - ramp thinning under tolerance with end time and note positions inside the corridor, idempotence, tick-0 anchor, one undo step, dry run, zero-drift collapse, tolerance knob
* `tests/test_ffxiv_playability.cpp`, `tests/test_tool_definitions.cpp` - tempo-map threshold cases and the tool's strict-schema / null-argument contract
* `manual/tempo-conversion.html`, `manual/ffxiv-playability.html`, `manual/menu-tools.html` - Thin Tempo Map section, the new check and its repair button, the Tools-menu entry
* `src/gui/AiSettingsWidget.{h,cpp}` - Provider profile row (combo + Save as... + Delete) above the connection fields, intent-based selection state, active-profile hint written from the selection on accept, ad-hoc Custom endpoint memory, profile-key/provider-key separation on leave
* `src/gui/MidiPilotWidget.{h,cpp}` - profile entries in the footer provider dropdown, gear-menu save entry, profile name in per-file presets, intent-based selection state with a fixed-entry fallback so the picker can never display a provider the app is not using
* `tests/test_provider_profile_store.cpp` - new test target: store round-trip, name sanitization, apply semantics, per-provider key interplay, preset fallback
* `manual/midipilot-settings.html` - "Provider profiles (saved endpoints)" section, settings and preset entries, delimitation from Prompt Profiles
* `src/midi/MidiFile.h` - declares the tempo-map cache (sorted anchor vector, validity/revision/size state), its lookup helpers and `invalidateTempoCache()`
* `src/midi/MidiFile.cpp` - `msOfTick()`, `tick(ms)`, the range/tempo-event overload of `tick()` and `calcMaxTime()` answer from the cached anchors by binary search instead of walking the tempo channel; cache built lazily and dropped on undo/redo and on load
* `src/midi/MidiChannel.h` - process-wide tempo revision counter that tells the cache when the tempo channel changed
* `src/midi/MidiChannel.cpp` - every tempo-channel mutation (insert, remove, delete-all, undo/redo restore) marks the tempo map as changed, including the bulk paths
* `src/MidiEvent/MidiEvent.cpp` - moving a tempo event in time marks the tempo map as changed
* `src/MidiEvent/TempoChangeEvent.cpp` - changing a tempo value, and undoing that change, mark the tempo map as changed
* `tests/test_midi_measure.cpp` - correctness of the cached tick/millisecond conversions against a linear reference, one case per mutation family, and a timing pin on a file with 12,000 tempo changes
* `tests/test_event_perf.cpp` - pins that bulk tempo-channel edits stay cheap
* `src/gui/LyricSyncDialog.cpp` - theme-following colors for the current-phrase box and the Upcoming list (the global themes never touch QPalette, so palette() in a local stylesheet resolved the system palette)
* `src/gui/KeybindsSettingsWidget.cpp`, `src/gui/MainWindow.cpp` - background colors paired with an explicit text color in the duplicate-shortcut highlight and the channel-fixer report table

</details>

---

## [2.2.0] - 2026-08-17 - FFXIV Playability, Portable Mode, Manual Bot

### Summary
* **Check FFXIV Playability** - a workbench that reads the file the way the game plays it (chords, stacked duplicates, C3-C6 range, track names, voice peak, channel spread, empty tracks), selects the notes behind a finding, deletes exactly the marked ones in one undo step and hands the report to MidiPilot for a prioritised assessment (Phase 46).
* **Portable Mode and a home for every data file** - portable.txt or --portable keeps all settings in a config/ folder next to the exe; logs, soundfonts and custom prompts have platform-aware locations, which also unblocks the macOS build (Phase 45, issue #13).
* **MidiPilot answers editor questions from the manual** - two tools search the built-in manual and quote the page, and "Ask MidiPilot about the selection" in the note context menu sends the selected notes straight to the AI (Phase 44).
* **The AI arranges for FFXIV** - transpose_events, split_chords_to_tracks, copy_events_to_track, convert_tempo_preserve_duration and set_ffxiv_mode, an arrangement guide in the FFXIV context, and the two voice-load tools agree (Phase 46).
* **Prompt profiles can hide pitch bends from a single model** and the status bar shows an undo-memory readout; Auto-Fit Voice Load can select instead of remove (Phase 47).
* **GPU acceleration hardened** - closing during playback and mouse-wheel over the velocity lane no longer crash, the piano roll repaints reliably, view preferences survive exit, and the Performance page states which renderer is really active.
* **Bar numbering, tempo conversion and export range fixed** - the AI and the export dialog get the right bar count, the toolbar and status bar count beats by the meter, Convert Tempo refuses tempo-map modes for partial scopes, and deleting bars keeps the next downbeat (TEMPO-PARTIAL-REPLACE-001, EXPORT-MEASURE-001).
* **Settings that went to a dead scope now persist** - the MCP toolbar toggle honours port and token, the export dialog remembers its last settings, "MidiPilot Settings..." opens the MidiPilot page, and a model once flagged as tool-incapable is re-probed after seven days.

<details>
<summary>Full Changelog - FFXIV Playability, Portable Mode, Manual Bot</summary>

### New Features
* **"Ask MidiPilot about the selection" in the note context menu** - right-click selected notes and the AI looks at them immediately: the question describes what you are pointing at (how many notes, which bars, which track, the pitch range), the notes themselves travel along, and the answer lands in the MidiPilot panel without any typing. For something specific, ask a follow-up - the selection is already part of the conversation. A draft you were writing in the chat box is kept, and the entry appears only once an AI provider is set up.
* **Check FFXIV Playability (Tools menu)** - a workbench that examines the file the way the game will play it and offers the repairs alongside. Checks (each individually selectable): **Chords** - several different pitches starting on the same tick on one performer, which the game rolls as a fast arpeggio (previously you found these by exporting and listening in game) - and **Stacked notes** - the same pitch twice on one tick, where the game plays it once and the duplicate is wasted. They are separate checks because they mean opposite things: a chord is often intentional, a stacked note almost always a defect, so the chords can be switched off to hunt duplicates. Further: notes outside C3-C6, track names matching no FFXIV instrument (in game, the track name is what selects the instrument), the raw voice peak against the 16-voice ceiling with notes/sec hotspots, channel spread (editor playback only) and empty instrument tracks. Held notes overlapped by later notes are deliberately not flagged - they are inaudible at game speed. Click a finding to select its notes and jump there; the buttons offer the matching repair (Delete colliding notes on the collisions, Channel Fixer, Auto-Fit) - selecting single findings, a Ctrl/Shift range or a whole group row such as "Stacked duplicates" scopes the delete to exactly those notes, from the button or the right-click menu - the window stays open and re-checks after every change, and "Analyze with MidiPilot" shows the AI's prioritized assessment right in the window. The AI's `validate_ffxiv` runs the same engine and now reports every finding with its tick, tells apart stacked duplicates from chords, and quotes the legal instrument spellings when a track name is rejected.
* **Portable Mode** - put a `portable.txt` next to `MidiEditorAI.exe` (or start with `--portable`) and ALL settings live in a `config/` folder beside the exe instead of the Windows registry; existing settings are copied over automatically on first portable start. A copy of the folder on a USB stick now carries everything: soundfonts, logs, prompts - and finally the configuration too. Without the marker nothing changes.
* **macOS build unblocked (issue #13)** - every data file (logs, soundfonts, custom prompts) now has a platform-aware home instead of being written next to the executable, which a signed macOS app bundle forbids. On Windows the paths are unchanged - everything stays next to the exe. The in-place auto-updater is Windows-only now; elsewhere the update check hands you to the releases page.
* **Ask MidiPilot about the editor itself - and get the manual's answer** - "How do I split drums?" used to get a guess; now the AI searches the built-in manual (two new tools, `search_help` and `get_help_section`), reads the matching section and answers from it, citing the page. The help database is generated from the manual pages themselves, so the answers cannot drift from the documentation, and everything works offline. MCP clients get the same two tools.
* **The AI now knows how to arrange for FFXIV, not just what is legal** - the FFXIV context gained an arrangement-craft section: guitar variant switches as a musical device (a lead switching Clean to Overdriven sounds like a real player - and how to place them), register choice when folding into range (distorted parts down an octave, not up two), deliberate density thinning as a tone decision, channel sharing, and the order of work (arrange, name tracks, channel fixer last, validate). External MCP clients get the same knowledge as a new `midi://ffxiv-guide` resource - previously they arranged without any of this guidance.
* **Three new AI arrangement tools: `transpose_events`, `split_chords_to_tracks`, `copy_events_to_track`** - the editor has had transpose, chord explode and note copying for years, but the AI tool surface had none of them: to move a part an octave the AI had to re-insert every note by hand. Now: transpose a track, range or the whole file by semitones (optionally folded octave-wise into the bard range C3-C6), split a chordal track voice-wise onto new tracks (voice 1 = highest - chords become monophonic performers), and copy notes to another track (double a melody, then transpose the copy). Each is one undo step.
* **The AI can manage FFXIV mode itself** - a new `set_ffxiv_mode` tool turns FFXIV Bard Performance mode on or off, `get_editor_state` reports the current state, and MCP clients now really receive the tool-list-changed notification when the mode flips (it was documented but never sent). Inside a MidiPilot agent run the switch takes effect from the very next step - the FFXIV tools and the FFXIV rules come into play (or leave) without starting a new request. Previously an external AI client could neither see that five more tools existed behind the FFXIV checkbox nor ask for them - you had to click the checkbox yourself.
* **New AI tool: `convert_tempo_preserve_duration`** - MidiPilot and MCP clients can now re-tempo material while keeping its real-time duration: event ticks are scaled and the tempo map updated so e.g. a 90 BPM vocal line drops into a 180 BPM project with the bars lining up again. Works on the whole file, chosen tracks or channels, or the current selection (partial scopes only re-tick their own events, so nothing outside the scope moves); the source tempo is auto-detected when not given. Always dry-run first with your confirmation, one undo step. This is the AI counterpart of the Convert Tempo dialog - same engine underneath.
* **Auto-Fit Voice Load can select instead of remove** - the tool's analysis is useful beyond deleting, so the dialog gained a **Select in editor** button: it closes and leaves the notes it found selected and unchanged, ready for any editor operation. On a dense tremolo run, set the skip slider to every 2nd note, press Select in editor and then Transpose Octave Up - and the machine-gun repeat becomes an alternating-octave arpeggio, in one undo step without clicking a single note by hand. The same works for moving the found notes to another track or changing their velocity.

* **Prompt Profiles: hide pitch-bend events from a single model** - a small model asked for a melody sometimes answers with one lonely pitch bend and no notes at all, over and over, however plainly you ask. The reason is that a pitch bend is the cheapest thing it can write: a note needs pitch, velocity, length and position, a bend needs almost nothing, so under pressure the model takes the shortest way out. The Prompt Profiles dialog now has a checkbox that takes the bend out of the tool list that model sees, so it has to write notes. It is set per profile, which means per model: tick it for the local model that does this and your other models are untouched. It applies to Agent mode, where the tool list exists, and never changes what external MCP clients receive.

* **Undo memory readout in the status bar** - a new status-bar field shows the active file's undo depth and a running estimate of how much memory the session's undo history has taken (e.g. "Undo 42 | ~118 MB"). Undo memory was previously invisible and can grow large in long sessions with big files - this makes it a number you can watch.

### Changed
* **The two voice-load tools finally agree** - `analyze_voice_load` reported the display model (release tails count as sounding, reading 24+ voices on a perfectly fine file) while `auto_fit_voice_load` judged raw concurrency, and an AI reading only the first would "fix" files that were never broken. The analysis now reports both numbers, says which is which, and bases its verdict on the raw truth the game enforces. Auto-Fit's AI tool also no longer thins 10% of every track by default - density thinning is now opt-in for the AI (the dialog keeps its default).

### Bug Fixes
* **GPU acceleration: two crashes** - with "Enable GPU acceleration for MIDI events" switched on, closing the window while a song was still playing crashed the app, and so did every mouse-wheel notch over the velocity/controller lane. Both are fixed. Because the crash on exit happened before the settings were written, it also lost the preferences of that whole session - so those now survive too.
* **GPU acceleration: three view preferences were lost on exit** - the grid division (Raster), View > Lock screen and the colouring choice (by channel / by track) were never written when the app was closed with GPU acceleration on, so they came back at their old values on every start. They now persist like every other view setting.
* **GPU acceleration: the piano roll could keep showing an old frame** - after pressing OK in Settings, after clicking a finding in the FFXIV playability window, after changing the grid division, and for a viewer following a live session, every other panel adopted the change while the piano roll stayed on the previous picture until the mouse moved over it. It now repaints with the change.
* **Settings: the GPU acceleration checkbox was lost when the dialog was closed with Esc** - ticking or unticking it (or pressing "Reset to Default") only took effect when the dialog was closed with the Close button; "Check for updates at startup" had the same gap. Both are now saved the moment they are changed. The Hardware Acceleration section also states which renderer is actually running - including that GPU acceleration stays inactive on a display with UI scaling and what to change for it - and "Enable software anti-aliasing" / "software smooth pixmap transforms" are no longer greyed out, because they shape the note grid in both renderers.
* **Status bar no longer shows the previous tab's numbers** - after switching tabs, the cursor/selection/chord fields kept the old document's values until the next edit. They now refresh with the switch.
* **The AI was told the wrong bar numbers** - MidiPilot and the MCP server reported the cursor's measure one too high, and the song one measure longer than it is. Bar numbers now match what the editor shows, so a request like "add a fill in the last bar" lands where you mean it.
* **Toolbar bar display showed the wrong time signature and beat** - in Bar mode the time display read "4/2" for a song in 4/4 and counted beats as half notes, so a 4/4 bar never got past beat 2. It now shows the real time signature and counts every beat in the bar. The status bar's "B:" field had the mirror-image problem - it divided every bar into four beats regardless of meter, so a 3/4 or 6/8 song showed beats that do not exist - and now follows the meter too.
* **Audio export: custom measure range was one bar early** - exporting "measures 5-8" of a WAV/FLAC/OGG/MP3 render actually produced bars 4-7, and the measure spinboxes offered one bar more than the song has. The range now matches the bar numbers the editor shows. (Full song and Selection exports were always correct.)
* **Convert Tempo on one track retimed the whole file** - picking a partial scope (selected tracks, channels or events) together with "Replace with single fixed tempo at tick 0" or "Scale existing tempo map" rewrote the tempo map that the entire project plays through, so every note outside your scope moved too. The tempo map belongs to the whole file, so a partial scope now uses "Scale events only": the dialog selects it and greys the other two modes out with the reason, and the conversion engine refuses the combination whichever way it is asked - from the dialog or from the AI.
* **"MidiPilot Settings..." opened the wrong settings page** - the entry in the MidiPilot panel's gear menu (and the Open Settings button of the setup prompt) landed on the Midi I/O page, one click away from the settings it named. It now opens the dialog directly on the MidiPilot page.
* **The MCP toolbar toggle ignored the configured port and token** - the little MCP switch in the toolbar started the server on the default port with no authentication token, whatever you had entered under Settings, because it read from a settings scope nothing else writes to. It now starts exactly what the settings page configured. The same dead scope swallowed the export dialog's "remember last-used format, quality and folder" and the SoundFont helpers' mid-session save (your SoundFont choice could be lost if the app was closed by a crash) - all three now persist for real.
* **Deleting bars up to a meter change duplicated the time signature** - with the Measure tool, deleting bars 1-2 of a song whose meter changes at bar 3 left the old 4/4 AND the 3/4 both sitting at tick 0; the stale one won, the whole song was drawn and played with the wrong bar length, and both were saved. The moved meter now replaces the old one.
* **Deleting bars also removed everything starting on the next downbeat** - "Remove measure(s)" with the Measure tool took the notes, controllers, program changes and tempo/meter events that start exactly on the first beat of the first bar you keep with it, so deleting an intro silently ate the downbeat of the bar that followed. Everything sitting on that beat now survives and moves left with the rest of the song, and a note reaching from before the deleted bars into them is shortened to the splice point instead of being left hanging.
* **A model marked as unable to call tools stayed refused forever** - when a provider answered that the chosen model does not support tool calling, Agent mode refused that model from then on, with no way back - including when the answer was only momentarily true, which is what OpenRouter reports while the tool-capable backend behind a model is unavailable. The refusal is now re-checked after seven days, disappears as soon as a request with tools succeeds, and can be lifted right away with "Retry tool support for this model" in the MidiPilot panel's gear menu.

### Files Modified
* `src/ai/FfxivPlayabilityValidator.h/.cpp` (new) - the playability engine: chords vs stacked duplicates, C3-C6 range, track names, voice peak + notes/sec hotspots, channel spread, empty tracks; shared by the workbench and `validate_ffxiv`
* `src/gui/FfxivPlayabilityDialog.h/.cpp` (new) - the modeless workbench: checks row, findings tree, selection-scoped delete, repair buttons, "Analyze with MidiPilot", reveal + focus requests
* `src/gui/MainWindow.h/.cpp` - workbench wiring (select / reveal / focus / delete, focus-track list released at close), "Ask MidiPilot about the selection", undo-memory status-bar readout, `openConfigOnMidiPilotTab()`, `MIDIEDITOR_MANUAL_URL`, GL shutdown order + `refreshMatrixView()/refreshMiscView()`, portable relaunch args, effective-renderer flag, status-bar beat by meter, view prefs written before cleanup
* `src/AppPaths.h/.cpp` (new) - the one storage layer: `settings()`, `dataDir()`, `soundFontsDir()`, `dataFilePath()`, portable detection (`portable.txt` / `--portable`), native executable-path resolution, `relaunchArgs()`, test seam `setSettingsScopeForTests()`
* `src/main.cpp`, `src/LoggingConfig.cpp`, `src/gui/Appearance.h/.cpp`, `src/gui/AutoUpdater.cpp`, `src/gui/C64Mode.cpp`, `src/gui/C64SoundFontHelper.cpp`, `src/gui/FfxivSoundFontHelper.cpp`, `src/gui/DownloadSoundFontDialog.cpp`, `src/gui/SystemPromptDialog.cpp`, `src/gui/MidiSettingsWidget.cpp`, `src/gui/McpToggleWidget.cpp`, `src/gui/ExportDialog.cpp`, `src/gui/LayoutSettingsWidget.cpp`, `src/gui/LoggingSettingsWidget.cpp`, `src/gui/FfxivDrumKitStore.h/.cpp`, `src/gui/collab/*.cpp`, `src/collab/*.cpp`, `src/ai/ModelFavorites.cpp`, `src/ai/PromptProfileStore.cpp`, `src/converter/Sid/SidImporter.cpp` - every settings/data-path site routed through `AppPaths` (portable mode, macOS paths, no default-constructed `QSettings` left); updater in-place path Windows-only
* `src/ai/HelpDatabase.h/.cpp` (new), `scripts/build_help_db.py` (new), `run_environment/help_db.json` (new, embedded via `resources.qrc`) - the manual bot: chunked manual index for `search_help` / `get_help_section`
* `src/ai/ToolDefinitions.h/.cpp` - new tools `search_help`, `get_help_section`, `transpose_events`, `split_chords_to_tracks`, `copy_events_to_track`, `convert_tempo_preserve_duration`, `set_ffxiv_mode`; rebuilt `validate_ffxiv`; strict-mode schemas completed; `protocolActorPrefix()` for MCP attribution; `get_editor_state` FFXIV state
* `src/ai/McpServer.h/.cpp` - tools/list_changed on FFXIV-mode flip, `midi://ffxiv-guide` resource, client identity passed as tool source
* `src/ai/AgentRunner.h/.cpp` - profile pitch-bend gate ANDed with the FFXIV policy, mid-run FFXIV-mode switch (tool schemas re-derived, rules overlay), tools-incapable flag cleared on success
* `src/ai/AiClient.h/.cpp` - tools-incapable flag with 7-day expiry, `toolsIncapableExpiryDays()`, portable-scope settings
* `src/ai/EditorContext.cpp` - FFXIV arrangement-craft block, hidden-track list from the document flag, `measureCount()` for totalMeasures
* `src/ai/PromptProfile.h`, `src/ai/PromptProfileStore.cpp`, `src/gui/PromptProfilesDialog.h/.cpp` - `disallowPitchBend` per profile (load/save, dialog checkbox)
* `src/ai/FFXIVChannelFixer.h/.cpp`, `src/midi/FfxivEqualizerService.h/.cpp` - voice-load model shared by `analyze_voice_load` and the gauge/lane widgets (refactor, fixer behaviour unchanged)
* `src/gui/MidiPilotWidget.h/.cpp` - `submitPrompt()` / `sendCurrentPrompt()` bool contract, pre-flight before the draft is cleared, terminal `assistantReplied` on Stop, "MidiPilot Settings..." lands on the MidiPilot page, "Retry tool support for this model", `protoPrefix` delegates to the tool layer
* `src/gui/SettingsDialog.h` - `setCurrentTabByType<T>()`
* `src/gui/AutoFitVoiceLoadDialog.h/.cpp`, `src/converter/AutoFitVoiceLoadService.h/.cpp` - "Select in editor" hand-over, eyes from the document visibility flag, `AutoFitOptions::actionLabel`
* `src/converter/TempoConversionService.h/.cpp`, `src/gui/TempoConversionDialog.h/.cpp` - `scopeModeConflict()` (partial scope refuses tempo-map modes), channels 16-18 out of scope for channel scopes, `actionLabel` override; dialog greys out the impossible modes with a hint
* `src/midi/MidiFile.h/.cpp` - `measure()` / `meterAt()` contract fixed (1-based, exponent denominator) and null-safe, `measureCount()`, `deleteMeasures()` half-open with meter re-anchor and spanning-note clamp, `insertMeasures()` hardened, undo-snapshot counters
* `src/midi/MidiTrack.h/.cpp`, `src/midi/MidiChannel.h/.cpp` - view-only `_focusHidden` overlay with `hiddenByUser()`, snapshot memory counters
* `src/gui/MatrixWidget.h/.cpp` - context-menu entry "Ask MidiPilot about the selection", `revealLine()`
* `src/gui/TrackListWidget.cpp` - eye click on a focus-dimmed track un-dims without an undo step
* `src/gui/TimeDisplayWidget.cpp` - bar mode shows the real time signature and counts every beat
* `src/gui/OpenGLPaintWidget.h/.cpp`, `src/gui/OpenGLMatrixWidget.h/.cpp`, `src/gui/OpenGLMiscWidget.h/.cpp` - guarded `forwardToHosted()` (re-entry latch + accept) for every forwarded event, tooltip forwarding, click focus, cursor mirroring, paint device follows the device pixel ratio, anti-aliasing setting honoured
* `src/tool/EditorTool.h/.cpp`, `src/tool/StandardTool.cpp`, `src/tool/EventMoveTool.cpp`, `src/tool/SizeChangeTool.cpp` - `cursorTarget()` / `setToolCursor()` replace the global GL-container pointer
* `src/gui/PerformanceSettingsWidget.h/.cpp` - effective-renderer line, GPU + update-check switches written on change, software quality options always available
* `src/gui/LyricTimelineWidget.h/.cpp`, `src/gui/FfxivVoiceLaneWidget.h/.cpp` - `detachMatrixWidget()` for the GL shutdown path
* `src/collab/WebRtcLiveServer.cpp` - `QHash::remove` returns bool (warning fix)
* `run_environment/graphics/tool/ffxiv_check.png`, `manual/tools/ffxiv_check.png` (new) - workbench toolbar icon
* `CMakeLists.txt`, `resources.qrc`, `tests/CMakeLists.txt` - version 2.2.0, help DB resource, new test targets
* `tests/` - new `test_ffxiv_playability`, `test_help_database`, `test_midi_measure`, `test_app_paths`; extended `test_tool_definitions`, `test_tempo_conversion_service`, `test_auto_fit_voice_load`, `test_auto_fit_dialog`, `test_prompt_profiles`, `test_agent_runner_state`, `test_streaming_fallback`, `test_model_favorites`, `test_opengl_paint_guard`, `test_ffxiv_drum_kit_store`, `test_ffxiv_equalizer_service`, `test_collab_identity`, `test_ice_config`, `test_logging_config`, `test_event_perf`, `test_midi_event` (settings seam everywhere)
* `manual/` - new `ffxiv-playability.html`, `midipilot-modes/-ffxiv/-settings/-tools.html` (split of `midipilot.html`), `setup.html` (Portable Mode, file locations, GPU acceleration), updated tool pages, `docs-index.html`, `navigation.js`, `sitemap.xml`, `site.css`, screenshots + workflow video; `README.md` (playability section, settings page names)

</details>

---

## [2.1.2] - 2026-08-10 - Hotfix: AI reliability and error reporting

### Bug Fixes
* **FFXIV mode did not work at all on OpenAI models** - with the FFXIV checkbox on, every request failed immediately and no tool ran. One of the FFXIV tools declared its parameters in a way OpenAI rejects outright, and a single rejected tool takes the whole request down with it - so the other nineteen tools never got a chance. This hit every gpt-5 model, the shipped default included, because they all switch to OpenAI's stricter transport as soon as tools are in play. Fixed for all of them; providers other than OpenAI were unaffected.
* **A stalled request left MidiPilot spinning forever** - when a streaming answer stopped arriving, all four streaming paths logged the timeout and returned without telling anyone: no error, no retry, just a spinner that never stopped. The timeout is now surfaced like any other failure, so the agent can react to it instead of hanging. Most visible with local models, where a stall is far more likely than on a cloud endpoint.
* **A timed-out connection test hung the Settings page** - if the server did not answer, "Test connection" never reported anything: the page stayed on "Testing connection..." with the button greyed out until you closed it. It now reports the timeout, and it allows for a local model that still has to load into memory before it can answer.
* **The unit tests deleted your FFXIV setting (dev/from-source builds)** - running `ctest` removed the app's FFXIV mode from the real configuration, because the sandboxing the tests believed in does not cover the Windows registry. The tests now put back exactly what they found.
* **A failed step no longer just says "failed"** - when MidiPilot refused a tool call (for example because the model tried to write placeholder pitch-bend events instead of notes), the reason was sent back to the AI but never shown to you: the panel showed a red "failed" and nothing else. The reason now appears in the chat, so a run that stalls is readable instead of mysterious.
* **Local models were cut off after three minutes** - a request to a local server (Ollama, llama.cpp) was given the same three-minute limit as a cloud model. That limit counts time with no data arriving, and a local server sends nothing at all until the whole answer is finished - so on a 14B running on your own GPU, an ordinary turn ran out of time and ended in "Request timed out", however healthy the setup was. Local models now get the same generous limit as reasoning models, and the connection test allows for a model that still has to load into memory instead of giving up after fifteen seconds.
* **MidiPilot blamed the server when a local model wrote too much at once** - if a local server (Ollama, llama.cpp) refused an oversized tool call, MidiPilot reported it as "busy or temporarily unavailable" and quietly re-sent the identical request several times, which could never succeed. The message now names the real cause - the model produced a tool call that could not be parsed, almost always because one call tried to write a whole arrangement at once - and suggests asking for a smaller step or giving the model a larger context window. In Agent mode the retry now tells the model to write one track and only a few bars per call, so the next attempt has a real chance of finishing instead of repeating the same oversized call. Genuine outages are unaffected and still retry on their own.

### Files Modified
* `src/ai/AiClient.h/.cpp` - `errorIndicatesUnparsableToolCall()`, `RetryKind::ToolCallCutOff` with corrective hint, `requestTimeoutMs()` (10 min for local servers), 120 s connection test for Ollama, quota vs rate-limit classification
* `src/ai/AgentRunner.h/.cpp` - tool-call parse errors surfaced as agent errors with the reason instead of a bare "failed"
* `src/ai/ToolDefinitions.cpp` - strict-mode schemas: every property in `required`, optional values as `anyOf[type,null]`, null-tolerant `executeTool` for the FFXIV tools
* `src/gui/MidiPilotWidget.cpp` - refusal and timeout messages carry the server's reason
* `src/gui/OpenGLPaintWidget.h` - doc-comment repair
* `tests/test_agent_runner_state.cpp`, `tests/test_tool_definitions.cpp` - strict-schema and error-classification cases
* `CMakeLists.txt`, `README.md`, `manual/` (index, download, docs-index, changelog) - version 2.1.2

---

## [2.1.1] - 2026-08-07 - Hotfix: GPU acceleration

### Bug Fixes
* **GPU acceleration left the editor area empty** - with "Enable GPU acceleration for MIDI events" switched on, the piano roll and the tab strip above it stayed blank for the whole session while the panels around them drew normally. The editor view was painted once before it had become visible, which collapsed it to zero width permanently. Such an early frame is now postponed until the view is ready instead of being drawn too soon and lost.

### Files Modified
* `src/gui/OpenGLPaintWidget.h/.cpp` - `canPaintNow(alreadyPainting, widgetVisible)` guard and `requestDeferredRepaint()` so a paint of a hidden child cannot blank the editor group (GLBLANK-001)
* `tests/test_opengl_paint_guard.cpp` (new), `tests/CMakeLists.txt` - truth table of the guard plus an end-to-end paint of a hidden child on a real GL context
* `README.md` - AI/MCP tool counts, PLAYGROUND pointer
* `CMakeLists.txt`, `manual/` (index, download, docs-index, changelog) - version 2.1.1

---

## [2.1.0] - 2026-07-26 - Precision Tools

### Summary
* **Auto-Fit Voice Load - thinning with a plan** - one confirmed click thins overloaded moments and over-dense passages: the whole song, a right-clicked overflow range in the voice-load lane, or exactly the notes you selected in the editor. Per-track intensity that persists, live preview in editor and lane, always a dry run first, one undo step - and it works on any MIDI file, not only in FFXIV mode
* **Drum-kit editor with audio A/B** - build your own FFXIV pitch-mapping kits by duplicating any kit and editing its mappings; every row's speaker button plays the GM drum and its FFXIV target back to back, and "Preview group" plays a whole instrument's mapping as a run
* **Tempo transition curves** - Edit Tempo's Smooth Transition gains Linear / Ease-in / Ease-out / S-curve, so an accelerando can lean in naturally instead of ramping mechanically
* **Timeline & zoom fixes** - tempo edits extend the timeline immediately (TIMELINE-LEN-001), horizontal zoom anchors on the cursor (ZOOM-ANCHOR-001), and Smooth Transition ramps no longer freeze the editor with thousands of duplicate events (TEMPO-SMOOTH-001)

<details>
<summary>Full Changelog - Precision Tools</summary>

### New Features
* **Auto-Fit Voice Load** - the action counterpart to the FFXIV Voice Limiter's analysis: one confirmed click thins a song, a right-clicked overflow range in the voice-load lane, or exactly the notes selected in the editor (right-click the selection) so the material fits the in-game mixer. The voice ceiling counts notes that really sound at the same time (not the display's tail-extended numbers, which overestimate); removal order is duplicates, then chords over the configurable chord limit (outer voices always survive), then the quietest voices - percussion voice counts are never touched. Density desaturation works per track (one FFXIV performer, per drum pitch on percussion tracks): an intensity slider sets the percentage of each track to thin and the tool takes the densest passages first, halving or thirding dense runs while the upper voice survives. The modeless dialog carries a track list with individual per-track settings, live statistics, visibility eyes and a live preview in the editor and voice lane. Always shows a dry-run summary first, applies as a single undo step, and is deterministic. Works on any MIDI file, not only in FFXIV mode (the dialog's wording and the voice-lane live preview follow the active mode). Also available to the AI as `auto_fit_voice_load` (dry-run first, user confirmation required). Backed by a headless service with its own test target, calibrated against real stress-test songs.
* **Drum-kit editor (FFXIV Drum Split)** - the pitch-mapping kits are no longer fixed: "Edit kits..." next to the pitch-mapping selector opens an editor for your own kits. Pick any kit, shipped or your own, duplicate it and change its mappings - editing always starts from an existing kit, never an empty table. One tab per FFXIV percussion instrument, each row a GM drum mapped to a target pitch with both spelled out ("38 Acoustic Snare" to "72 C5"). The instrument groups and their program numbers stay fixed because they are how playback and export recognise the instrument, and target pitches are limited to the range a bard can play; saving reports what a kit breaks, including the same GM drum mapped twice. User kits live with the settings and appear in the selector right after the shipped ones; the shipped kits can be neither overwritten nor deleted. Every row carries an audio A/B: the speaker button plays the GM drum and the mapped FFXIV pitch back to back (the GM half needs a General MIDI SoundFont loaded alongside the FFXIV one, e.g. GeneralUser GS), and "Preview group" plays a tab's mapped pitches as a run in drum order - with a status line naming what plays or why nothing can (playback running, instrument muted in the Equalizer, synthesizer not selected). Backed by a new persistence/validation layer with its own test target.
* **Tempo transition curves (Edit Tempo)** - the Smooth Transition gains a Curve option: Linear (default), Ease-in (barely changes at first, then speeds up - a natural accelerando), Ease-out (changes quickly, then settles into the target) and S-curve (gentle at both ends). The curve only shifts where the per-BPM tempo steps land in time; the event count and the single-step undo stay the same.

### Changed
* **FluidSynth audio-driver selection hardened (all platforms)** - the engine now asks the local FluidSynth build which audio drivers it actually supports and only tries those, with platform-specific priority lists (Windows: WASAPI first, macOS: CoreAudio, Linux: PipeWire/PulseAudio/ALSA). Removes noisy fallback errors for drivers that were never available. (from #12, merged 2026-07-14)

### Bug Fixes
* **Fixed the timeline not growing after tempo changes (TIMELINE-LEN-001)** - slowing a song down (e.g. throttling a section to 60 BPM) made it longer in real time, but the editor kept the old total length: the end of the song was unreachable by scrolling until the file was saved and reloaded. The total length is now recomputed immediately after every Edit Tempo apply and after undo/redo of tempo changes.
* **Fixed horizontal zoom ignoring the cursor (ZOOM-ANCHOR-001)** - zooming in or out was anchored to the left edge of the view, so the position under the cursor/marker drifted away ("the zoom lands somewhere arbitrary"). Zoom now anchors on the cursor when it is visible (it keeps its screen position, so zooming dives into the marker) and on the viewport centre otherwise.
* **Fixed Smooth Transition tempo ramps freezing the editor (TEMPO-SMOOTH-001)** - the Edit Tempo tool wrote a tempo event every 5 ticks (a 25-BPM ramp over a few measures produced thousands of events, almost all duplicates), each one individually undo-protocolled, and every later tick-to-time conversion copied the whole tempo map per call - scrolling and editing crawled afterwards. Smooth Transition now writes exactly one event per BPM step (evenly spread, endpoints exact), applies as a single undo step, and the tick/time conversions walk the tempo map without copying it - which also un-lags files that already come with dense imported tempo ramps. (merged 2026-07-19)
* **Fixed the unit tests wiping the real app configuration (dev/from-source builds)** - running `ctest` cleared the app's actual settings scope, erasing API configuration, equalizer presets and user-made drum kits. The affected tests now run against their own scope. Shipped binaries were never affected.

### Files Modified
* `src/converter/AutoFitVoiceLoadService.h/.cpp` (new), `src/gui/AutoFitVoiceLoadDialog.h/.cpp` (new) - Auto-Fit Voice Load engine and dialog (whole song / lane range / selection, per-track intensity, dry run, live preview)
* `src/gui/FfxivDrumKitStore.h/.cpp` (new), `src/gui/FfxivDrumKitEditorDialog.h/.cpp` (new), `src/gui/FFXIVDrumSplitDialog.h/.cpp` - user pitch-mapping kits with audio A/B preview, kit selector in the drum split
* `src/gui/TempoCurve.h` (new), `src/gui/TempoDialog.h/.cpp` - Smooth Transition curves (Linear / Ease-in / Ease-out / S-curve)
* `src/ai/FfxivVoiceAnalyzer.h/.cpp`, `src/gui/FfxivVoiceLaneWidget.h/.cpp`, `src/midi/FfxivEqualizerService.h/.cpp` - voice-load analysis shared with Auto-Fit, lane selection scope
* `src/ai/ToolDefinitions.h/.cpp` - `auto_fit_voice_load` tool
* `src/gui/MainWindow.h/.cpp`, `src/gui/MatrixWidget.h/.cpp` - Auto-Fit wiring and context-menu entry, timeline growth after tempo edits (TIMELINE-LEN-001), cursor-anchored horizontal zoom (ZOOM-ANCHOR-001)
* `src/midi/MidiFile.cpp`, `src/midi/MidiChannel.cpp` - Smooth Transition ramps no longer freeze the editor (TEMPO-SMOOTH-001)
* `src/midi/FluidSynthEngine.h/.cpp` - audio-driver selection asks the local FluidSynth build
* `src/gui/AutoUpdater.cpp` - macOS-aware update handling
* `.github/workflows/ci.yml`, `.github/workflows/deploy-pages.yml`, `Brewfile` (new), `Makefile` (new), `macos/Info.plist.in` (new), `MidiEditorAI.icns` (new), `.gitignore` - macOS build (Tier 1, PR #12) and CI
* `PLAYGROUND.md` (new) - experimental merges that are part of no release
* `tests/` - new `test_auto_fit_voice_load`, `test_auto_fit_dialog`, `test_ffxiv_drum_kit_store`, `test_tempo_curve`; extended equalizer, midi-channel, tool-definition and event-perf tests; unit tests no longer wipe the real configuration
* `manual/` - new `auto-fit-voice-load.html`, updated drum split / voice limiter / tempo / editing pages, navigation and sitemap; `README.md`; `CMakeLists.txt` - version 2.1.0

</details>

---

## [2.0.1] - 2026-07-06 - Hotfix

> Hotfix for SID emulation with multiple open documents, found in real use
> right after the 2.0.0 release.

### Fixed

* **SID emulation now follows the active tab.** With several `.sid` files open as tabs, the C64 Emulation engine kept playing whichever `.sid` had been opened last - in every tab, and even after that tab was closed. The authentic-SID player now rebinds to the active document on every tab switch: each tab plays its own tune, switching to a non-SID document disarms Emulation, and closing a tab can no longer leave its song stuck in the player.

### Files Modified
* `src/gui/MainWindow.cpp`, `src/midi/SidAudioPlayer.h` - SID emulation follows the active tab
* `CMakeLists.txt`, `README.md`, `manual/` (index, download, docs-index, changelog) - version 2.0.1

---

## [2.0.0] - 2026-07-05 - FFXIV Power Tools & QoL

### Summary
* **FFXIV Drum Split - one click from a GM drum track to FFXIV percussion tracks** - splits the drum kit (channel 10) into correctly named Bass Drum / Snare Drum / Cymbal / Bongo tracks with a preview dialog, its own toolbar button, and everything staying on the drum channel
* **Pitch-mapping kits: MidiEditor AI (Happy Tunes), Mog Amp, Bard Forge 1 & 2, Bard Metal** - the drum split can additionally transpose every drum onto the kit's pitches, so the percussion is instantly playable in game; drums a kit does not map (hi-hats, rides) land untouched in an "Other Percussion" track
* **Fix X|V Channels: opt-in non-guitar instrument re-sync** - Preserve mode can now re-align a channel's program with its (renamed) track name, touching only mismatched channels and staying byte-stable on repeated runs
* **Rich right-click menus on the Tracks and Channels panels** - Clone, Merge Into, Move Up/Down, Quantize, Transpose, Explode/Split, Select All Events, Move Events to Channel, Remove Events and Convert Tempo, one click away on the row you point at
* **AI request hardening (AI-RETRY-001)** - a rate-limit auto-retry can no longer fire after a cancel or a newer request and duplicate the call (which could execute the same agent tool calls twice)
* **OpenAI pro-model routing tightened (AI-PRO-002)** - custom and fine-tune model IDs containing "-pro" as a substring are no longer misrouted to the Responses API, and Agent-mode streaming no longer burns a failed round-trip per session for real pro models
* **Stability & correctness pass** - Guitar Pro import hang on short faded notes, Glue truncating longer notes, plain-GM exports getting FFXIV instrument remaps, Stop-during-streaming wedging the AI, split-view channel visibility, background-document auto-save, and a set of undo and memory fixes across the editor

<details>
<summary>Full Changelog - FFXIV Power Tools & QoL</summary>

### New Features
* **FFXIV Drum Split (Tools menu + toolbar)** - Splits the channel-10 drum kit of the current track into FFXIV percussion tracks. A preview dialog shows each group with the real note count from the file (kick + toms -> Bass Drum, snares -> Snare Drum, hi-hats + cymbals -> Cymbal, hand percussion -> Bongo) plus an "Other Percussion" bucket for everything without an FFXIV equivalent; groups can be included/excluded per checkbox. The split is pure track layout: every event stays on the drum channel with its pitch untouched, and the track names drive the app's per-hit FFXIV program injection in playback and export. One undo step restores the original track.
* **Drum split pitch-mapping kits** - A "Pitch mapping" selector in the drum split dialog offers the house kit "MidiEditor AI (Happy Tunes)" (kicks anchor on C4, snares on C5, toms +24, crash convention low->C5 / china->F#5 / high->C6, rhythm cymbals deliberately unmapped for per-song editing) plus the community kits Mog Amp, Bard Forge 1, Bard Forge 2 and Bard Metal. With a kit selected the split also transposes each drum onto the kit's target pitch (e.g. toms tuned upward on Bass Drum); tracks still stay on the drum channel because the FFXIV instrument follows the track name, not the note number. Splitting an already-split kit track again warns first (kit target pitches can collide with other groups' GM source notes). Kit note tables are unit-tested against the FFXIV bard range (C3-C6).
* **Drum split overlap cleanup** - An "Overlapping notes" option in the drum split dialog removes redundant stacked same-pitch hits (drum reinforcement layers, or two GM drums a kit maps to the same pitch) that FFXIV can only play sequentially. Per output track and pitch it keeps the earliest note of each overlapping cluster - at equal starts the longest, then loudest hit wins - and either removes the rest (default), moves them to a separate muted "Overlaps" track for review, or keeps everything.
* **MCP document tools: `list_documents` + `switch_document`** - MCP clients (Claude Desktop, VS Code, Cursor) can now list the open tabs (index, name, path, modified flag, active marker) and switch the active tab themselves, so a client can drive multi-document workflows end to end. MCP-only - the built-in MidiPilot agent keeps its per-document binding.
* **Fix X|V Channels: "Re-sync non-guitar channel instruments from track names" (Preserve mode, opt-in)** - Rewrites a channel's tick-0 program change when it no longer matches the owning track's name (e.g. after renaming Trumpet to Trombone). Only mismatched channels are touched, exactly one tick-0 program change per channel is written, deliberate mid-song program changes survive, and a second consecutive run changes nothing - the plain Preserve run stays byte-identical when the option is off. Channel ownership follows the track with the earliest note on that channel; percussion names and the drum channel are never touched. Backed by an 11-scenario regression suite built on a new real-MidiFile test harness.
* **Track panel context menu** - Right-click any track for: Clone Track, Merge Track Into (submenu), Move Track Up/Down, Quantize Track, Transpose Track (dialog / octave up / octave down), Explode Chords to Tracks, Split Channels to Tracks, Select All Events, Move Events to Channel (submenu), Remove Events, and Convert Tempo. Destructive entries are disabled on the tempo track, every operation is one undo step, and each acts on the exact row you clicked - also across multiple open documents.
* **Channel panel context menu** - Right-click a channel for Select All Events, Remove Events and Convert Tempo.
* **New MidiFile::moveTrack + protocolled track reordering** - moving a track up/down is now a first-class, fully undoable file operation (undo restores both the list order and the track numbers).

### Bug Fixes
* **Fixed AI auto-retry duplicating requests (AI-RETRY-001)** - The 1.9.2 rate-limit retry scheduled a timer that could not be cancelled (during the backoff wait no request is "in flight", so Stop did nothing) and re-posted whatever request was last sent - if the user cancelled and started something new during the wait, the same request went out twice and both replies were processed (in Agent mode: the same tool calls executed twice). A monotonic send-generation counter now invalidates a pending retry on every cancel and every new request.
* **Fixed "-pro" substring misrouting custom OpenAI models (AI-PRO-002)** - `modelRequiresResponsesApi` matched "-pro" anywhere in the model ID, so fine-tune IDs and custom names containing "-prompt"/"-prod"/"-project" were forced onto the Responses API with a reasoning object and failed with HTTP 400 on every send. The predicate is now anchored to the actual pro model family (o1-pro, o3-pro, gpt-5-pro, gpt-5.5-pro, dated snapshots), with negative unit tests.
* **Fixed Agent-mode streaming for pro models (AI-PRO-003)** - the Agent streaming path never consulted the pro-model route, so the first Agent request of every session burned a failed chat-completions round-trip plus a spurious "Streaming failed" toast before recovering. Pro models now route directly to the non-streaming Responses path in Agent mode too.
* **Fixed "Paste to track - Same as selected for new events" being ignored (PASTE-TRACK-002)** - since the 1.9.1 paste fix, the explicit menu choice behaved identically to "Keep track" for same-file pastes. The default is now "Keep track"; the explicit choice routes the paste onto the current edit track again, and cross-file defaults are unchanged.
* **Fixed the split view's right velocity lane ignoring Line/Freehand (LANE-MODE-001)** - the secondary velocity lane was permanently stuck in single-value editing regardless of the toolbar mode; it now follows the mode selection and picks up the current mode when the split is opened.
* **Fixed a small leak per split/unsplit cycle (LANE-LEAK-001)** - each secondary velocity lane leaked one internal selection tool; the tool is now shared for the process lifetime.
* **Fixed "remove empty source track" losing meta events (SPLIT-META-001)** - both Split Channels to Tracks and the FFXIV Drum Split judged the source track "empty" without checking time-signature and channel-16 meta events (lyrics, markers, key signatures), so removing the track silently deleted them. The emptiness check now covers all meta channels (the track's own name event still allows removal).
* **Fixed Guitar Pro import hanging on short faded notes (GP-IMPORT-001)** - a fade-in/fade-out/volume-swell on a note shorter than 20 ticks (e.g. a staccato 128th) made the volume interpolation loop step by zero, freezing the import and exhausting memory. The step is now clamped; a new regression test drives the conversion.
* **Fixed Guitar Pro tempo 0 corrupting the tempo map (GP-IMPORT-002)** - a mix-table or measure tempo of 0 in a GP file produced a division-by-zero set_tempo value; zero tempos are now ignored like the initial-tempo guard already did.
* **Fixed Glue truncating notes (GLUE-001)** - merging notes of the same pitch used the end of the last note by START time, so a long note followed by a shorter one was cut back to the short note's end. The merged note now ends at the latest end across the whole group.
* **Fixed plain-GM exports getting FFXIV instrument remaps (EXPORT-GM-001)** - exporting audio with a muted channel while FFXIV/C64 mode was OFF still forced bank 0 and remapped programs (e.g. nylon guitar to Lute). GM exports now pass program and bank data through unchanged.
* **Fixed Stop during streaming wedging the AI (AI-CANCEL-001)** - cancelling a streaming request left the client in "streaming" state with its reply handler disconnected, silently swallowing every later request until restart (and leaking the reply). Stop now restores the state machine; a user cancel also no longer surfaces a spurious "Request timed out" toast.
* **Fixed split view rendering with the wrong channel visibility (SPLITVIEW-VIS-001)** - channel show/hide is stored per document, but the piano roll and velocity lane resolved it against the ACTIVE document, so the other editor group rendered with the wrong document's visibility. All render paths are now file-scoped.
* **Fixed auto-save skipping background documents (AUTOSAVE-001)** - only the active tab was ever backed up; a background document (e.g. being edited by a running agent) is now included in every auto-save cycle.
* **Fixed agent edits that could not be undone (AGENT-UNDO-001)** - the move_events_to_track and set_channel AI tools mutated the file without recording undo entries; both are now fully undoable. AI-inserted events are also confined to the musical channels 0-15 (a malformed channel:17 note could corrupt the tempo channel).
* **Fixed timeline grid hang on low-resolution files (GRID-001)** - dense tuplet rasters on a low-PPQ file could truncate the per-division tick step to zero and hang the paint loop; the step is now clamped.
* **Fixed changing audio settings during playback (FS-01)** - switching the sample rate, reverb or audio driver while a song was playing restarted the synth under the running player; playback is now stopped first instead of risking a crash.
* **Fixed loading a conversation while a response streams (MP-01/MP-02)** - opening a saved MidiPilot conversation mid-stream could crash on the disappearing streaming widgets; the running request is now aborted cleanly and the stream timer stopped before the chat is rebuilt.
* **Fixed several leaks** - channel-level undo/redo orphaned a full event map per step; recording dropped duplicate controller events without freeing them; incoming MIDI was buffered even when not recording; large tempo pastes cloned the channel map once per moved note. LAN pairing codes can also contain "9" again, and a fully unchecked custom toolbar stays unchecked after a restart.

### Test Harness
* **test_ffxiv_fixer_resync** - first test target to instantiate the REAL MidiFile/MidiChannel/MidiTrack/Protocol stack (GUI periphery ODR-shimmed); 11 scenarios guard the re-sync hard gates (idempotency, off-by-default byte-identity, Piano/no-PC detection, stacked-PC collapse, mid-song PC survival, percussion/Timpani split, shared-channel ownership, drum-channel and idle-track protection).
* **Kit + routing test extensions** - FFXIV drum grouping and kit note tables (bard range, no duplicate sources, exact FFXIV track names), pro-model routing negatives for fine-tune IDs.
* **test_gp_to_native** - drives the Guitar Pro -> MIDI conversion through the public getMidi() path; guards the fade-loop termination fix (the test would hang without it) and the normal ~20-step fade interpolation.

### Files Modified
* `src/gui/DrumKitPreset.h/.cpp` - FFXIV drum grouping (`ffxivPreset()`) + pitch-mapping kit data (`FfxivDrumMapPreset`)
* `src/gui/FFXIVDrumSplitDialog.h/.cpp` - new drum split preview dialog (groups, counts, pitch-mapping selector)
* `src/gui/MainWindow.cpp/.h` - drum split apply, per-track context-menu operations, re-sync plumbing, review fixes
* `src/gui/TrackListWidget.cpp` / `src/gui/ChannelListWidget.cpp` - rich right-click context menus
* `src/ai/FFXIVChannelFixer.h/.cpp` - opt-in non-guitar re-sync (plan/CLEAN/PROGRAM phases)
* `src/gui/FFXIVFixerDialog.h/.cpp` - re-sync checkbox under Preserve mode
* `src/ai/AiClient.h/.cpp` - retry generation guard, anchored pro-model predicate, Agent-streaming pro route, streaming-cancel state restore
* `src/tool/EventTool.cpp` - paste-to-track default/explicit split (-1 keep / -2 edit track), bulk-snapshot tempo-paste recalculation
* `src/tool/GlueTool.cpp` - merged-note end = latest end across the group
* `src/midi/MidiFile.h/.cpp` - `moveTrack()`; `src/midi/MidiChannel.h/.cpp` - `insertNote(..., toProtocol)`, reloadState map ownership
* `src/midi/FluidSynthEngine.h/.cpp` - GM-export passthrough, playback stop before synth restart
* `src/midi/MidiInput.cpp` - recording-only input buffering, duplicate-event cleanup
* `src/converter/GuitarPro/GpToNative.cpp` - fade-loop termination, tempo-0 guards
* `src/gui/ChannelVisibilityManager.h/.cpp` + render paths - file-scoped channel visibility
* `src/gui/MidiPilotWidget.cpp` - streaming-widget lifetime guards, undoable agent tools
* `src/ai/MidiEventSerializer.cpp` / `src/ai/EditorContext.cpp` - voice-channel clamp, per-file state capture
* `src/ai/McpServer.cpp` - `list_documents` / `switch_document` MCP tools
* `src/collab/LanDiscovery.cpp` - pairing-code alphabet length
* `tests/` - `test_ffxiv_fixer_resync.cpp` + `test_gp_to_native.cpp` (new), extended drum-kit, streaming-fallback + midi-channel tests

</details>

---

## [1.9.2] - 2026-06-29 - Bugfixes

> Bugfix release after 1.9.1: editor and copy/paste fixes, AI reliability
> (rate-limit handling and OpenAI Pro-model routing), and build housekeeping.

### Fixed

* **Save As renames the tab.** Saving a document under a new name (File -> Save as...) updated the window title but left the *old* filename on its tab, which was confusing when you'd deliberately saved under a new name. The tab - in whichever editor group holds the document - now updates to the new filename too.
* **OpenAI "Pro" models now work in Simple Mode.** Pro models (such as gpt-5.5 Pro) are served only by OpenAI's Responses API; the regular chat endpoint returns "HTTP 404" for them. Simple Mode always used the chat endpoint, so a Pro model failed there even though Agent Mode worked. Pro models are now routed to the Responses API in both modes, including the connection test in Settings.
* **Pasting a clipboard that mixes tempo / time-signature / key-signature changes with notes now keeps the right timing.** Such a mixed paste could place the notes on the wrong ticks; notes-only pastes were always correct. The skip-already-present guard now works for these mixed pastes too, instead of being turned off for them.
* **Authentic-SID track mute follows tracks added after a file is opened.** Muting a track that was added later in the session now updates its authentic-SID voice live during playback, like the tracks present when the file was opened.
* **MCP resource reads match the document the tools edit.** For external MCP clients, reading `midi://state` / `midi://tracks` / `midi://config` now describes the same document the session's tools act on, so reads and edits stay consistent after switching tabs.

### Changed

* **AI requests survive brief rate limits and hiccups.** When the AI provider replies with a rate limit (HTTP 429) or a temporary error (408/425/5xx, or a network blip), the app now retries up to three times with a growing back-off, and honours the provider's `Retry-After` hint when one is sent - so short throttling recovers on its own instead of failing on the first try. A very long requested wait (e.g. an hourly quota) is surfaced instead of hanging. A genuine out-of-quota error (the provider's `insufficient_quota`) is now shown straight away - with the provider's own message - instead of being retried three times, since retrying it cannot succeed. Error messages now name the provider and make clear that a persistent rate limit is your account's quota, not an app bug. A rate limit that lands mid-stream also no longer disables live streaming for the rest of the session - that fallback now lasts only until the limit clears.

### Internal

* Removed the unused legacy build and installer infrastructure: the old qmake (`midieditor.pro`) and xmake (`xmake.lua`) project files, the macOS icon and the superseded top-level icon, the disabled CI workflows, and the Qt Installer Framework component layout (`packaging/`, `scripts/packaging/`, the CMake `installer` target). The project builds with CMake and ships as a portable ZIP.
* CI: replaced the Node-based MSVC setup action with a direct `vcvars64` environment import, removing a third-party dependency and the Node 20 deprecation warning.

---

## [1.9.1] - 2026-06-24 - Bugfixes & Polish

> Follow-up bugfix/polish release after the 1.9.0 Tabs & Editor Groups rebuild,
> hardening the new multi-document editor with fixes found in real use.

### Fixed

* **Velocity / controller lane in split view.** The bottom velocity / CC / pitch-bend editor now appears under *both* editor groups when the editor is split, each lane tracking its own pane. Previously it showed and edited only the primary (left) pane and stopped at the middle of the window, leaving the right pane without a lane.
* **Track list refreshing across documents.** The Tracks panel is shared across open documents and was re-subscribing to each document's change signal on every tab/pane switch without dropping the old subscription, so it refreshed in response to edits in a document it wasn't even showing (and slowly leaked connections). It now rebinds cleanly to the active document only.
* **Clicking a tab now focuses that editor group fully.** Selecting a document by its tab (rather than clicking inside the note area) now gives that pane real keyboard focus, not just a logical switch. Previously a tab-only focus could let a following dialog hand focus back to the other pane - most visibly with Paste Special, where pasting after a tab-click could create the new track in the *other* document. Paste Special now also pins the target document for the whole operation, so the paste always lands where you started it.
* **Same-file paste keeps the original track.** Copying notes and pasting them back into the same document now puts them on the track they came from, instead of collapsing every paste onto the "add new events to" edit track (usually track 0) - which made it look like a paste had gone missing when you were watching the source track. Cross-document pastes still map by track name (or the edit track) as before.
* **Cross-file paste no longer seems to "vanish".** Pasting a track from another tab inserts the notes at the cursor (often the very start) and at their own pitches, which frequently sat outside the current scroll position - so the paste looked like it did nothing even though the events were really there (only the protocol log and the velocity lane showed them). Two fixes: the file's length is now always recomputed after a paste, so the timeline grows to include notes that extend past the old song end; and the view now scrolls to the freshly-pasted (selected) notes so you immediately see where they landed.
* **Repeated paste no longer silently stacks exact duplicates.** When a paste would drop notes exactly on top of identical existing notes (same channel, position and pitch), Paste Special now reappears - even if you ticked "don't ask again this session" - with a warning and a pre-checked **"Skip notes already present at the target"** option. A fully-duplicate paste then does nothing and says so in the status bar instead of layering hidden copies (which would double up on playback/export).
* **Cross-file paste of unnamed tracks no longer spawns a new track every time.** With "preserve source mapping", an unnamed source track now reuses the track a previous paste created for it instead of appending a fresh "Pasted Track" on each paste.
* **Memory leak on a corrupt clipboard buffer.** A truncated/malformed cross-process clipboard could leak the partially-deserialized events; they are now freed on the failure path.
* **Velocity / controller lane aligned on startup.** When a session was restored, the bottom lane could start out horizontally offset from the notes (it only snapped into place after nudging a splitter), because the restored split/scroll is applied programmatically and didn't trigger a relayout. The lane now realigns automatically once the window has finished laying out.
* **Shortcut clash on `Ctrl+Shift+E`.** Export Audio and "Split channels to tracks" were both bound to `Ctrl+Shift+E`, so the shortcut was ambiguous and could trigger the wrong one (or neither). Export Audio now uses **`Ctrl+Shift+X`**; Split channels to tracks keeps `Ctrl+Shift+E`.

### Changed

* **Pasting between two open files now matches tracks by name by default.** When you copy in one document and paste into another (e.g. two copies of the same song side by side), the default is now to drop the notes onto the existing track of the same name, only creating a new track when there is no match - instead of always creating a new track per source track. You can still pick a different mapping per paste in the Paste Special dialog.

---

## [1.9.0] - 2026-06-21 - Tabs & Editor Groups

> **The deepest structural change MidiEditor AI has had.** The editor was
> single-document to its core - one open file, one of every widget, shared global
> state throughout. 1.9.0 rebuilds that foundation into a true multi-document
> architecture and turns the front end into a modern editing workspace: keep
> several files open as **tabs**, **split** the editor into two
> side-by-side **editor groups**, and drag tabs between them - with selection,
> channel visibility, tools, MidiPilot, the MCP server and live collaboration all
> reworked to act per-document. The short feature list below sits on top of that
> rebuild; despite how far it reaches, every existing single-file workflow behaves
> exactly as before.

### Summary

* **Multiple files open at once, as tabs.** *New* and *Open* now add a tab instead of replacing the current document. Switch by clicking, close with a per-tab save prompt, reorder by dragging, and open a fresh tab with the **+** button.
* **Two files side by side - independent editor groups.** **Split** opens a second, fully-editable editor group with its own tab bar. **Drag tabs between the groups** (a blue caret shows where they land; dropping anywhere in a pane works too). The focused pane drives the side panels, tools, zoom and the playback cursor.
* **Your session is remembered.** Open tabs, the split layout and the active tab are restored on the next launch - including the restart that applies a theme change or an update.

<details>
<summary>Full Changelog - Tabs & Editor Groups</summary>

### Added

* **Multi-document tabs.** A tab strip above the timeline; *File -> New* / *File -> Open* open each document in its own tab (the current one stays open). Close a tab with its **&#x2715;** (save prompt on unsaved changes), reorder tabs by dragging, open an empty tab with the **+** button. Per-document selection, channel visibility and viewport are kept, so switching tabs restores that document's state.
* **Editor groups (Split View).** *View -> Split View* (or the **Split** tab-tool) opens a second editor group beside the first and moves the chosen tab into it. Both groups are independent and fully editable; each has its own tab bar and its own set of documents. The **focused** pane (the one you last clicked) is the active document - side panels, tools, selection, zoom and playback all follow it.
* **Cross-group tab drag & drop.** Drag a tab from one group onto the other to move the document across, with a blue **insertion caret** showing the drop position. Dropping a tab anywhere inside a group's editor area (not just on the thin tab bar) moves it into that group.
* **Tab-tools row.** Under the standard *New / Open / Save / Undo / Redo* buttons (two-row toolbar): **New Tab**, **Split**, **Clone** (duplicates the current document into a new, unsaved "*&lt;name&gt;* (copy)" tab), and **Close All Tabs** (closes every tab in both groups with save prompts, then starts fresh with one empty document). The Split icon is drawn from the active theme's colours.
* **Collapse / restore / close the second group.** The secondary group's bar has a **collapse** control that hides the pane while keeping its tabs - a theme-coloured **"Group 2 (N)"** chip then appears in the primary tab bar to restore it - and a **close** control that closes the group and all its tabs (with save prompts).
* **Drop a file into a specific pane.** Dragging a MIDI file from the file manager onto a pane opens it there; the target group is outlined while you drag.
* **Side-by-side comparison (Sync).** The secondary group's **Sync** toggle links the two views: scroll, zoom and the cursor/marker follow the left (master) document, and playback plays the left while both panes' cursors run together. The right is a read-only reference, but you can still pick its tab to toggle its own track/channel visibility (per-document) - ideal for lining up a cover against the original.
* **Session restore.** The open tabs of both groups, the split/collapsed state and the active tab are saved on exit and reopened on the next start - across normal restarts, theme-change restarts and auto-update restarts. (Never-saved documents can't be reopened by path, so they're offered for saving on close.)

### Fixed / Changed

* **View operations follow the focused pane.** Zoom, the playback cursor, measure/marker navigation, smooth-scrolling and the shared scrollbars now act on the focused editor group instead of always the primary one, so each split pane can be scrolled independently with the same bars.
* **Active editor group is highlighted.** When split, the focused group's tabs stay fully lit while the other group's tabs dim, making it obvious which side is active.
* **Clicking any tab focuses its group.** Clicking a tab now always focuses that editor group - including clicking the tab a group already has selected - so you no longer have to click into the note roll to move focus.
* **AI edits always land on the document they were started on.** If you switch tabs while MidiPilot (agent or simple mode) is working, its result is applied to the original document (and its selection), not whichever tab happens to be active when the response arrives. MCP sessions likewise bind to the document they are working on, so a read-then-edit stays on the same document across tab switches (the `get_editor_state` tool re-syncs the session to the active document). Closing that document mid-run safely stops the run / unbinds the session.
* **Selection is per-pane.** Each pane draws its own document's selection (and only the focused pane draws the tool overlay), so selecting in one group no longer paints a "ghost" selection in the other.
* **Closing prompts every unsaved tab.** Quitting now offers to save *all* unsaved documents across both groups, not just the active one - and cancelling the save dialog no longer discards the document.
* **Live collaboration stays single-document.** While a LAN/WAN session is active the tabs are locked to the shared document (other tabs, the tab tools and File New/Open are disabled, and in a split the non-session pane is frozen); everything unlocks again when the session ends. This keeps live collaboration on the proven single-document model.

</details>

---

## [1.8.2] - 2026-06-14 - Local AI, MCP Tools & Editor Polish

### Summary

* **Run MidiPilot locally and free with Ollama.** MidiPilot now has a first-class **Ollama (local)** provider - point it at your own [Ollama](https://ollama.com) install for a 100% local, private, no-API-key, no-cost copilot. (The provider first shipped quietly in 1.8.1.1; this release documents it and adds the polish below.) You install Ollama and pull a model yourself - no harder than getting a cloud API key - and the manual walks through it.
* **More capable MCP / Agent tools.** Two new tools - `get_selection` (read the current selection with per-event indices) and `remove_track` - plus clearer error messages for malformed tool calls. Both the in-app Agent and external MCP clients can now act on the selection directly (e.g. "delete every second selected note") and remove tracks.
* **Modern grid snap.** The Magnet tool can now hard-snap notes to the nearest grid line - including when drawing - like a DAW, with the previous behaviour kept as a "Legacy" option.

<details>
<summary>Full Changelog - Local AI</summary>

### Added

* **Modern grid snap (snap-to-grid when drawing notes).** The Magnet tool now offers two behaviours, switchable under *Settings -> Additional MIDI Settings*: **Modern** (default) hard-snaps to the nearest grid line - including when **drawing** new notes, like a DAW - while **Legacy** keeps the old magnetic pull that only engaged within a few pixels of a grid line. Applies consistently to drawing, moving and resizing (all share one snap path). Works together with the Note Duration setting: the note's start snaps to the grid, its length follows the chosen duration.
* **MCP server hardening + two new tools (shared with Agent Mode).** The MCP tool set and the in-app Agent share the same definitions, so both gained:
  * **`get_selection`** - returns the user's currently selected events with full details and a 0-based index per event (the index `delete_events_by_index` expects). MCP clients previously only saw a selection *count*, never the events, so they couldn't act on specific selected notes; now they can.
  * **`remove_track`** - deletes a track and its events (guards the file's last track), the missing counterpart to `create_track`.
  * **Argument validation:** tool calls with a missing required parameter now return a clear "missing required parameter(s): X" error instead of a confusing tool-specific failure (e.g. a misnamed `move_events_to_track` argument used to report "Invalid target track index").
* **Ollama (local) provider.** Selectable in MidiPilot AI settings and in the chat-footer provider combo; auto-fills the base URL `http://localhost:11434/v1` and needs no API key. Tool-capable models drive Agent Mode locally. Documented in the manual (MidiPilot -> Supported Providers -> Local AI with Ollama) and the README provider table.
* **Installed-model picker for Ollama.** The model refresh now queries Ollama's native `/api/tags` (instead of the OpenAI-compat `/v1/models`, which returns only model ids), so the dropdown lists your installed models with **size badges** (e.g. `qwen3.6:latest (36.0B, 22.0 GB)`), flags tool-capable models for Agent Mode, and skips embedding-only models.
* **Ollama in Manage Favourites and Prompt Profiles.** The favourites picker now has an Ollama tab, and Prompt Profiles can target Ollama models, so per-provider favourites and per-model system prompts work for local models too.

### Fixed / Changed

* **Model picker is no longer accidentally editable.** The MidiPilot footer model selector was an editable combo, so clicking into it and typing replaced the label - and with the new size badges that label is "name (8.0B, 9.6 GB)", not the model id - which could be sent as a bogus model name. It is now read-only: pick from the list (long names elide with the size badge dropping first; the full name is in the dropdown and tooltip). Custom model names are still entered in Settings.
* **Agent Mode can delete selected events by index.** Added a `delete_events_by_index` tool (also exposed over the MCP server) that deletes specific events from the current selection by their 0-based index - e.g. "delete every second selected note" via indices `[1,3,5,...]`. This closes a parity gap: Simple Mode already had this, but the Agent only had range-based deletion, so it had to approximate selection-relative deletes by rewriting tick ranges - which capable models handled but smaller/local models often could not complete.
* **Reasoning-effort control for local models.** MidiPilot now sends a reasoning-effort value to Ollama on `/v1`, honouring the Thinking toggle (and defaulting to "low" when Thinking is off). Test Connection sends the same so it stays quick for any selected model.
* **Clear "Ollama not reachable" message.** A failed local connection used to say "check your internet connection" (which does not apply to `localhost`). It now states that the Ollama server isn't reachable and how to start it.

</details>

---

## [1.8.1.1] - 2026-06-04 - Hotfix: hardware-acceleration crash

### Summary

* **Crash on right-click with hardware acceleration enabled.** With **Settings -> Performance -> Hardware acceleration** turned on, right-clicking the piano roll with no events selected (e.g. while using the Measure tool to mark bars) crashed the editor instantly. Disabling hardware acceleration was the only workaround. Fixed - the context menu now behaves identically in both rendering modes.

<details>
<summary>Full Changelog - Hotfix</summary>

### Fixed

* **Stack overflow when opening the piano-roll context menu under OpenGL** - in hardware-accelerated mode the matrix is drawn by an `OpenGLMatrixWidget` wrapper that forwards events to a hidden internal `MatrixWidget`. When the right-click produced no menu (nothing selected, as with the Measure tool), the internal widget left the `QContextMenuEvent` un-accepted, so Qt propagated it back up to the wrapper, which forwarded it down again - an unbounded loop that overflowed the stack (`0xc00000fd`). The wrapper now accepts the event after forwarding, and the no-menu paths in `MatrixWidget::contextMenuEvent` accept it too, so the event can no longer bounce between parent and child. Software-rendering mode was never affected.

</details>

---

## [1.8.1] - 2026-06-03 - Bugfixes & Hardening

### Summary

* **Commodore 64 / SID fixes.** The `SF2 ⟷ EMU` engine switch no longer crashes when flipped during playback; exporting a C64 tune in SoundFont mode now renders the real C64 timbres instead of a crackle; Emulation is only offered when a `.sid` is actually open (SoundFont mode still works on any MIDI); and loading a different file (e.g. a Guitar Pro song) after a SID no longer keeps the C64 SoundFont playing - it falls back to your General MIDI SoundFont (auto-loaded from the soundfonts folder if needed), or the system GS Wavetable.
* **Authentic SID audio export.** With the C64 **Emulation** engine active, exporting audio now renders the *original `.sid`* through the cycle-accurate **libsidplayfp** engine - the real chip sound, in WAV / OGG / FLAC / MP3 - instead of the converted MIDI, mirroring what you hear on playback. No SoundFont needed and nothing extra to pick (SoundFont mode and other files export as before).
* **Code-review hardening (deferred 1.8.0 findings, re-verified and fixed).** A batch of confirmed robustness bugs: an out-of-bounds read on a truncated `.gpx`, a recorded-but-unfinished-note leak, a MusicXML duration overflow on huge values, an auto-update that could brick the install if extraction failed, two FFXIV/Guitar-Pro UI/parse edge cases, and three playback-thread data races (the FFXIV bard-note timing, the FFXIV equalizer table, and the SID renderer) now guarded.
* **Smaller download.** The Windows build no longer ships Qt's FFmpeg media backend (~15 MB): playback uses the native audio backend and audio export runs through FluidSynth/libsndfile + LAME, so nothing needs it. The portable ZIP is correspondingly lighter.

<details>
<summary>Full Changelog - Bugfixes & Hardening</summary>

### Added

* **Authentic SID audio export** - when the C64 **Emulation** engine is active with a `.sid` loaded, audio export renders the real tune through the libsidplayfp engine (`sidfp::Renderer`) instead of the converted MIDI, so the exported audio matches Emulation playback rather than the SoundFont conversion. Chosen automatically (no source picker - if EMU is the live engine, the export is the SID, like every other format); SoundFont mode and non-SID files export the converted MIDI as before. Supports WAV / OGG / FLAC (via the bundled libsndfile, loaded dynamically) and MP3 (temp WAV → LAME), requires no SoundFont, and renders the whole tune (per-measure/selection ranges are disabled for this path - a SID has no random access). The mono LAME path was also fixed so mono sources no longer encode as stuttering/scratchy MP3.

### Fixed

* **C64 engine switch crashed during playback** - flipping `SF2 ⟷ EMU` (or the C64 button) while a tune played tore down the FluidSynth synth / MIDI output under the player thread (use-after-free, 0xc0000005). The transport is now stopped before any engine handover; the same guard was applied to FFXIV SoundFont mode.
* **C64 SoundFont export played the wrong sound** - exporting audio in C64 SoundFont mode rendered raw GM / crackle instead of the C64 waveform timbres, because the offline export callback didn't apply the C64 program remap (and wasn't installed in C64 mode at all). Export now matches live playback.
* **Emulation offered without a SID** - the `SF2 ⟷ EMU` switch and the Settings radio now lock Emulation unless a `.sid` is the open file (Emulation plays the original `.sid`; SoundFont mode is unaffected and still works on any MIDI).
* **Stale C64/FFXIV SoundFont after switching files** - loading a non-SID file (e.g. Guitar Pro) while a C64/FFXIV SoundFont was active left that SoundFont playing the new song; with no special mode active the engine now falls back to a General MIDI SoundFont (auto-loaded from the soundfonts folder if one is present), or the system GS Wavetable.
* **[CORE-002] GPX out-of-bounds read** - a truncated/crafted `.gpx` could read past the BCFZ decompression buffer (crash). The bit-stream reader is now bounds-checked.
* **[CORE-004/005/006] Playback-thread data races** - three latent races where the player/audio thread and the GUI thread touched shared state without a lock: the FFXIV bard-accurate min-note-length bookkeeping (its deferred note-off fires on the GUI thread while the player thread processes notes), the FFXIV equalizer's per-program table, and the SID renderer's voice-mute state. All three are now serialised with a mutex. (Could surface as a rare stuck/cut note in bard playback, a crash while dragging an equalizer slider during playback, or a glitch when muting a voice mid-SID-tune.)
* **[CORE-007] Recording leak + stale pairing** - stopping a recording with a held note leaked the orphan note-on and left a stale entry in the note-pairing map (could mis-pair a later recording); the orphans are now freed.
* **[CORE-008] MusicXML duration overflow** - an unusually large `<duration>` could overflow 32-bit math and corrupt the timeline; it is computed in 64-bit now.
* **[CORE-009] Auto-update could brick the install** - a failed or timed-out ZIP extraction was treated as success, potentially leaving no runnable executable. The updater now restores the previous EXE and aborts on any extraction failure.
* **[CORE-010] FFXIV equalizer button** - stayed enabled after a declined FFXIV-mode enable; it is now disabled with the mode.
* **[CORE-011] Guitar Pro repeat parse** - a corrupt repeat-alternative byte caused an undefined-behaviour bit shift; the value is now clamped.
* **[CORE-012] Tempo-map null guard** - a defensive null check in `MidiFile::tick` ran one step after the dereference it was meant to protect; reordered.
* **Disabled checkboxes / radio buttons looked active** - every theme dimmed only the little indicator, not the label text, so a disabled option (e.g. an export range that doesn't apply) stayed full-brightness. Disabled checkbox / radio-button text is now muted in all themes.

### Changed

* **Trimmed the Windows download (~15 MB).** Dropped Qt's unused FFmpeg media backend (`ffmpegmediaplugin.dll`) from the package - MidiEditor uses `QAudioSink` (native Windows audio backend) plus FluidSynth/libsndfile + LAME for export, and never QMediaPlayer/QMediaRecorder, so the ffmpeg backend was dead weight. SID playback (SF2 + Emulation) and WAV/OGG/FLAC/MP3 export are unaffected.

</details>

---

## [1.8.0] - 2026-06-01 - Commodore 64 / SID Support

### Summary

* **Commodore 64 / SID support (Phase 42).** Open a `.sid` tune like any other file and edit it as MIDI, and hear it the way it was meant to sound. The importer turns a SID's three voices into a multi-track MIDI (one track per voice plus a dedicated percussion track) with note durations, velocities and arpeggios reconstructed from the chip's register stream.
* **Two ways to play a C64 tune, one toolbar button.** A new **C64 button** plays the tune in whichever mode you pick under **Settings → MIDI I/O → Commodore 64 / SID**:
  * **SoundFont** - plays the *converted MIDI* through a Commodore 64 SoundFont so it uses real C64 waveform timbres (pulse, sawtooth, triangle, noise) instead of General MIDI instruments. The C64 SoundFont **downloads itself on first use** (like the FFXIV font) if you don't already have one.
  * **Emulation** - plays the *original `.sid`* through the cycle-accurate **libsidplayfp** engine for authentic chip audio. It is driven by the normal transport: **Play** starts from the cursor, **Stop** / **Pause** and seeking work as usual, the piano-roll cursor follows the music in real-time sync, **muting a channel or a track silences the matching SID voice live**, and playback stops at the end of the note roll instead of looping forever.
* **Pick the engine the easy way.** The first time you turn C64 mode on, a one-time prompt asks whether to use SoundFont or Emulation and remembers it; the C64 SoundFont (~11 MB) is fetched in the background so either engine works instantly later. A retro **`SF2 ⟷ EMU` toolbar toggle** (shown only while C64 mode is active) flips the engine without opening Settings - the toggle, the prompt and the Settings radio all stay in sync.
* **Authentic RSID import.** Interrupt-installing tunes (Arkanoid, RoboCop, Great Giana Sisters, …) that the lightweight importer can't follow are now imported accurately through the libsidplayfp engine. SID tunes loop forever, so a musical loop detector trims the import to intro + one loop, with a configurable fallback length (Settings) when no clean loop is found.
* **MusicXML export (Phase 43).** **File → Export MusicXML…** writes the current song as a MusicXML score, openable in MuseScore, Finale, Sibelius and Dorico. Since MIDI stores no notation, the exporter *reconstructs* it: per-track parts, measures from the time signature, note values + dots, rests, ties across barlines, chords, clefs, and enharmonic spelling from the key. v1 is a single voice per part on a 1/16 grid (notes/rhythm/instruments/tempo/key correct and openable everywhere - not publication-perfect engraving); the `.mxl` (compressed) container and Guitar Pro export are planned follow-ups.
* **Retro cursor-time display (Phase 41).** An opt-in toolbar widget shows the edit-cursor time - or the live playback time, media-player style - as retro seven-segment digits on a dark bezel. **Left-click** cycles the readout: position, total length, remaining (countdown), tempo (BPM), and musical bar.beat + time signature. **Right-click** cycles the LED colour theme (Amber, Blue, Green, Sakura, Mono, Red). Adaptive `MM:SS`, widening to `H:MM:SS` past an hour. Added / positioned via Customize Toolbar like the MIDI Visualizer and loaded by default; the chosen readout and colour both persist across restarts.
* **Fixes from a code-review pass (pre-existing bugs).** A toolbar widget could crash after you removed it via Customize Toolbar or switched theme (the widget was freed on toolbar rebuild but its pointer left dangling), and FFXIV SoundFont Mode could leave your MIDI output switched to the built-in FluidSynth if you declined the SoundFont download. Both fixed - see *Fixed* below.

<details>
<summary>Full Changelog - Commodore 64 / SID Support</summary>

### New Features

* **Phase 42 - SID import** - `.sid` is now an Open format. A Qt-free converter core under `src/converter/Sid/` parses the PSID/RSID container (`SidFile`), and for **PSID** tunes a from-scratch cycle-stepped 6502 emulator (`Mos6502`) runs the tune's init + play routines at the C64 frame rate (`SidCapture`, 50 Hz PAL / 60 Hz NTSC) and snapshots the `$D400-$D418` register file every frame. `SidReconstruct` turns those frames into notes: gate bit → note on/off, oscillator frequency → MIDI pitch (via the tune's clock), ADSR sustain → velocity and the release nibble → a modelled note-release tail, mid-note pitch changes while gated → new notes (arpeggios). Hard-restart artifacts (TEST-bit frames, 1-frame blips) and ring-modulation frames (inharmonic pitch) are filtered so they don't spawn phantom notes. A voice's multiplexed noise drum hits route to a dedicated 4th **SID Percussion** stream. `SidMidiWriter` emits a format-1 SMF (conductor + three voice tracks + percussion, voice → MIDI channel) which is loaded straight into the editor.
* **Authentic RSID import via libsidplayfp** - RSID tunes that install their own interrupt player need full C64 hardware emulation, so they are imported through the vendored **libsidplayfp 3.0.1** cycle-accurate engine: the engine plays the tune while an adapter captures the per-frame SID register writes, which then feed the same loop-detection → reconstruction → SMF pipeline. PSID tunes keep using the lightweight built-in emulator (fast). The slower RSID render shows an animated progress dialog.
* **Loop detection** - SID tunes have no intrinsic length (they loop forever). `SidCapture::detectLoopEnd` derives a per-frame musical signature (gate + coarse pitch + waveform class across the three voices, with tolerance for LFO/vibrato jitter), finds the smallest repeating period at the tail and trims the capture to intro + one loop. When no clean loop is found the importer falls back to a configurable window (default 240 s).
* **C64 SoundFont Mode** - a toolbar toggle that plays the *converted MIDI* with authentic C64 timbres. It remaps the importer's lead/percussion programs onto a C64 SoundFont's waveform presets (pulse / sawtooth / triangle / noise), isolating the C64 SoundFont while active and restoring the previous (General MIDI) selection when switched off (`C64SoundFontHelper`, mirroring the FFXIV SoundFont mode). `FluidSynthEngine` tracks each channel's pre-remap program so toggling the mode live re-voices every channel instantly instead of crackling on a single noise preset. Enabling the mode without a C64 SoundFont installed offers an **auto-download** (`Commodore_64.sf2`, added to the SoundFont download catalog) and switches the MIDI output to FluidSynth, exactly like FFXIV SoundFont Mode.
* **Emulation-mode polish** - the **MIDI Visualizer** and the **retro time display** now animate during authentic SID playback too (they are normally fed by the MIDI player thread, which doesn't run in Emulation mode; both are now driven from the SID position). Switching the engine radio in Settings while C64 is active hands the active state to the chosen engine immediately. The time display now defaults to the **Blue** LED theme.
* **Authentic SID playback (Emulation mode)** - plays the original `.sid` through libsidplayfp's engine to a `QAudioSink`. It is fully transport-controlled: arming is the C64 button (glow = armed), then **Play** renders from the cursor position, **Stop** / **Pause** stop (Pause parks the cursor), and the matrix playback cursor follows the audio in **exact real-time sync**. **Channel mute and track mute** mirror onto the three SID voices live (muting a channel, or muting every track that drives a voice, silences that voice; hiding is purely visual). Playback **auto-stops at the end of the note roll**.
* **One button, mode in Settings** - a single **C64 toolbar button** triggers whichever engine the **Settings → MIDI I/O → Commodore 64 / SID** radio selects (SoundFont or Emulation), plus a *default SID import length* spinbox for the no-loop fallback. Switching the engine while C64 is active hands the active state over to the chosen engine immediately. The button is dark-mode-readable: the original colour Commodore logo on a light chip with an accent glow when active, a legible silhouette when off.
* **Engine picker, toolbar switch & SoundFont prefetch** - a new `C64Mode` helper is the single source of truth for the engine choice (the Settings radios, the toolbar switch, the first-use picker and the C64 button all route through it, so the handover logic lives in one place and they stay in sync via a `modeChanged` notifier). On first C64 use a one-time `QMessageBox` picker (SoundFont / Emulation) is shown and persisted (`C64/modeChosen`); choosing Emulation also kicks off a silent background download of `Commodore_64.sf2` into the soundfonts folder (announced in the picker) so a later switch to SoundFont is instant. New code-drawn `C64ModeSwitchWidget` (a glowing retro `SF2 ⟷ EMU` rocker) registers as the `c64_mode_switch` toolbar action and toggles its own QToolBar action visibility so it only appears while C64 mode is active.

### Implementation Notes

* **libsidplayfp 3.0.1 vendored** under `third_party/libsidplayfp/` (the self-contained *sidlite* SID emulator, ROM-free) and built as a static library, with thin Qt-free adapters (`SidFpCapture` for import register-capture, `SidFpPlayer` for PCM playback). No new runtime DLL beyond Qt's multimedia plugins.
* **Real-time audio pacing** - the playback renderer carries any per-call frame surplus forward in a leftover buffer instead of discarding it, so no emulated SID-time is ever skipped and the audio plays at exact real time (keeping the real-time cursor locked to the music).

### Test Harness

* **5 new SID unit tests** - `test_sid_file`, `test_sid_cpu`, `test_sid_capture`, `test_sid_reconstruct`, `test_sid_midiwriter` cover the container parser, the 6502 emulator, the capture loop + loop detection, the note reconstruction heuristics, and the SMF writer. With the MusicXML-export test (below) the full suite is **49/49 green**.

### Files (Phase 42)

* `src/converter/Sid/` *(new)* - `SidFile`, `Mos6502`, `SidCapture`, `SidReconstruct`, `SidMidiWriter`, `SidImporter`.
* `third_party/libsidplayfp/` *(new, vendored)* - libsidplayfp 3.0.1 + `adapter/SidFpCapture.{h,cpp}` + `adapter/SidFpPlayer.{h,cpp}` + CMake static-lib target.
* `src/midi/SidAudioPlayer.{h,cpp}` *(new)* - transport-controlled authentic playback (QAudioSink pull-mode), voice muting, real-time position.
* `src/gui/C64ToggleWidget.{h,cpp}`, `src/gui/C64SoundFontHelper.{h,cpp}` *(new)* - toolbar button + SoundFont-mode orchestration.
* `src/gui/MidiSettingsWidget.{h,cpp}` - the Commodore 64 / SID settings block (engine radio + default import length + immediate engine handover).
* `src/midi/FluidSynthEngine.{h,cpp}` - C64 SoundFont mode + per-channel program remap.
* `src/gui/MainWindow.{h,cpp}`, `src/gui/MatrixWidget.cpp`, `CMakeLists.txt` - `.sid` Open dispatch + progress dialog, transport routing to SID, cursor follow, channel/track → voice mute, Qt6::Multimedia + sidplayfp link.

### Added - MusicXML Export (Phase 43)

* **MIDI → notation engraver** - a new `score::MidiToScore` core (`src/converter/Score/`) reconstructs notation from flat MIDI: builds the measure grid from the time signature, quantises to a 1/16 + dotted grid, fills rests so every measure is complete, splits notes across barlines into tied notes, groups same-onset notes into chords, picks a clef from each part's median pitch, and spells pitches enharmonically from the key signature (sharps for sharp keys, flats for flat keys). Output is a `score::Score` IR. The engraver is split into a pure `buildScore(ScoreInput)` (unit-tested) and a `MidiFile`-coupled `extractInput()`/`build()`.
* **MusicXML writer** - `MusicXmlWriter` (`src/converter/MusicXml/`) serialises the `Score` IR to MusicXML 4.0 `score-partwise` via `QXmlStreamWriter`: part-list with MIDI instrument hints, per-measure `<attributes>` (divisions/key/time/clef, emitted only where they change), notes/rests with `<type>`/`<dot>`/`<tie>`/`<tied>`, `<chord/>`, and `<sound tempo>`/metronome directions.
* **UI** - **File → Export MusicXML…** (`MainWindow::exportMusicXml`), enabled whenever a file is open, writing a plain-text `.musicxml`. One writer covers the whole notation ecosystem (MuseScore/Finale/Sibelius/Dorico all import MusicXML), so a dedicated MuseScore writer is unnecessary.
* **Tests** - `test_musicxml_export` (new) covers note-value mapping, dotted values, ties across barlines, rest filling, chords, enharmonic spelling in sharp/flat keys, and the writer's MusicXML fragments. The engraver core links without the MidiFile tree, so the test stays narrow.

### Added - Retro Cursor Time Display (Phase 41)

* **Phase 41 - Cursor Time Display** - new `TimeDisplayWidget` (`src/gui/`), a self-sizing toolbar widget with a custom-painted seven-segment renderer: anti-aliased beveled segments, a soft per-segment glow over dim "ghost" segments, a colon that blinks during playback, and a rounded dark bezel with a subtle sheen. Time source is `MidiFile::msOfTick(cursorTick())` while idle (refreshed on `cursorPositionChanged`) and `PlayerThread::timeMsChanged` during playback (snapped back to the cursor on `playerStopped`) - the same signals that already drive the lyric timeline / voice lane. Five readouts cycle on left-click (`POS` / `LEN` / `REM` / `BPM` / `BAR`); `BAR` shows `bar.beat num/den` from `measure()` + `meterAt()`, `BPM` from the last `TempoChangeEvent` at/before the tick. Right-click cycles six LED colour palettes. Both the readout mode and the colour persist in `QSettings` (`View/timeDisplayMode`, `View/timeDisplayTheme`).
* **Toolbar integration** - registered as the `time_display` action in `LayoutSettingsWidget` (available-actions list + every default layout) and built on demand in all four toolbar-build paths, exactly like the MIDI Visualizer. A migration step in `MainWindow` injects it into existing saved toolbars so it appears (enabled) without a Reset to Default.

### Files Modified

* `src/gui/TimeDisplayWidget.{h,cpp}` *(new)*, `src/gui/TimeDisplayFormat.h` *(new)* - the widget + its pure, unit-tested format/mode helpers.
* `src/gui/LayoutSettingsWidget.cpp` - `time_display` added to the available-actions list and all default toolbar layouts.
* `src/gui/MainWindow.{h,cpp}` - widget member + `time_display` action registration; on-demand instantiation in all toolbar-build paths with playback / cursor signal wiring; `setFile()` rebind; play() / record() reconnect; migration of existing saved layouts.
* `tests/test_time_display_format.cpp` *(new)*, `tests/CMakeLists.txt` - the format test executable.
* `Planning/02_ROADMAP.md` - Phase 41 specification.
* `manual/cursor-time-display.html` *(new)* - dedicated manual page (with screenshots + a themes/modes GIF); `manual/navigation.js` + `manual/docs-index.html` - sidebar entry (Editor group) + section card.

### Fixed

* **Toolbar widget crash on rebuild** - removing a toolbar widget (Cursor Time, MIDI Visualizer, Lyric Visualizer, FFXIV voice gauge, the C64/FFXIV/MCP toggles) via Customize Toolbar, or switching theme, then opening a file or stopping playback could crash: the widgets are destroyed when their toolbar is rebuilt, but only the MIDI-Visualizer pointer was being cleared, leaving the others dangling. All on-demand toolbar pointers are now cleared on every rebuild (`MainWindow::nullOnDemandToolbarWidgets`).
* **FFXIV SoundFont Mode left the MIDI output switched on cancel** - turning on FFXIV SoundFont Mode without the bard SoundFont installed and then declining the download dialog left the MIDI output switched to the built-in FluidSynth (and persisted) even though the mode wasn't enabled. The previous output device is now restored when the enable is aborted (matching the C64 SoundFont mode behaviour).
* **Saving an imported file could overwrite the original (data loss)** - pressing **Save** (Ctrl+S) on a file opened from an import-only format (SID, Guitar Pro, MML/3MLE, MusicXML, MuseScore) wrote a Standard MIDI file straight over the original on disk, since `MidiFile::save()` always emits MIDI bytes. The result destroyed the source file and left a `.sid`/`.gp5`/... that no longer re-imported. **Save** now detects an import-only path and redirects to **Save As** (pre-filled with `.mid`) after a one-time notice, so the original is never clobbered; once saved as `.mid`, Save works normally. (The list of import-only formats is now a single shared helper, also used by the collaboration shared-copy path, which had the same workaround but was missing `.sid`.)

</details>

---

## [1.7.2] - 2026-05-25 - Show Mode, In-Session Chat & Follow-the-Host

### Summary

* **Show Mode is now a first-class session type.** When you start a LAN or WAN session a mode picker asks Edit (everyone can edit, original behaviour) or Show (one peer at a time holds "the hat" = editing rights). Use cases: tutorial streams, MIDI code review, classroom teaching, AI walkthroughs. Strict request-and-approve hat passing, host-side hunk validation against the current presenter, and a 30 s heartbeat deadline after which the host can reclaim the hat from a silent presenter.
* **In-session chat side-channel** - a "Chat" tab in the Collaboration sidebar that's only visible while a Live session is active. Lightweight: plain UTF-8 text, host-side 4 KB cap + 200 ms-per-sender rate limit, 500-message in-memory scrollback, no persistence. Unread badge + tab-text blink when messages arrive on another tab. Same wire transport as MIDI hunks (no new connection).
* **Follow-the-host viewport sync** - viewers see exactly what the presenter is looking at, regardless of window size or zoom. Local matrix auto-fits to the presenter's visible region (~5% padding) so a viewer with a different resolution doesn't snap to the top of the piano roll. Track + channel visibility, edit cursor, active tool name, and the presenter's selected notes all mirror onto every viewer's screen. Playback start / stop is also synced - when the presenter presses Play or Stop, every viewer's player follows at the presenter's cursor position (each peer through their own audio output).
* **Show-Mode UI lock for viewers** - the matrix accepts no tool input, MidiPilot's input field is disabled with an explanatory placeholder, the MCP server rejects `tools/call` with a structured error (read-only `midi://*` resources stay reachable), and the Edit / Tools / Midi menus + the toolbar widget are greyed out. View-only Playback / Help / chat / scroll / Piano-key preview stay live.
* **Version-mismatch warnings** - every `hello` and `sessionWelcome` frame now carries an `appVersion` field. v1.7.2 hosts detect older joiners (pre-1.7.2 → missing field) and surface a modal popup naming the peer + the features the older build won't see. v1.7.2 joiners detect older hosts via the missing `sessionWelcome` frame and show the symmetric warning. **Future-version mismatches (1.7.2 ↔ 1.8.0 etc.) appear as a delayed status-bar tip on both sides.** Lesson learned: every wire protocol should carry a version field from v1.0 - the v1.7.0 omission means v1.7.0 / v1.7.1 are forever the "blind generation".
* **Hat-pass UI** - new menu entries *Pass the hat to...*, *Yield the hat* (gives the hat back to the host without picking a specific successor), *Request the hat* (viewers), and *Take the hat* (host privilege after the silence deadline). Incoming hat requests show as a modal accept/decline prompt on the presenter; failed transfers (target peer disconnected) bounce back as a status-bar toast. Status-bar carries a 🎩 PRESENTING or 👀 Watching `<name>` indicator while in Show mode.
* **Mid-session mode toggle (host-only)** - new Collab menu entry *Switch to Show mode* / *Switch to Edit mode* (shortcut **Ctrl+Shift+M**) lets the host flip the active session between modes without leaving and re-starting. Use case: two peers co-editing in Edit mode, one wants to demo something briefly - host toggles into Show, becomes the presenter, demos / passes the hat as needed, then toggles back to Edit and everyone resumes co-editing. The Show-mode UI lock (matrix, MidiPilot, MCP, menus, toolbar) engages and disengages live on every peer as the host flips.
* **Test harness extended** - `test_session_mode` (46 cases) covers the entire Show-Mode + chat + version-mismatch + viewState + playback + mode-switch + yield-hat wire vocabulary, including UTF-8 multibyte chat payloads and legacy-frame fallbacks for every frame type. Full suite: **42/42 green** (41 from v1.7.1 + the new SessionMode test executable).

<details>
<summary>Full Changelog - Show Mode, Chat & Follow-the-Host</summary>

### New Features

* **Phase 9.9 - Show Mode (§15.2)** - session-wide editing-rights model added to `LanLiveSession`. New `LiveSession::Mode { Edit, Show }` enum (header-only `src/collab/SessionMode.h` so it's unit-testable without dragging the LanLiveSession dep tree in). Mode is locked at session start - the host picks via a mode-picker `QMessageBox` before `startHosting{,Wan}` runs, the joiner adopts via a new `sessionWelcome` frame that's the host's first response to the joiner's `hello`. Strict hat-passing: only the current presenter can broadcast `hatTransferred`, host-side validator rejects any `hunks` frame from a non-presenter machineId with an `unauthorisedHunkDropped` diagnostic signal. Three frame types added: `requestHat`, `hatTransferred(reason: transfer | host-takeover)`, `hatRejected`. Race-resolution rule per §15.2: if a `requestHat` arrives at the host AFTER the requester became the presenter (transfer crossed on the wire), the request is silently dropped. Host-takeover privilege is sender-locked (`fromPeer == nullptr` check) so a remote peer can't ship `{reason: "host-takeover"}` to escalate.
* **Phase 9.9c - Show-Mode viewer lock (§15.2)** - in Show mode + viewer state: `MatrixWidget::setEditingLocked(true)` suppresses tool-driven mouse press/move/release (piano-key preview + scrolling stay live, per design); `MidiPilotWidget::setShowModeLocked(true)` disables the input field with an explanatory placeholder (chat history stays visible so AI walkthroughs are readable); `McpServer::handleToolsCall` returns a structured `"Local editor is in Show Mode (viewer)..."` error; the Edit / Tools / Midi menus + the entire toolbar widget are disabled via `menuAction()->setEnabled(false)` and `_toolbarWidget->setEnabled(false)`. Playback menu stays enabled so Space-bar play/pause works for local-only preview.
* **Phase 9.9d - Hat-pass UI** - new actions in the Collab menu: *Pass the hat to...* (presenter-only; opens a `QInputDialog::getItem` listing currently-connected peers with their display names from `connectedPeerInfo()`), *Yield the hat* (presenter-only, non-host; sends a `yieldHat` frame that the host validates against `_presenterMachineId` and turns into a regular `hatTransferred(host, reason="yield")` broadcast), *Request the hat* (viewer-only; sends a `requestHat` frame, status-bar acknowledges), *Take the hat* (host-only; visible when `hostCanTakeHat() == true`, i.e. the presenter is no longer in the connected peer list). Presenter receives a modal Accept/Decline prompt on incoming requests. Transfer to a disconnected target returns a `hatRejected` frame surfaced as a status-bar toast. The `refreshCollabMenu` lambda dynamically shows/hides each action based on `isPresenter()` / role / `hostCanTakeHat()`.
* **Phase 9.9e - Show-mode status indicators** - the existing `_statusLiveSessionLabel` now appends `🎩 PRESENTING` (presenter) or `👀 Watching <name>` (viewer) while in Show mode. Successful hat transfers + the host-takeover variant emit transient status-bar toasts ("Hat is now held by Alice", "Host took the hat (presenter was silent)"). All driven from the new `LanLiveSession::sessionModeChanged` signal so the indicator updates AFTER `sessionWelcome` has been processed (the original `joined` signal fires too early, when `_mode` is still the Edit default).
* **Phase 9.9f - Follow-the-host viewState** - added during testing. New `viewState` wire frame sent by the presenter and re-broadcast by the host. Throttled to one frame per 250 ms in `LanLiveSession` (`_viewStateThrottle` QTimer coalesces a rapid drag-scroll burst into a single broadcast). Payload: viewport (startMs / startLine / scaleX / scaleY / **focusEndMs + focusEndLine**), track + channel visibility arrays, presenter's cursorTick, active tool's `toolTip()` display name, and an array of selected-event identity tuples `(tick, channel, line, type)`. Viewer applies via a new `MatrixWidget::fitToFocus(startMs, endMs, startLine, endLine)` method that derives the LOCAL scaleX/scaleY needed to fit the presenter's visible region into the viewer's pixel geometry with ~5 % padding, then centres the focus. This sidesteps the clamp-to-top problem that 1:1 scroll mirroring hit whenever the viewer's window was wider than the presenter's. Visibility + selection apply through new silent setters (`MidiTrack::setHiddenSilent`, `MidiChannel::setVisibleSilent` which correctly updates the `ChannelVisibilityManager` singleton, `Selection::setSelectionSilent`) so the viewer's undo history stays clean. Backward-compat: the focus-extents fields are -1 when absent, and the decoder falls back to the original 1:1 scroll mirroring.
* **Phase 9.9h - Mid-session mode toggle** - new `sessionModeSwitch {mode, presenterMachineId}` wire frame; host-only `LanLiveSession::switchSessionMode(SessionMode)` API + matching client-side `handleClientSessionModeSwitch` that updates `_mode` + `_presenterMachineId` and emits `sessionModeChanged` so the existing GUI lock machinery flips synchronously. MainWindow's Collab menu gains a single toggle action whose text reads "Switch to Show mode" or "Switch to Edit mode" depending on the current state; visible only when hosting. Edit → Show makes the host the initial presenter; Show → Edit clears the presenter pointer and releases every viewer's lock.
* **Phase 9.9g - Playback trigger sync** - new `playback {action: "start"|"stop", tickPosition: N}` wire frame. Presenter's Play / Stop click → broadcast to every viewer; viewer seeks to the carried tick and triggers its own `MidiPlayer::play()` / `stop()`. Server-side validator gates on `sender == presenterMachineId` (same rule as hunks + viewState). `_applyingRemotePlayback` re-entry flag in MainWindow stops the viewer's local play/stop from re-broadcasting back to the presenter. Deliberately a one-shot trigger: no wall-clock alignment, no continuous re-sync, no playhead-position broadcast (initial latency 50-200 ms and longer-playback drift accepted as good-enough for tutorial / demo use). Each peer plays through whatever audio output is configured locally; an un-configured viewer gets the editor's existing "configure your MIDI output" dialog on first trigger.
* **Phase 9.11 - In-session chat side-channel (§15.3)** - new `chat` wire frame: `{sender, displayName, text, timestamp}`. Host validates 4 KB UTF-8 cap + 200 ms-per-sender rate limit (per-machineId table in `_lastChatMsBySender`), then re-broadcasts via `broadcastExcept` so the sender doesn't see their own message echoed (already appended optimistically locally). New `src/gui/collab/CollabChatWidget.{h,cpp}` (QTextEdit scrollback + QLineEdit input + Send button); 500-message in-memory cap with the oldest block trimmed when exceeded; per-sender colour styling (own messages in accent blue, others in neutral); local-timezone HH:mm timestamp formatting; defensive HTML-escape on every message text so nothing in the wire can inject formatting. Tab added to `lowerTabWidget`; visible only while in an active session, auto-cleared on session end (no persistence per §15.3). Unread badge ("Chat (3)") on the tab title when the user is on another tab, plus a 600 ms `●` / `○` glyph-toggle blink for visual emphasis (width-stable across themes). Wire-format unit-tested for UTF-8 round-trip, type-field shape, decode of a frame with missing reason field, and the kChatTextMaxBytes / kChatRateLimitMsPerSender constants.
* **v1.7.2 §15.4 - Version-mismatch detection** - `appVersion` field added to both `hello` (joiner → host) and `sessionWelcome` (host → joiner) frames; the encoder reads it from the `MIDIEDITOR_RELEASE_VERSION_STRING_DEF` compile constant. Three signals: `LanLiveSession::peerVersionMismatch(peerName, peerMachineId, peerVer, ourVer)`, `hostVersionMismatch(hostVer, ourVer)`, `legacyHostDetected()`. The "legacy host" path triggers when ANY frame other than `sessionWelcome` arrives first on a freshly-joined client (v1.7.2+ hosts always ship `sessionWelcome` as their first reply to `hello`, so absence is a reliable pre-1.7.2 signal). MainWindow surfaces the warnings as **modal `QMessageBox::information` popups for the blind-generation case** (peer has no `appVersion` field, can't see our warnings either) and as **status-bar tips with a 600 ms delay for matched-but-different versions** (delay lets the immediate post-hello statusMessage emits land first so our warning isn't instantly overwritten). The lesson is now documented in a personal memory: every wire protocol should carry a version field from v1.0.

### Improvements

* **Mode-aware sync tick (§15.2)** - in Show mode + viewer state, `onSyncTick` early-returns without broadcasting any local hunks, BUT still advances `_lastSyncedSnapshot` / `_lastBroadcastEndTick`. Otherwise a viewer's accumulated local edits during the lock period would dump as one giant catch-up diff on the next hat-take. Combined with the existing host-side hunk validator, this is defence-in-depth: even if a buggy / older viewer's matrix lock fails, their broadcasts are dropped at both the sender and the receiver.
* **WAN auto-reconnect preserves Show-mode selection** - the existing `startHostingWan` retry path captured the file but not the mode, so a network blip on a Show-mode session silently downgraded to Edit on reconnect. The retry lambda now captures `SessionMode retryMode = _mode` before `leaveSession()` and re-passes it through.
* **`connectedPeerInfo()` accessor** - returns `(machineId, displayName)` pairs for the host's currently-connected peers. Used by the *Pass the hat to...* picker (`QInputDialog::getItem` over the labels) so the host doesn't have to type a machineId, plus by the status-bar 👀 Watching `<name>` lookup when the presenter is a remote peer.
* **`Tool::setToolChangedCallback`** - lightweight static-callback hook in `src/tool/Tool.cpp` so the GUI layer (specifically `MainWindow`) can trigger a `viewState` broadcast whenever the local tool changes, without polluting the tool module with QObject / GUI dependencies. Plain function pointer; MainWindow registers a static lambda that calls `broadcastLocalViewState()`.
* **`MatrixWidget::applyZoom`, `currentScaleX/Y`, `visibleEndMs/Line`, `fitToFocus`** - public zoom-state accessors + the fit-to-focus geometry calculator. `applyZoom` runs `calcSizes()` so subsequent scroll calls see the new scale; `fitToFocus` clamps required scale to `[0.05, 20.0]` (X) and `[0.10, 10.0]` (Y) so an extreme presenter zoom can't push the viewer into an unusable state.
* **Stale-v1.7.1 leftover fixed in Planning/09_COLLABORATION.md** - the "post-MVP" subsection still said "the v1.7.1 ship is just mode + hat-passing + UI lock"; corrected to v1.7.2 to match the actual ship.

### Test Harness

* **TEST-1.7.2-001 - `test_session_mode` extended to 46 cases** (was 14 in v1.7.1):
  * **SessionMode enum** - wire-string round-trip, case-insensitive parsing, unknown-value fallback to Edit (forward-compatibility), null-out-pointer safety in the decoder.
  * **sessionWelcome JSON** - type field presence, mode + presenter round-trip, empty-presenter handling, decode of frame with missing fields (defaults to Edit), null-pointer decode, appVersion present-when-supplied / omitted-when-empty / round-trip / legacy-decode-as-empty-string.
  * **Hat-pass frames** - `requestHat` field shape + decode round-trip, `hatTransferred` field shape + empty-reason-defaults-to-transfer + host-takeover reason + decode of missing-reason (legacy → "transfer"), `hatRejected` shape + decode.
  * **Chat frame** - type + field shape, UTF-8 multibyte round-trip (German Umlaute + CJK + emoji), multi-line text round-trip, wire-serialization end-to-end, kChatTextMaxBytes / kChatRateLimitMsPerSender constants pinned at 4096 / 200 so a future regression would fail the build.
  * **viewState frame** - type + sender shape, focus-extents round-trip, legacy-absent-fields decode to safe defaults (focusEndMs/Line = -1, scaleX/Y = 1.0), selection tuple list round-trip, empty selection omitted from wire to save bytes.
  * **playback frame** - start + stop shape with carried tick position, decode round-trip, absent-tickPosition decodes to -1 sentinel, null-out-pointer safety.
  * **sessionModeSwitch frame** - host-only mid-session toggle: type + fields, Edit clears presenter pointer, decode round-trip.
  * **yieldHat frame** - empty-payload type marker (host infers yielder from peer-link machineId).

  Full suite: **42/42 green** (41 from v1.7.1 + the new SessionMode test executable).

### Files Modified

* `CMakeLists.txt` - version bumped to `1.7.2`.
* `README.md` - version bumped to `1.7.2`.
* `src/collab/SessionMode.h` *(new)* - header-only `LiveSession::Mode` enum + wire encode/decode for `sessionWelcome`, `requestHat`, `hatTransferred`, `hatRejected`, `yieldHat`, `chat`, `viewState` (incl. the `ViewportState` struct and `SelectedEventId` tuple), `playback`, and `sessionModeSwitch`. Pure JSON helpers, no QObject - keeps the unit-test build minimal.
* `src/collab/LanLiveSession.{h,cpp}` - public API additions: `mode()`, `presenterMachineId()`, `isPresenter()`, `connectedPeerInfo()`, `requestHat()`, `transferHatTo()`, `hostTakeHat()`, `yieldHat()`, `hostCanTakeHat()`, `sendChatMessage()`, `broadcastViewState()`, `broadcastPlayback()`, `switchSessionMode()`. New signals: `sessionModeChanged`, `hatRequested`, `hatTransferred`, `hatTransferRejected`, `unauthorisedHunkDropped`, `chatMessageReceived`, `chatMessageDropped`, `viewStateReceived`, `playbackTriggerReceived`, `peerVersionMismatch`, `hostVersionMismatch`, `legacyHostDetected`. New private handlers + a `_viewStateThrottle` QTimer + `_lastChatMsBySender` rate-limit table. `encodeHello` + `encodeSessionWelcome` now carry `appVersion`. `startHosting{,Wan}` take an optional `SessionMode` parameter (default `Edit`).
* `src/gui/collab/CollabChatWidget.{h,cpp}` *(new)* - the chat panel widget.
* `src/gui/MatrixWidget.{h,cpp}` - new `setEditingLocked`, `currentScaleX/Y`, `applyZoom`, `visibleEndMs/Line`, `fitToFocus`. Mouse press / move / release suppressed when `_editingLocked` is true. The lock co-exists with the existing `enabled` flag (which gates everything including piano-key preview).
* `src/gui/MidiPilotWidget.{h,cpp}` - new `setShowModeLocked(bool)` toggles the input field's enable-state and placeholder text; the four other `setEnabled(true)` re-enable sites (request finished / errored, model-incapable, agent finished / errored) now respect `_showModeLocked`.
* `src/gui/MainWindow.{h,cpp}` - mode picker `QMessageBox` before `startHosting{,Wan}`; the `applyShowModeLock` lambda toggles matrix lock + MidiPilot lock + the Edit/Tools/Midi menus + the toolbar; status-bar 🎩 / 👀 indicator; *Pass the hat to* / *Request the hat* / *Take the hat* menu actions; hat-request modal + transfer-rejected toast; Chat tab integration in `lowerTabWidget` with unread badge + theme-agnostic `●` / `○` glyph-toggle blink (width-stable, works in QSS-themed builds where `setTabTextColor` has no effect); version-mismatch warnings (modal for blind generation, delayed status-bar for version-diff); `broadcastLocalViewState` + `applyRemoteViewState` for the follow-the-host machinery, wired to `scrollChanged` / `actionFinished` / `cursorPositionChanged` / `sessionModeChanged` / the `Tool::setToolChangedCallback` hook. `play()` / `stop()` broadcast the playback trigger (presenter-only), `playbackTriggerReceived` connects to a viewer-side handler that seeks + starts / stops the local player with an `_applyingRemotePlayback` re-entry guard.
* `src/ai/McpServer.cpp` - `handleToolsCall` returns a structured `"Local editor is in Show Mode (viewer); editing is locked..."` error when the local peer is a viewer.
* `src/midi/MidiTrack.{h,cpp}` - new `setHiddenSilent(bool)`.
* `src/midi/MidiChannel.{h,cpp}` - new `setVisibleSilent(bool)` that ALSO updates the `ChannelVisibilityManager` singleton (not just the `_visible` mirror).
* `src/tool/Selection.{h,cpp}` - new `setSelectionSilent(QList<MidiEvent*>)` that bypasses the protocol-step recording.
* `src/tool/Tool.{h,cpp}` - new `setToolChangedCallback(ToolChangedFn)` static hook.
* `tests/CMakeLists.txt`, `tests/test_session_mode.cpp` *(new)* - the wire-vocabulary test executable.
* `Planning/02_ROADMAP.md` - the public collab overview: sub-phase status table flipped to ✅ shipped (1.7.2) for **9.9** Show Mode and **9.11** Chat, plus new rows for follow-the-host (**9.9f**), playback-trigger sync (**9.9g**), the mid-session mode toggle (**9.9h**) and the **§15.4** version handshake; the "What's next" section rewritten to reflect the v1.7.2 ship. This is the tracked doc to consult for the collab roadmap. (The detailed §15.2 / §15.3 design notes live in `Planning/09_COLLABORATION.md`, a local-only / gitignored design doc - same convention as `06_TEST_CASES.md` - so the inline `09_COLLABORATION` links resolve only in the author's working tree.)
* `manual/collab-show-mode.html` *(new)* + `manual/collab-chat.html` *(new)* - dedicated pages for the two new features, with placeholder slots replaced by real screenshots once captured. `manual/collaboration.html` overview gained a "Session features" section linking to both. `manual/collab-lan.html` + `manual/collab-wan.html` got a small callout pointing at the mode picker + chat. `manual/docs-index.html` gained section-cards for both. `manual/navigation.js` "Collaboration" sidebar group now includes Show Mode + In-session Chat. `manual/index.html` "What's New" rewritten for v1.7.2. dedash.py applied across the whole manual (78 em / en dash replacements in 5 files for consistent ASCII hyphens).

</details>

---

## [1.7.1] - 2026-05-14 - Bugfix: MidiPilot Stability & v1.7.0 Polish

### Summary

* **Fixed a MidiPilot crash when starting a new chat while a request was still running** - clicking *New Chat* (or being forced to, because a stalled Simple-mode request left the input disabled with no Stop button) deleted the live chat widgets out from under the in-flight streaming/agent callbacks, causing a use-after-free hang-then-crash. New Chat now aborts the running request cleanly first and never deletes widgets mid-callback (BUG-MIDIPILOT-001).
* **Simple mode now has a Stop button** - previously only Agent mode could abort an in-flight request; a stalled Simple-mode streaming response had no recovery path except New Chat (which then hit the crash above). Simple mode now mirrors the Agent send→stop button swap, and a stale internal "agent running" flag can no longer permanently swallow a Simple-mode response (BUG-MIDIPILOT-001).
* **MidiPilot empty/unconfigured state is properly centred** - before any API key is set, the *Welcome to MidiPilot* panel used to stick to the top with the input field floating in the middle of a big empty gap. It now occupies the chat area and is vertically centred, matching the configured layout (UI-MIDIPILOT-EMPTY-001).
* **"Agent (PR)" mode is no longer shown by default** - the experimental AI-as-PR-creator mode (apply-then-review) overlapped with Protocol undo (Ctrl+Z already reverts an entire agent run) and was visible even with collaboration disabled. It is now behind a compile-time flag (default off); the code path stays intact for future re-evaluation (BUG-COLLAB-041).
* **Corrected the WAN pairing-code keyspace math in the manual** - `collab-cloudflare.html` claimed 28⁴ ≈ 614 000 codes; the actual alphabet is 31 characters (A-Z minus I/L/O, plus 2-9) → 31⁴ ≈ 923 000 (BUG-COLLAB-036).
* **Removed a non-existent "Trace" logging level from the docs** - the v1.7.0 changelog / README / What's New described five levels ending in *Trace*; the real ladder is Off / Errors / Warnings / Info / Debug. Docs now match the code (BUG-COLLAB-040).
* **Hardened a latent Windows compile-break** - `<windows.h>` was included inside an anonymous namespace in `src/main.cpp`, which would break the `NO_CONSOLE_MODE` build the moment anyone enabled it (Win32 typedefs landed in anon-namespace scope). Moved above the namespace (BUG-COLLAB-035).
* **Release packaging robustness** - the CI workflow's LICENSE/README/CHANGELOG copy step now has `Test-Path` guards mirroring `release.bat`, so a missing top-level file degrades gracefully instead of hard-failing the packaging step under PowerShell's stop-on-error default (BUG-COLLAB-038).
* **Two new unit-test executables** - `test_ice_config` (11 cases) and `test_rtc_signaling_token` (18 cases) close the highest-value remaining collab-module coverage gaps; full suite is 41/41 green (TEST-1.7.1-001).

<details>
<summary>Full Changelog - Bugfix: MidiPilot Stability & v1.7.0 Polish</summary>

### Bug Fixes

* **Fixed MidiPilot use-after-free crash on New-Chat-while-running (BUG-MIDIPILOT-001)** - reported from daily field use: after start, MidiPilot looked busy in Simple mode but the play button never swapped to Stop, the input field was disabled, and there was no way to abort. Clicking *New Chat* to recover hung the app and crashed it. Root cause was three compounding defects in `src/gui/MidiPilotWidget.cpp`: **(A)** `onNewChat()` unconditionally cleared `_conversationHistory`/`_entries` and `deleteLater()`'d every chat-bubble widget with no running-state guard - while a request was live the streaming/step callbacks still held pointers to `_thoughtLabel`, the streaming bubble and `_agentStepsWidget`, so deleting them was a use-after-free; **(B)** Simple mode never showed a Stop button (Stop was Agent-mode-only), so a stalled streaming response had no recovery path; **(C)** `onResponseReceived`/`onErrorOccurred` early-returned on `if (_isAgentRunning)` - a stale-true flag (missed terminal agent signal) silently swallowed a genuine Simple-mode response and left the input disabled forever, and `AiClient::cancelRequest()` is intentionally silent (AgentRunner relies on that to avoid a double `errorOccurred`) so a Simple-mode cancel never self-healed the UI. Fix: a new `MidiPilotWidget::abortActiveRequest()` helper (agent → `AgentRunner::cancel()` which self-resets; simple → silent `cancelRequest()` + explicit UI reset); `onNewChat()` now bails early when busy - aborts the request, shows "Stopped the running request - click New Chat again to clear", and returns without touching any widget; Simple mode performs the same send→stop button swap as Agent and the `_stopButton` handler routes through `abortActiveRequest()` for both modes; the `_isAgentRunning` guards in `onResponseReceived`/`onErrorOccurred` now cross-check `_agentRunner->isRunning()` and recover from a stale flag instead of dropping the signal. The crash path (New Chat while running) is now structurally impossible. The original *trigger* (why the first Simple request stalled with no terminal signal - likely a provider-side cold-start stall) is not definitively root-caused, but the dead-end is now a recoverable state. Regression risk contained: agent flow self-reset behaviour is unchanged.
* **Fixed "Agent (PR)" mode being shown even with collaboration disabled (BUG-COLLAB-041)** - the mode item in the MidiPilot dropdown was gated only by the compile-time `MIDIEDITOR_COLLAB_ENABLED` (default on), never by the runtime *Settings → Collaboration → Enable collaboration features* master toggle, so it shipped visible regardless. Combined with user feedback that the apply-then-review UX duplicates Protocol's existing Ctrl+Z undo, the mode is now behind a `MIDIPILOT_EXPERIMENTAL_AGENT_PR` compile-time flag (default `0`). The downstream snapshot/diff/`PrReviewDialog` code path is left compiled in so a developer can flip the flag and rebuild to re-evaluate without re-implementing anything. No QSettings hook, no UI - genuinely hidden, not a discoverable runtime toggle.
* **Fixed `<windows.h>` included inside an anonymous namespace (BUG-COLLAB-035)** - in `src/main.cpp` the Win32 include sat inside `namespace { … }`, putting `HINSTANCE`/`LPSTR`/`WINAPI`/`EXCEPTION_POINTERS` into anonymous-namespace scope. It compiled today only because `NO_CONSOLE_MODE` is off; enabling that documented build flag would have failed to find the typedefs for the global-scope `WinMain`. Moved the include above the namespace; the now-redundant second include inside the `NO_CONSOLE_MODE` block is a header-guarded no-op kept as a clarifying stub. Latent build-break, never fired in a shipped configuration.
* **Fixed wrong pairing-code keyspace math in the Cloudflare manual (BUG-COLLAB-036)** - `manual/collab-cloudflare.html` and `Planning/10_DOCUMENTATION.md` claimed `28⁴ ≈ 614 000`. The `rendezvous.js` alphabet excludes only `0/O/1/I/L`, leaving 31 characters (A-Z minus I/L/O = 23, plus 2-9 = 8), so the real keyspace is `31⁴ ≈ 923 000`. Documentation-only; the worker code was always correct.
* **Fixed unreleased-version caption in the logging manual (BUG-COLLAB-037)** - `manual/logging.html` captioned the settings screenshot "Settings → Logging in v1.7.1" while the page shipped in v1.7.0. Corrected to v1.7.0 (the release the logging tab actually shipped in).
* **Removed the non-existent "Trace" logging level from the docs (BUG-COLLAB-040)** - the v1.7.0 changelog summary + LOGGING-001 entry, `README.md` (Features table + Logging section) and `manual/index.html` (What's New) all described a five-level ladder ending in *Trace*. `LoggingConfig::Level` has no Trace - it is `Off / Errors / Warnings / Info / Debug`. All four surfaces now state the real ladder; the size-callout wording was softened from "yellow at Debug, red at Trace" to "escalates with the level" so it stays accurate if thresholds shift. `manual/logging.html` itself was already correct (its "four severities" + "five levels" split is intentional).
* **Hardened CI release packaging (BUG-COLLAB-038)** - `.github/workflows/ci.yml` copied `LICENSE`/`README.md`/`CHANGELOG.md` into the artifact with bare `Copy-Item` calls. Under GitHub Actions' default `$ErrorActionPreference='stop'` for pwsh, a missing top-level file would hard-fail the packaging step - asymmetric with `release.bat`, which guards the same copies with `if exist`. Each `Copy-Item` is now wrapped in `if (Test-Path …)`.
* **Clarified the `CMAKE_POLICY_VERSION_MINIMUM` scope comment (BUG-COLLAB-039)** - the comment in `CMakeLists.txt` claimed the `set(CMAKE_POLICY_VERSION_MINIMUM 3.5)` (needed so CMake 4.x accepts libdatachannel's pre-3.5 `cmake_minimum_required`) was "scoped to this block". CMake has no block scope for `if/endif`; it is directory-scoped and would leak into the later `add_subdirectory(tests)`. The comment now states this correctly and an explicit `unset(CMAKE_POLICY_VERSION_MINIMUM)` is issued right after `FetchContent_MakeAvailable(libdatachannel)` so the loosened policy floor does not bleed into the test tree. Behaviour was already correct in practice (the test CMakeLists has no `cmake_minimum_required`); this is hygiene + accuracy.

### Improvements

* **UI-MIDIPILOT-EMPTY-001 - MidiPilot empty/unconfigured panel layout** - when no API key is configured, the *Welcome to MidiPilot* + *Open Settings* panel previously sat at the top of the sidebar with the (disabled) input field floating in the middle of a large empty gap, because the hidden chat-scroll area's stretch was unclaimed and the input field's default Expanding size policy absorbed the slack. The setup panel now takes the chat area's place (same `stretch=1`) with inner stretches centring the title/description/button, so the empty state mirrors the configured layout - input/status pinned to the bottom, welcome content vertically centred.

### Test Harness

* **TEST-1.7.1-001 - Two new collab-module test executables** - `tests/test_ice_config.cpp` (11 Qt Test methods: Google STUN-defaults sanity + multi-port coverage, `load()` fallback for unset / empty / whitespace-only / all-comment values, multi-entry save→load round-trip, blank-line + `#`-comment stripping in the parser, empty-save reverts to defaults; sandboxed via `QStandardPaths::setTestModeEnabled`). `tests/test_rtc_signaling_token.cpp` (18 methods: `looksLikeToken` prefix-match incl. negative/empty cases, encode prefix shape, offer vs answer distinctness, round-trip preserving SDP + sessionId for both kinds incl. a realistic ICE-candidate SDP, compression shrinks repetitive payloads to <50 % of raw size, and the full decode error matrix: empty / missing-prefix / missing-sessionId / missing-kind / unknown-kind / empty-base64 / corrupted-base64 + `errorOut` population). Both build with `-DMIDIEDITOR_WEBRTC_ENABLED` and `Qt6::Core` only - no libdatachannel link surface. Full suite: **41/41 green**.

### Files Modified

* `CMakeLists.txt` - version bumped to `1.7.1`; `unset(CMAKE_POLICY_VERSION_MINIMUM)` after the libdatachannel FetchContent + corrected scope comment (BUG-COLLAB-039).
* `src/main.cpp` - `<windows.h>` moved above the anonymous namespace; redundant in-namespace include replaced with a header-guard explanatory stub (BUG-COLLAB-035).
* `src/gui/MidiPilotWidget.h` / `.cpp` - new `abortActiveRequest()` helper; `onNewChat()` running-guard; Simple-mode send→stop button swap; `_stopButton` handler routed through the helper; stale-`_isAgentRunning` cross-check in `onResponseReceived`/`onErrorOccurred`; empty-state setup-panel layout (stretch + inner centring); `Agent (PR)` item behind `MIDIPILOT_EXPERIMENTAL_AGENT_PR` compile flag (BUG-MIDIPILOT-001, BUG-COLLAB-041, UI-MIDIPILOT-EMPTY-001).
* `.github/workflows/ci.yml` - `Test-Path` guards around the LICENSE/README/CHANGELOG copies (BUG-COLLAB-038).
* `manual/collab-cloudflare.html`, `manual/logging.html`, `manual/index.html`, `Planning/10_DOCUMENTATION.md` - keyspace math, version caption, and "Trace"-level documentation corrections (BUG-COLLAB-036/037/040).
* `README.md` - Logging Settings row + Logging section reworded to the real `Off → Debug` ladder (BUG-COLLAB-040).
* `tests/test_ice_config.cpp`, `tests/test_rtc_signaling_token.cpp`, `tests/CMakeLists.txt` - two new test executables registered with the Windows PATH-fix block (TEST-1.7.1-001).
* `Planning/03_bugs.md` - Round-4 verification fix-status + the BUG-MIDIPILOT-001 field report.

</details>

---

## [1.7.0] - 2026-05-10 - Collaboration: PRs, Discord, LAN & WAN Live Sessions

### Summary

* **Real-time multi-peer Live Sessions over WAN** *(Phase 9.8)* - host an editing session, share a 4-character pairing code, and up to 8 joiners can co-edit a single MIDI file in real-time over WebRTC + DTLS, peer-to-peer after a one-shot Cloudflare-hosted rendezvous handshake. Joiner-initiated protocol (every joiner gets its own offer/answer pair), production-tested on 4 PCs at 1.8 KB/s host-out peak. Auto-reconnect on transport failure, ghost-peer protection via 10 s heartbeat / 30 s silence-deadline, and offline-edit recovery as a single state-diff on rejoin (COLLAB-WAN-001).
* **LAN Live Sessions** *(Phase 9.5)* - same real-time co-editing over the local network with zero external dependencies. Multicast peer discovery, TCP transport, automatic full-file transfer to joiners on connect, and a manual-IP fallback for networks where multicast is blocked. Sessions show up in the *Join LAN Live Session…* dialog with one click (COLLAB-LAN-001).
* **Async PR workflow with smart-paste tokens** *(Phase 9.1)* - *Edit → Create PR…* packages the current diff against a chosen parent into a self-contained token. Collaborators paste it into their editor with Ctrl+V and the *Review PR…* dialog opens with per-hunk cherry-pick. Identical to a code-review loop, no GitHub account needed, no server (COLLAB-PR-001).
* **Discord-channel notifications for PRs** *(Phase 9.2)* - drop a webhook URL into *Settings → Collaboration → Discord webhook*; *Create PR* then posts a rich embed plus the smart-paste token to the channel, with a per-share *Don't post this one* opt-out for private one-offs (COLLAB-DISCORD-001).
* **State-diff sync, not an op-log** - Live Sessions broadcast a hash-keyed snapshot diff every sync tick instead of streaming individual operations. Whatever a peer edited while disconnected lands as one catch-up diff on rejoin - no missed events, no replay-order conflicts. Free property: a forced network drop during edits round-trips cleanly to the host as soon as the channel reopens (COLLAB-DIFF-001).
* **Connection Test diagnostic** - two-stage health probe (`/health` GET against the rendezvous URL + an in-process two-transport DTLS loopback) returns a quality grade in under six seconds. Surfaces the silent-firewall-block class of failures on Windows that previously looked like *"the browser works but the app times out"* (COLLAB-DIAG-001).
* **Returning-peer reconciliation** - when a peer rejoins a session whose history they already have, MidiEditor offers a *Fast-forward* bundle of just the commits since the fork point instead of re-transferring the whole file. The new *Welcome Back* dialog summarises the divergence and lets the peer choose Fast-forward / Full reload / Cancel (COLLAB-FF-001).
* **New logging subsystem with dedicated Settings tab and manual page** - five radio-selectable levels (Off / Errors / Warnings / Info / Debug) with a live preview of exactly which log lines you'll see at each level, a size-callout warning that escalates as the level climbs, 10 MB file rotation with three numbered backups (40 MB total budget), per-category overrides for advanced troubleshooting, and an *Open log file* shortcut. The new `manual/logging.html` walks through every level with sample output and "when to attach a log to an issue" steps (LOGGING-001, DOC-LOGGING-001).
* **Lock side panels during playback** - opt-in *Settings → System & Performance → Playback* toggle that restores the legacy "panels disabled during playback" behaviour for users who prefer fewer accidental edits while listening. Default off - panels stay fully interactive (PLAYBACK-LOCK-001).
* **Comprehensive Collaboration manual section** - eight new manual pages cover the full workflow: a top-level *Collaboration* overview with mode-selector cards, plus dedicated PR / Discord / LAN / WAN / Settings / Cloudflare-self-host pages with synchronised SVG animations of each protocol's handshake, OBS recordings of two PCs editing simultaneously, and a Cloudflare-Worker walkthrough that goes from blank dashboard to deployed worker in a single screenshot strip (DOC-COLLAB-001).
* **Six new test executables** - `test_midi_diff`, `test_pr_bundle`, `test_drum_kit_preset`, `test_gp_binary_reader`, `test_mml_midi_writer`, `test_three_mle_parser` add deterministic coverage for the collaboration diff pipeline, the Guitar Pro binary reader, the MML round-trip, and the 3MLE parser; the largest single-release expansion of the test harness so far (TEST-1.7-001).
* **Cloudflare rendezvous worker shipped under [`cloudflare/`](cloudflare/)** - the small stateless KV-backed Worker that swaps SDP blobs between WAN peers ships in-tree with `wrangler.toml`, a deploy walkthrough in `cloudflare/README.md`, and v3 of the joiner-initiated multi-peer protocol baked in. Self-host it on the free tier in under five minutes if you don't want to use the shared Happy Tunes endpoint (CLOUDFLARE-001).

<details>
<summary>Full Changelog - Collaboration: PRs, Discord, LAN & WAN Live Sessions</summary>

### New Features - Collaboration core

* **COLLAB-PR-001 - Asynchronous PR workflow with smart-paste tokens (Phase 9.1)** - new top-level *Edit → Create PR…* and *Edit → Review PR…* commands plus a `CollabService` singleton that owns a per-file `.midiedit-collab.json` sidecar tracking the local commit history (parentHash chain, per-hunk MidiDiff payloads, knownPeers list). The PR token is a base64 + zlib-compressed self-contained bundle (`PrBundle`) carrying the parent SHA, a list of `MidiDiff` hunks, the author's display name + machine UUID, and an optional cover message. Pasting it triggers `MainWindow::paste()` to detect the prefix, open `PrReviewDialog` with a per-hunk cherry-pick checklist, apply selected hunks via `PrApply` inside one Protocol action (single Ctrl+Z undoes the whole import), and append the merged commit to the local history. The token format trims trailing/leading whitespace and surrounding triple/single backticks before parsing so Discord-pasted tokens "just work".
* **COLLAB-DISCORD-001 - Discord webhook integration for PR distribution (Phase 9.2)** - new *Settings → Collaboration → Discord webhook* field plus an `Also post to Discord` checkbox in `PrCreateDialog`. When the URL is set and the checkbox is on, *Create PR* posts a Discord rich embed (file name, parent commit short-hash, author display name, hunk count) followed by a code-fenced smart-paste token via `WebhookClient`. A per-share *Don't post this one* opt-out is provided for private one-offs. Webhook URL is validated against the `https://discord.com/api/webhooks/<id>/<token>` schema; a missing or malformed URL silently disables the checkbox.
* **COLLAB-LAN-001 - LAN Live Sessions (Phase 9.5)** - new *Edit → Start LAN Live Session…* and *Edit → Join LAN Live Session…* commands wire the host editor to `LanLiveSession::startHosting()` (multicast announcement on `239.255.42.99:45301`, TCP listener on a random ephemeral port, full-file transfer to each joiner on connect) and the joining editor to a session-list dialog backed by `LanDiscovery`. Sync uses the same hash-keyed `MidiSnapshot` + `MidiDiff` pipeline as the PR workflow, broadcast every 1.5 s when the local snapshot hash changes. Joiners receive the host's file on connect, apply incoming hunks through `PrApply` inside per-message Protocol actions, and rebroadcast their own diffs to the host. Manual-IP fallback for blocked-multicast networks: hosts copy a `lan://<ip>:<port>` URL from the start dialog, joiners paste it into the join dialog. Mode is non-invasive - disabling collab via the master toggle in Settings hides every menu entry, and `-DMIDIEDITOR_ENABLE_COLLAB=OFF` produces a binary with zero `Collab*` symbols.
* **COLLAB-WAN-001 - Multi-peer WAN Live Sessions over WebRTC + Cloudflare rendezvous (Phase 9.8)** - Phase 9.8's joiner-initiated protocol scales the original 1:1 WAN session to up to 8 joiners per host. Each joiner is the WebRTC initiator (creates its own offer SDP), the host is the responder (creates an answer per incoming offer), and the Cloudflare Worker holds an explicit `joiner-index:CODE` key plus per-joiner `joiner-offer:CODE:<id>` and `host-answer:CODE:<id>` slots. Host polls `/joiner-offers` every 2 s and processes new offers in arrival order. The `WebRtcLiveServer` owns one `WebRtcTransport` per joiner (`QHash<QString, WebRtcTransport*>`); each transport has its own DTLS credentials and SCTP data channel, so every peer's MIDI traffic is encrypted end-to-end and never traverses Cloudflare after the handshake. SDPs are bytewise tagged with the joinerId and DTLS fingerprints, so signalling forgery is structurally caught at handshake time. The host pre-flights `/health` against the rendezvous URL before publishing the session and aborts cleanly with a "rendezvous unreachable" message if it doesn't resolve. Peer count is capped at `MAX_PEERS_PER_SESSION = 8` server-side; a full session returns HTTP 503 with a clear "session is full" message to the joiner. Production-tested 2026-05-08 on a 1-host + 3-joiner WAN session at 1.8 KB/s peak host-out - comfortable headroom on a 50 Mbit upstream.
* **COLLAB-DIFF-001 - `MidiSnapshot` + `MidiDiff` + `PrApply` state-diff pipeline** - the live-sync engine doesn't stream MIDI events as they happen; it diffs the current snapshot against the last-broadcast snapshot every 1.5 s tick. `MidiSnapshot::fromFile()` extracts a sorted list of every event's identity tuple (channel, tick, type, key/control/program), `MidiHash` Blake2b's it for the wire-level dedup key, and `MidiDiff::between(prev, next)` produces a list of `add` / `remove` / `modify` hunks against tuple identity. `PrApply::apply()` re-finds matching events in the receiver's file by tuple (no fragile pointer or insertion-order tracking) and applies the hunks inside one `Protocol::startNewAction` block. Free property: any number of edits made while disconnected become exactly one catch-up diff on rejoin, no replay ordering needed and no possibility of double-application. Verified 2026-05-08: deleting notes on a joiner during a forced WAN drop propagated atomically to the host the moment LIVE returned.
* **COLLAB-FF-001 - Returning-peer reconciliation with fast-forward bundles (Phase 9.5g)** - when a peer rejoins a session whose `parentHash` they already carry in their `.midiedit-collab.json` sidecar, `HistoryReconciliation::commitsSinceFork()` extracts just the commits since the divergence point and the host transfers a `Fast-forward` bundle (a list of `PrBundle` hunks, gzipped) instead of the full file. `WelcomeBackDialog` summarises the divergence (commits behind, last-known author, file-size delta) and lets the peer choose *Fast-forward* / *Full reload* / *Cancel*. Far-diverged peers (`ancestorHash` not found) fall back to a full file transfer with an inline "Unrelated histories - full reload required" notice.
* **COLLAB-DIAG-001 - Connection Test diagnostic** - new *Test connection* button in *Settings → Collaboration → WAN Rendezvous*. Stage 1 issues a `GET /health` against the configured rendezvous URL and checks for a v3-protocol response. Stage 2 spins up an in-process two-`WebRtcTransport` DTLS loopback with host-only ICE candidates (no STUN), reports round-trip latency, and grades the result A/B/C. Run-time is bounded at six seconds total. Surfaces the *silent firewall block on unsigned EXEs* class of Windows failures that previously looked like "browser-OK + Qt-app-times-out" by reporting a stage-1 success and a stage-2 timeout.
* **COLLAB-IDENTITY-001 - Display name + machine UUID (Phase 9.1d)** - new `CollabIdentity::machineUuid()` derives a stable installation ID once on first run from the system username + hostname + a `QUuid::createUuid()` salt, stored next to QSettings. Combined with the user-editable display name in *Settings → Collaboration → Display name*, this lets multiple PCs with the same display name still get distinct authorship in commit history without any registration flow. Used by every feature that emits an authored event: `PrBundle` author field, `WebRtcStartDialog` "host name" field, `LanDiscovery` announcement payload, History-tab commit attribution. A re-installed editor on the same machine keeps the same UUID so the user's commits stay attributed to them.
* **COLLAB-HISTORY-001 - Per-file collab history + History tab** - new `CollabHistoryWidget` (always visible alongside the existing Tracks / Channels / Event / Protocol tabs when a sidecar exists) lists every commit in the local history with author, timestamp, hunk count, parent hash short-form, and a per-row "Use as parent for new PR" action. Sidecar is written through `QSaveFile` for atomic on-disk updates and tolerant field parsing for forward compatibility. History compaction is intentionally out of scope for v1.7; sidecars stay growable.
* **COLLAB-AUTORECONNECT-001 - Auto-reconnect on transport failure (WAN)** - new *Settings → Collaboration → Auto-reconnect on transport failure* checkbox (default off) plus a *Max retry attempts* slider (1-5, default 2). When enabled, a Live session whose WebRTC channel dies restarts the rendezvous flow with the same code, ~2 s back-off between attempts. Each peer's reconnect is independent (one joiner's failed retry doesn't kick the others), and a sequence-counter check inside the retry lambda guarantees that pressing *Leave* between failure and the back-off cancels the pending restart cleanly. Caveat surfaced in the manual: won't recover when the host restarts and gets a new code - joiners enter the new code manually in that case.
* **COLLAB-WORK-ON-COPY-001 - Hosting safety: work-on-copy default** - when *Settings → Collaboration → Work on a copy when hosting* is on (default), starting a Live session writes `<name>_shared.mid` into `Documents/MidiEditor_AI/shared/` and switches the editor to that copy. The original file on disk is untouched until the user opts to save back manually. Non-MIDI source formats (Guitar Pro `.gp3/.gp4/.gp5/...`, MML, MusicXML, MuseScore - all import-only formats) automatically rewrite the shared-copy suffix to `.mid` so the re-open flow doesn't try to re-import MIDI bytes through the wrong importer; the original on disk stays in its native format.

### New Features - Logging

* **LOGGING-001 - Logging subsystem with dedicated Settings tab and manual page** - new `LoggingConfig` singleton owns a five-level ladder (`Off` / `Errors` / `Warnings` / `Info` / `Debug` - Off being the no-output level and the rest mapping directly onto Qt's four built-in severities), per-category Qt logging-rule overrides (`midieditor.collab.*`, `midieditor.gui.*`, `midieditor.midi.*`, `midieditor.ai.*`), and a 10 MB-rotated file logger (`midieditor_ai.log` + three numbered backups, 40 MB total disk budget). The Settings dialog grew a new *Logging* tab built around five radio buttons (Off untinted, Errors red, Warnings orange, Info blue, Debug gray) with a four-cell cumulative severity bar to the right of each row, a live preview text-block showing exactly which sample log lines you'll see at the selected level, and a size-callout box that escalates from green through yellow to red as the level climbs, with an estimated MB/hour figure. *Open log file* opens the rotated log next to `MidiEditorAI.exe` in the OS file manager. *Verbose collab logging* checkbox is an overlay that promotes only the `midieditor.collab.*` categories to debug - handy for reproducing a session bug without flipping the global level. The Collaboration tab keeps a smaller mirror of the same controls so users debugging a collab issue don't have to switch tabs. New `manual/logging.html` walks through each level with sample output, size estimates per session-hour, and step-by-step "when to attach a log to an issue" guidance.
* **PLAYBACK-LOCK-001 - Lock side panels during playback (opt-in)** - new *Settings → System & Performance → Playback → Lock side panels during playback* toggle (default off, key `playback/lock_panels`). When on, the Tracks / Channels / Event / Protocol tabs are disabled for the entire duration of playback and recording - restoring the legacy v1.4.1-and-earlier behaviour for users who prefer fewer accidental edits while listening. Default-off because the v1.4.2 redesign that made panels stay interactive during playback has been the documented behaviour for a year and is what users now expect.

### Documentation

* **DOC-COLLAB-001 - Eight-page Collaboration manual section** - new `manual/collaboration.html` overview with a fixed 2x2 mode-selector grid (PR + Discord on top, LAN + WAN below) and one-line "when to use" callouts; new `manual/collab-pr.html` walking through Create PR / Review PR with per-hunk cherry-pick screenshots; new `manual/collab-discord.html` linking to the official Discord webhook documentation plus the embed format we post; new `manual/collab-lan.html` with multicast vs manual-IP screenshots, an animated SVG of the LAN handshake (host announce → joiner discovery → TCP file-transfer → state-diff sync), troubleshooting copy for blocked-multicast networks, and OBS recordings of two PCs editing simultaneously; new `manual/collab-wan.html` with a matching two-track SVG animation of the WAN flow (orange Cloudflare handshake on top, green direct DTLS once the data channel opens), Connection Test screencap (`collab_connection_test.webm`), full troubleshooting section for the silent-firewall-block class of failures; new `manual/collab-cloudflare.html` self-host walkthrough that goes from blank Cloudflare dashboard → KV namespace bound → worker deployed in a single screenshot strip, with a 12 s SVG animation visualising every step of the v3 protocol synchronised against the step-list; new `manual/collab-settings.html` reference for every toggle on the Collaboration tab - Identity, Hosting safety, WAN Rendezvous, Discord webhook, Logging - including the Connection Test video and per-setting *Default* / *When to change* notes. The manual sidebar nav (`navigation.js`) gained a *Collaboration* group in the Editor section so all eight pages are one click apart.
* **DOC-LOGGING-001 - Dedicated logging manual page** - new `manual/logging.html` covers the five severity levels with sample log lines per level (colour-coded `<span class="lvl-CRI/WRN/INF/DBG/TRC">`), the cumulative level-stack model, green/yellow/red size-callout boxes with estimated MB/hour at each level, the rotation policy (10 MB cap × 3 backups = 40 MB total), per-category overrides for advanced users, and a "when to attach a log to an issue" checklist. Linked from the new Logging Settings tab via *Read the dedicated Logging manual page* and from the Collaboration overview via *Verbose collab logging*.
* **DOC-PLAYBACK-001 - Playback page refresh** - `manual/playback.html` gained a *Live Side Panels During Playback* section documenting the opt-in lock toggle (PLAYBACK-LOCK-001) with a screenshot of the new Settings → System & Performance → Playback panel, and the previous HTML4 `align="right"` image floats were converted to centered block-level images so the page renders cleanly on narrow viewports.
* **DOC-FOOTER-001 - Manual footer alignment** - `manual/site.css` now centers the GitHub-repo logo + text combo in the `.footer-links` flex row with `align-items: center;` so the icon-bearing link doesn't drop below the baseline of the text-only links on every manual page.

### Test Harness

* **TEST-1.7-001 - Six new test executables** - `tests/test_midi_diff.cpp` (snapshot diff round-trip, hash equality, modify-vs-add-vs-remove classification, `track`-field round-trip across all 10 event types), `tests/test_pr_bundle.cpp` (token build + parse, prefix detection, base64 + zlib round-trip, malformed token rejection, whitespace-stripping pre-parse), `tests/test_drum_kit_preset.cpp` (FFXIV percussion preset coverage map, edge-case GM keys), `tests/test_gp_binary_reader.cpp` (GP3/GP4/GP5 chunk parse, byte-order, fixture-driven note recovery), `tests/test_mml_midi_writer.cpp` (MML round-trip including dotted notes and ties), `tests/test_three_mle_parser.cpp` (3MLE channel header parse + chord-stack lowering). All six wired into `tests/CMakeLists.txt` with the WIN32 PATH-injection block so `Qt6Test.dll` resolves under ctest.

### Cloudflare Worker

* **CLOUDFLARE-001 - Rendezvous Worker shipped in-tree under [`cloudflare/`](cloudflare/)** - `cloudflare/rendezvous.js` (v3 protocol, joiner-initiated multi-peer, explicit `joiner-index:CODE` key for KV `list()`-consistency, soft `MAX_PEERS_PER_SESSION = 8` cap, 5-minute TTL), `cloudflare/wrangler.toml` (KV binding scaffolding), and `cloudflare/README.md` (web-UI deploy walkthrough + CLI deploy via wrangler + free-tier capacity table). The default rendezvous URL in the editor points at the shared Happy Tunes endpoint `https://midi-rdv.happytunesai.workers.dev/`; users who don't want to share that endpoint can self-host on the Cloudflare free tier in under five minutes following the in-tree README. SDPs contain public IP + port info; the worker never logs them, and they expire after five minutes.

### Architecture / Technical Notes

* **`-DMIDIEDITOR_ENABLE_COLLAB=OFF` clean opt-out** - the entire collab subsystem is gated behind a single CMake option and a single master toggle in Settings. Building with the option off produces a binary with zero references to any `Collab*`, `Lan*`, `WebRtc*`, or `Pr*` symbol; every menu entry, settings tab, and dialog disappears at compile time. This is a non-invasive guarantee per `09_COLLABORATION §4` so users uninterested in collab pay no binary-size, no startup-time, and no attack-surface cost.
* **Single Protocol action per incoming hunk batch** - `PrApply::apply()` always runs inside one `Protocol::startNewAction("Live edit from <author>")` block, so a single Ctrl+Z undoes a remote peer's whole sync tick atomically. Same for the "fast-forward bundle on rejoin" path: an entire catch-up diff unwinds with one undo.
* **Cloudflare KV `list()` eventual-consistency workaround** - KV's `list()` operation has unbounded eventual-consistency lag (observed ~14+ s before a freshly `put()`'d key appears in `list()` results from the same PoP). The v3 protocol routes around this by maintaining an explicit `joiner-index:CODE` key written + read with `get()` / `put()` (read-your-writes consistent within a single PoP), eliminating the 30+ second startup delay we observed in real WAN sessions on v2.

### Files Added - Collaboration core (`src/collab/`)

* `CollabService.{h,cpp}` - singleton owning the per-file sidecar, commit history, and the active LiveSession handle.
* `CollabIdentity.{h,cpp}` - stable display-name + machine-UUID derivation, stored next to QSettings.
* `CollabHistoryFile.{h,cpp}` - atomic `.midiedit-collab.json` reader/writer using `QSaveFile`, tolerant field parsing.
* `MidiSnapshot.{h,cpp}` - per-file event-tuple snapshot extraction (deterministic, hash-stable).
* `MidiHash.{h,cpp}` - Blake2b digest of a `MidiSnapshot` for the wire-level dedup key.
* `MidiDiff.{h,cpp}` - diff `(prev, next)` snapshots into `add` / `remove` / `modify` hunks with stable identity tuples.
* `PrApply.{h,cpp}` - apply a hunk list to a target file inside one Protocol action; defensive `trackIdx = 0` fallback for older-build hunks missing the `track` field.
* `PrBundle.{h,cpp}` - base64 + zlib smart-paste token build/parse, `looksLikeToken` detection, prefix-stripping.
* `HistoryReconciliation.{h,cpp}` - fork-point lookup + `commitsSinceFork()` slice extraction for fast-forward bundles.
* `LanDiscovery.{h,cpp}` - multicast announce + listen on `239.255.42.99:45301` with multi-interface IPv4 handling.
* `LanTransport.{h,cpp}` - TCP transport for LAN sessions with size cap and per-iteration null guards.
* `LanLiveSession.{h,cpp}` - host/joiner state machine, snapshot-tick broadcaster, heartbeat timer (10 s ping / 30 s deadline), and machineId-based ghost-peer dedup on the hello handshake.
* `IPeerLink.h` - peer-link interface with `peerMachineId()` / `setPeerMachineId()` / `lastSeenMs()` / `touchLastSeen()`.
* `ILiveServer.h` / `ILiveClient.h` - abstract roles; LAN and WAN have parallel implementations.
* `WebRtcTransport.{h,cpp}` - libdatachannel wrapper with `std::atomic<bool> _alive` callback-vs-dtor race guard.
* `WebRtcLiveServer.{h,cpp}` - host-side multi-transport server (`QHash<QString, WebRtcTransport*>`, joiner-poll loop).
* `WebRtcLiveClient.{h,cpp}` - joiner-side initiator that creates the offer SDP and posts it to the rendezvous Worker.
* `RtcRendezvousClient.{h,cpp}` - REST client for the Cloudflare Worker (`POST /session`, `POST /joiner-offer`, `GET /host-answer/<id>`).
* `RtcSignalingToken.{h,cpp}` - fallback inline-token format for environments without a rendezvous URL.
* `IceConfig.{h,cpp}` - ICE servers + gathering-timeout knobs.
* `WanConnectionTest.{h,cpp}` - two-stage `/health` + DTLS-loopback diagnostic with quality grading.
* `WebRtcSmokeTest.{h,cpp}` - in-process bring-up smoke test (development scaffold, not a public feature).
* `WebhookClient.{h,cpp}` - Discord webhook embed builder + POST.

### Files Added - Collaboration UI (`src/gui/collab/`)

* `CollabSettingsWidget.{h,cpp}` - *Settings → Collaboration* tab (Identity / Hosting safety / WAN Rendezvous / Discord webhook / Logging).
* `CollabHistoryWidget.{h,cpp}` - *History* tab next to Tracks / Channels.
* `LanLiveStartDialog.{h,cpp}` / `LanLiveJoinDialog.{h,cpp}` - host and join flows for LAN.
* `WebRtcStartDialog.{h,cpp}` / `WebRtcJoinDialog.{h,cpp}` - host and join flows for WAN with the 4-character pairing code.
* `PrCreateDialog.{h,cpp}` / `PrReviewDialog.{h,cpp}` - async PR creation and per-hunk cherry-pick.
* `ReturningPeerDialog.{h,cpp}` / `WelcomeBackDialog.{h,cpp}` - fast-forward vs full-reload choice on rejoin.

### Files Added - Logging

* `src/LoggingConfig.{h,cpp}` - central logging singleton, per-category rule synthesis, file rotation.
* `src/gui/LoggingSettingsWidget.{h,cpp}` - radio-button + colour-bar level picker with live preview and size callout.

### Files Added - Manual

* `manual/collaboration.html`, `manual/collab-pr.html`, `manual/collab-discord.html`, `manual/collab-lan.html`, `manual/collab-wan.html`, `manual/collab-cloudflare.html`, `manual/collab-settings.html`, `manual/logging.html` - see *Documentation* above for content breakdown.
* `manual/screenshots/collaboration_settings.png`, `collaboration_menu.png`, `collaboration_tab.png`, `Create-PR_dialog.png`, `Review-PR.png`, `DiscordWebhookURL.png`, `discord_pr_message.png`, `Cloudflare_worker.png`, `cloudflare_KV_menu.png`, `cloudflare_add_binding.png`, `cloudflare_add_binding_menu.png`, `cloudflare_add_binding_variable_kv_namespace.png`, `cloudflare_code_offers.png`, `cloudflare_collabsettings_own_url.png`, `cloudflare_deploy_hello_world.png`, `cloudflare_edit_code_hello_world.png`, `cloudflare_example_url.png`, `cloudflare_example_worker_kv_namespace_workflow.png`, `cloudflare_hello_world.png`, `cloudflare_save_code.png`, `cloudflare_worker_kv_create.png`, `collab_join_lan_session.png`, `collab_lan_session_midi_download_request.png`, `collab_live_lan_client.png`, `collab_live_lan_host.png`, `live_lan_session.png`, `playback_side_panel_lock.png`, `settings_logging.png` - manual screenshots.
* `manual/screenshots/collab_connection_test.webm`, `live_LAN_pc1.webm`, `live_LAN_pc2.webm`, `live_WAN_pc_1.webm`, `live_WAN_pc2.webm` - OBS-recorded clips embedded in the LAN, WAN, and Settings pages.

### Files Added - Tests

* `tests/test_midi_diff.cpp`, `tests/test_pr_bundle.cpp`, `tests/test_drum_kit_preset.cpp`, `tests/test_gp_binary_reader.cpp`, `tests/test_mml_midi_writer.cpp`, `tests/test_three_mle_parser.cpp` - see *Test Harness* above for coverage detail.

### Files Added - Cloudflare

* `cloudflare/rendezvous.js` - Cloudflare Worker source (v3 joiner-initiated protocol).
* `cloudflare/wrangler.toml` - KV binding scaffold for self-host.
* `cloudflare/README.md` - web-UI + CLI deploy walkthrough, free-tier capacity table.

### Files Modified

* `CMakeLists.txt` - version bumped to `1.7.0`; `MIDIEDITOR_ENABLE_COLLAB` build option added with the corresponding `target_compile_definitions` gates; new test executables registered.
* `src/main.cpp` - `LoggingConfig::initialize()` and category rule application happen before any QObject is constructed so startup is logged at the user-selected level.
* `src/midi/MidiFile.{h,cpp}` - exposes the immutable iteration views needed by `MidiSnapshot::fromFile()` and emits a `fileChanged()` signal that `LanLiveSession` uses to drive the snapshot-tick poll.
* `src/ai/MidiEventSerializer.{h,cpp}` - every event-type serializer (`note`, `cc`, `pitch_bend`, `program_change`, `tempo`, `time_sig`, `key_sig`, `text`, `chan_pressure`, `key_pressure`) now consistently round-trips the `track` field with a null-pointer guard, so `MidiDiff` matches events across builds correctly and the receiver-side `PrApply` can route hunks to the correct track.
* `src/gui/MainWindow.{h,cpp}` - top-level menu wiring for *Edit → Create PR…* / *Review PR…* / *Start LAN Live Session…* / *Join LAN Live Session…* / *Start WAN Live Session…* / *Join WAN Live Session…*; `paste()` now detects smart-paste tokens via `PrBundle::looksLikeToken` (whitespace-trimmed and backtick-stripped) and routes them through `PrReviewDialog`; `prepareHostFile()` writes the work-on-copy with the correct `.mid` suffix when the source is import-only; `MidiPilotWidget` integration unchanged for non-collab users.
* `src/gui/MatrixWidget.{h,cpp}` - paint-path additions for the optional remote-cursor overlay used by Live Sessions (collab-only - invisible outside an active session).
* `src/gui/MidiPilotWidget.{h,cpp}` - minor wiring to coexist with the Collaboration sidebar tab.
* `src/gui/SettingsDialog.cpp` - registers the new *Collaboration* and *Logging* tabs; *System & Performance* gained the *Lock side panels during playback* checkbox.
* `manual/playback.html` - added *Live Side Panels During Playback* lock-toggle section; converted HTML4 `align="right"` image floats to centered block-level images so the dialog screenshot no longer overflows into the footer.
* `manual/navigation.js` - *Collaboration* group inserted into the Editor section of `docGroups`.
* `manual/site.css` - `.footer-links` gained `align-items: center;` so the GitHub-repo icon sits on the same baseline as text-only links across every manual page.
* `manual/docs-index.html` - new *Collaboration* card linking to `collaboration.html` plus a *Logging* card linking to `logging.html`.
* `tests/CMakeLists.txt` - registered the six new test executables with the WIN32 PATH-injection block.

</details>

---

## [1.6.1] - 2026-05-03 - Hotfix: rebrand polish, FFXIV onboarding & SoundFont Equalizer

### Summary

* **FFXIV SoundFont Equalizer (Phase 39) - per-instrument volume mixer with live preview** - new modal dialog under *Tools → FFXIV SoundFont Equalizer…* and *Settings → MIDI I/O → FluidSynth → Open FFXIV SoundFont Equalizer…* with one row per FFXIV bard preset (Lute, Harp, Piano, Flute, Trumpet, GM Drum Kit, electric guitars, …), 0-200 % gain slider + mute + per-row Preview button, master gain, search, and unlimited user presets persisted to `QSettings` (FFXIV-EQ-001).
* **MidiEditor AI brand theme is the new default** - fresh installs boot into the brand theme instead of *Follow OS*; existing users keep their selection. The *Appearance* settings dropdown now labels the entry **MidiEditor AI (Default)** so it is unambiguous (THEME-DEFAULT-001).
* **Optional startup update check (upstream 366a92f)** - new *Settings → Performance → Updates → Check for updates at startup* checkbox, default on, key `updater/check_on_startup`, useful for offline / privacy-sensitive installs (UPDATER-OPTOUT-001).
* **Sharper piano roll & protocol icons at 125 / 150 % scaling (upstream 8997ad7)** - `MatrixWidget` and `ProtocolWidget` now allocate their cached pixmaps at the device pixel ratio; closes upstream issue #53 (RENDER-DPR-001).
* **Edit cursor + playback marker in the FFXIV Voices lane** - the bottom voice-load chart now mirrors `MatrixWidget`'s vertical edit cursor and overlays the live `MidiPlayer::timeMs()` position in brand cyan during playback (UX-VOICE-LANE-001).
* **FFXIV Voice Lane auto-shows / auto-hides with FFXIV SoundFont Mode** - new *View → Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode* toggle (default on) makes the voice-load lane appear automatically when you flip FFXIV Mode on (toolbar XIV button or settings checkbox) and hide again when you flip it off, so you only see the chart where you actually need it. The existing *Show FFXIV Voice Lane* toggle is kept and now means "always show" - either switch alone is enough to make the lane visible. With both off the lane stays hidden until opted back in (UX-VOICE-LANE-002).
* **Two-row toolbar with the full curated MidiEditor AI layout is the new default** - fresh installs now boot with `Customize Toolbar` already enabled, double-row mode on, and *every* tool from the curated layout visible (editing / AI / FFXIV on row 1, transport / view / status widgets on row 2) instead of the cramped, stripped-down single row. New users see the whole feature set up front and can hide individual entries afterwards from *Settings → Customize Toolbar*. Existing users keep whatever layout they already have (TOOLBAR-DEFAULT-001).
* **Stale `midieditor.ico` shipped next to v1.6.0 .exe** - the loose 362 KB legacy ICO has been replaced in-place with the new branded logo so installers and self-update flows pick up the correct icon (B-FIELD-001).
* **FFXIV SoundFont onboarding silently dropped the downloaded SoundFont** - enabling FFXIV Mode on a clean install downloaded `FF14-c3c6-fixed.sf2` but never registered it, never switched the MIDI output to FluidSynth, and dropped any *other* SoundFont fetched in the same dialog session; the helper now force-initialises the engine, switches the output, registers every downloaded path, and persists the new state immediately (B-FIELD-002).
* **Crash when deleting the only Tempo / TimeSignature event (upstream 21fe86b crash slice)** - `MainWindow::deleteSelectedEvents()` now refuses to remove the final tick-0 anchor on channels 17 / 18 while still removing every other selected meta event (B-UPSTREAM-CRASH-001).
* **FFXIV Channel Fixer dropped unmatched percussion off channel 9 (upstream a35f1ee)** - Rebuild mode no longer reassigns a generic "Drums" / "Perc" track away from channel 9 when the majority of its notes already live there (B-FFXIV-PERC-001).
This release also opens our **upstream sync window with Meowchestra/MidiEditor**
(Phase 38.1, Tier 1): a small batch of low-risk bugfixes and one QoL setting
ported from upstream commits a35f1ee, 8997ad7, 366a92f and the crash-fix
slice of 21fe86b. We deliberately skip the SGM Pro 13 URL bump (e2d107f)
because we never shipped SGM Pro in our **Download Default SoundFont** list.

<details>
<summary>Full Changelog - Hotfix: rebrand polish, FFXIV onboarding & SoundFont Equalizer</summary>

### New Features

* **FFXIV-EQ-001 - FFXIV SoundFont Equalizer (Phase 39)** - new per-instrument volume mixer for the FFXIV bard SoundFont. The dialog is reachable from two equivalent entry points (both auto-enabled when FFXIV SoundFont Mode is on, disabled otherwise): the *Tools* menu and the new *Open FFXIV SoundFont Equalizer…* button in *Settings → MIDI I/O → FluidSynth*. Each of the 28 rows (drum kit first, then 27 melodic / percussion / guitar presets in canonical FFXIV order) carries a 0-200 % gain slider, numeric spinbox, mute checkbox, per-row reset, and a **▶ Preview** button that auditions the change with a short C-D-E-G arpeggio (or kick / snare / hat / crash for the GM Drum Kit row). The header strip exposes a preset combo (built-in *FFXIV Default* plus user presets), *Save As…* / *Delete* / *Reset to Built-in*, a master gain slider, and a search filter. *Apply* persists to the active preset, *Cancel* reverts to the snapshot taken on construction. Audio path: a new singleton `FfxivEqualizerService` owns the active mix and emits `mixChanged()` on every slider tick; `FluidSynthEngine` connects this signal during `initialize()` and pushes the combined (bard + EQ) `GEN_ATTENUATION` per channel via the new `applyFfxivEqualizerAttenuation()` helper, so slider edits affect the very next note in both live playback and offline export. A muted slot is encoded as a sentinel attenuation past the audible range (1440 cB) so silenced presets stay silent in rendered WAV / FLAC / OGG / MP3 too. The preview channel applies EQ unconditionally - even when FFXIV Mode is off - so the audition truly reflects the slider position. Persistence keys: `FFXIV/equalizerActivePreset` (string) plus `FFXIV/equalizerPresets/<name>/master` and `FFXIV/equalizerPresets/<name>/programs/<int>` (`QStringList["gainStr","muted01"]`). The built-in *FFXIV Default* preset cannot be overwritten or deleted; *Save As…* always creates a new user preset, and deleting the active user preset gracefully falls back to the built-in. Test coverage: 13 Qt-Test methods in `tests/test_ffxiv_equalizer_service.cpp` (unknown-program fallback, master-gain scaling, preset round-trip, built-in protection, drum-kit row ordering, …) - all green under ctest.
* **UPDATER-OPTOUT-001 - Optional startup update check** *(upstream 366a92f)* - new **Settings → Performance → Updates → Check for updates at startup** checkbox (default on, key `updater/check_on_startup`). When unchecked, MidiEditor AI no longer pings the GitHub release API on launch - useful for offline / air-gapped / privacy-sensitive installations. Default behaviour is unchanged for existing users.
* **UX-VOICE-LANE-001 - Edit cursor and playback marker in the FFXIV Voices lane** - the bottom **FFXIV Voices** chart now mirrors the vertical playback / edit cursor that the piano roll above it shows, so it is finally obvious *where* in the song you are when scanning the voice-load graph. The edit cursor (`MidiFile::cursorTick()`) is drawn as a thin gray line with a small triangle at the top to match `MatrixWidget`; while playback is running, the live `MidiPlayer::timeMs()` position is overlaid in brand cyan. The lane redraws on every `cursorPositionChanged()` for static moves and on `MidiPlayer::playerThread()::timeMsChanged(int)` during playback - reconnected per `play()` / `record()` because Windows recreates `PlayerThread` each call.

### Improvements

* **THEME-DEFAULT-001 - MidiEditor AI brand theme is the new default for fresh installs** - first-run installs now boot into the brand theme (deep navy base, brand cyan focus rings, violet AI/MidiPilot accents) introduced in 1.6.0 instead of *Follow OS*. Existing users keep whichever theme they had selected - `Appearance::loadSettings()` only applies the new default when the `theme` QSettings key is missing, and that key is written back on every save, so anyone who has launched any previous version already has an explicit value. Change in [src/gui/Appearance.cpp](src/gui/Appearance.cpp): `settings->value("theme", ThemeSystem)` → `settings->value("theme", ThemeBrand)`. The *Settings → Appearance → Theme* dropdown entry is now labelled **MidiEditor AI (Default)** so the default is unambiguous.
* **RENDER-DPR-001 - Sharper piano roll and protocol icons at fractional scaling** *(upstream 8997ad7, closes upstream issue #53)* - the cached `MatrixWidget` back-buffer is now allocated at the actual device pixel ratio (`size() * dpr`) and tagged with `setDevicePixelRatio(dpr)` instead of being sized in logical pixels and upscaled by Qt at paint time. The same DPR-aware path is now used for the protocol step icons. The visible difference is biggest at 125 % / 150 % Windows scaling, where the piano roll and protocol thumbnails were previously slightly blurry. No behaviour change at 100 % / 200 %.
* **TOOLBAR-DEFAULT-001 - Curated two-row toolbar with all tools visible is the new default for fresh installs** - first-run installs now boot with `toolbar_customize_enabled = true`, `toolbar_two_row_mode = true`, and the curated default order baked into [src/gui/LayoutSettingsWidget.cpp](src/gui/LayoutSettingsWidget.cpp) (`getDefaultToolbarOrder()`, `getDefaultToolbarEnabledActions()` now returns the **full** order so every tool is enabled out of the box, `getDefaultToolbarRowDistribution()`). Row 1 hosts editing tools, AI / FFXIV controls (MidiPilot, MCP, FFXIV SoundFont Mode); row 2 hosts transport, zoom, MIDI I/O and the status widgets (FFXIV Voice Gauge, MIDI Visualizer, Lyric Visualizer). The previously-hidden entries (`select_box`, `glue_all_channels`, `move_*`, `size_change`, `transpose_*`, `thru`, `panic`) are now visible by default too - users can hide individual entries from *Settings → Customize Toolbar*. Existing users keep whichever layout they had - `Appearance::loadSettings()` only applies the new defaults when `toolbar_two_row_mode` / `toolbar_customize_enabled` / `toolbar_action_order` / `toolbar_enabled_actions` are missing, and those keys are written back on every save, so anyone who has launched any previous version already has explicit values.
* **UX-VOICE-LANE-002 - FFXIV Voice Lane auto-shows / auto-hides with FFXIV SoundFont Mode** - the FFXIV Voice Lane (the voice-load chart beneath the velocity lane) is now driven by **two cooperating switches** under the *View* menu, combined via OR: (1) the existing **Show FFXIV Voice Lane** toggle (`View/showVoiceLane`, default off) keeps the lane permanently visible regardless of FFXIV mode; (2) the new **Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode** toggle (`View/voiceLaneAutoFollowFfxiv`, default on) shows the lane while FFXIV SoundFont Mode is active and hides it when the user flips FFXIV mode off (toolbar XIV button or settings checkbox). With both off the lane stays hidden until opted back in. Implementation: a single new helper `MainWindow::updateVoiceLaneVisibility()` evaluates `alwaysShow || (autoFollow && ffxivOn)` and is called from (a) the lane area's initial setup in `setupActions()`, (b) both View-menu action lambdas, and (c) a new `connect(FluidSynthEngine::ffxivSoundFontModeChanged, ...)` slot in `createMenubar()`. Default behaviour for fresh installs: the lane appears the moment FFXIV Mode is enabled and disappears the moment it's disabled - exactly when it's useful. Existing users with `View/showVoiceLane = true` keep their always-on behaviour because OR.

### Bug Fixes

* **Fixed stale `midieditor.ico` shipped next to v1.6.0 .exe (B-FIELD-001)** - the release ZIP and the CI packaging step both copied the legacy 362 KB `run_environment/midieditor.ico` next to `MidiEditorAI.exe`, even though the embedded `.rc` resource (and every other surface) had already been swapped to the new `Midieditor-ai_logo.ico` in Phase 37.1. The loose `run_environment/midieditor.ico` has been replaced in-place with the new branded logo so existing packaging scripts keep working unchanged and existing 1.5.x / 1.6.0 installs end up with the correct icon after the next in-place update. Regression since v1.6.0.
* **Fixed FFXIV SoundFont onboarding silently dropping the downloaded SoundFont (B-FIELD-002)** - enabling **FFXIV SoundFont Mode** for the first time on a clean install correctly downloaded `FF14-c3c6-fixed.sf2`, but the file never appeared in the FluidSynth SoundFont list and was not heard during playback - so FFXIV Mode silently did nothing audible and *Settings → Midi I/O* showed an empty SoundFont stack. Three layered causes: (1) on a clean install `FluidSynthEngine` was not yet initialised, so `loadSoundFont()` short-circuited with `-1` and never registered the path; (2) the active MIDI output stayed on the previous port (typically *Microsoft GS Wavetable Synth*), so even if the SF had loaded, audio would have bypassed FluidSynth; (3) the FFXIV onboarding download lambda only registered the FFXIV file - any *other* SoundFont the user downloaded in the same dialog session (e.g. GeneralUser GS) was silently dropped. `FfxivSoundFontHelper::requestEnable()` now switches the MIDI output to *FluidSynth (Built-in Synthesizer)* and force-initialises the engine **first**, then registers **every** downloaded SoundFont via `addPendingSoundFontPaths()` + `loadSoundFont()` (belt-and-suspenders so the path survives a re-init), persists the engine state via `saveSettings()` immediately, and finally surfaces a one-line confirmation dialog. The same pre-init / no-persist gap was also patched in `MidiSettingsWidget::showDownloadSoundFontDialog()` so the **Settings → Download Default…** entry behaves identically. Regression since v1.6.0.
* **Fixed crash when deleting the only Tempo / TimeSignature event (B-UPSTREAM-CRASH-001)** *(upstream 21fe86b crash-fix slice)* - selecting and deleting the very last Tempo Change (channel 17) or Time Signature (channel 18) event when it lived at tick 0 and was the only event on its meta-channel crashed the editor at the next playback / save attempt because `MidiFile` invariants assume at least one anchor at tick 0. `MainWindow::deleteSelectedEvents()` now refuses to remove that final anchor while still removing every other tempo / timesig event the user selected, matching upstream behaviour. Long-standing bug; never reproduced before because typical files always carry multiple tempo events.
* **Fixed FFXIV Channel Fixer dropping unmatched percussion off channel 9 (B-FFXIV-PERC-001)** *(upstream a35f1ee, adapted to our diverged Tier-2 / Tier-3 fork)* - in **Rebuild** mode, a track whose name didn't match an FFXIV instrument (e.g. a generic "Drums" / "Perc" track or an unnamed percussion track imported from a DAW) was reassigned to its track-index channel, destroying the GM percussion mapping. The fixer now scans an unmatched track's NoteOn distribution: if the majority of its notes already live on channel 9 it stays on channel 9, otherwise the existing numeric assignment applies unchanged. Helper added in [src/ai/FFXIVChannelFixer.cpp](src/ai/FFXIVChannelFixer.cpp) (`dominantNoteChannel()`); Tier-3 (Preserve) is unaffected because it already honours `assignedChannel()`. Long-standing bug; surfaced after upstream's a35f1ee triage.

### Test Harness

* **`tests/test_ffxiv_equalizer_service.cpp` - 13 new Qt Test methods** covering the new FFXIV equalizer service: `unknownProgramReturnsMasterGain`, `builtinDefaultsHavePiano`, `setProgramGainEmitsMixChanged`, `mutedSlotReturnsZero`, `masterGainScalesAllPrograms`, `savePresetRoundtripPersistsValues`, `deletingActivePresetFallsBackToBuiltin`, `cannotDeleteBuiltinPreset`, `cannotSaveOverBuiltinPreset`, `allPresetNamesAlwaysIncludesBuiltin`, `knownInstrumentsContainsDrumKitFirst`. Uses `QStandardPaths::setTestModeEnabled(true)` so QSettings is fully isolated from the user profile. Wired into `tests/CMakeLists.txt` with the WIN32 PATH-injection block so `Qt6Test.dll` resolves under ctest.

### Documentation

* **manual/menu-tools.html** - new row in the Tools-menu reference describing the **FFXIV SoundFont Equalizer** entry, with the toolmenu screenshot.
* **manual/soundfont.html** - new `#ffxiv-equalizer` section covering the dialog (entry points, per-row controls, header / footer, playback hook, persistence), plus a hero shot of the dialog and a side-by-side of both menu entry points.
* **DOC-SHORTCUTS-001 - manual/shortcuts.html (NEW)** - dedicated keyboard-shortcut reference page covering all 78 actions registered in `MainWindow::createMenubar` (`_defaultShortcuts[id]`), grouped into 14 sections: File, Edit & Selection, Navigation, Tools (F1-F11 + Ctrl+F1/F2/F3), Editing operations (glue, scissors, delete-overlaps, convert pitch-bend, explode-chords, split-channels, strum, magnet), Tweak (Ctrl+1…5 target picker + small/medium/large nudge), Note Duration Presets (Alt+1…7 / Alt+Shift+1…8 for 1/1…1/64 plus all tuplets), Transpose & alignment, Quantize, MIDI/FFXIV/AI tools (MidiPilot, Lyric Timeline, SRT import), View & zoom, Playback, MIDI panic, Move-selection-to-track (Shift+0…9), and a Mouse Modifiers reference (Ctrl/Shift box-select, Ctrl+wheel zoom). Every row carries the action ID so users can rebind under *Settings → Keybinds*. Linked from `docs-index.html` (new ⌨️ *Keyboard Shortcuts* section card) and added to the Docs dropdown of all 23 manual pages that carry the standard nav-dropdown.
* **DOC-NAV-001 - Manual navigation refactored from a 21-button horizontal bar into a categorised left sidebar** - the long horizontal `.doc-subnav` pill bar that sat under the site nav and held *every* manual page side-by-side became unreadable once the page count crossed 20. [manual/navigation.js](https://github.com/happytunesai/MidiEditor_AI/blob/main/manual/navigation.js) now ships a `docGroups` tree (Getting Started · Editor · AI & Automation · FFXIV · Files & Formats · Appearance) and renders an `<aside class="doc-sidebar">` left rail injected into every manual page that loads the script. On screens ≥ 1200 px the sidebar is permanently docked at 240 px wide and body padding is shifted to make room; on narrower screens it collapses behind a hamburger toggle (just below the site nav) that opens an overlaid drawer with backdrop, Escape-to-close, and auto-close after a link click. Active page is highlighted with the brand cyan→violet accent and `aria-current="page"`. New CSS lives in [manual/site.css](https://github.com/happytunesai/MidiEditor_AI/blob/main/manual/site.css) under *DOC SIDEBAR*; the legacy `.doc-subnav` selector and its `<div>` injection were removed. Any cached pages that still contain a `.doc-subnav` element are removed at runtime so the two bars never coexist.
* **DOC-MANUAL-REFRESH-001 - midieditor-ai.de visual refresh** - follow-up polish on top of the new sidebar nav: every manual page now inherits the brand `--gradient-hero` background plus the subtle cyan grid overlay from the index hero (fixed via `body::before` in `manual/site.css`), the floating sidebar card sits in a 20 px inset with rounded corners + soft shadow, and the prose column was widened by ~15 % (960 → 1104 px max-width) so long-form pages aren't visually squeezed by the rail. The `.toc-shortcuts` "On this page" list in [manual/shortcuts.html](https://midieditor-ai.de/shortcuts.html) is now an auto-fill button grid (14 emoji-iconed push-button cards with brand-cyan hover border + lift). Tempo Conversion was relocated from the FFXIV group to the Editor group in `navigation.js` because it's a general MIDI tool, not FFXIV-specific. [manual/midi-overview.html](https://midieditor-ai.de/midi-overview.html) was rewritten from a plain `<ul>` of paragraphs into a card-based primer: brand hero, 5 stat tiles (16 channels · 128 notes · 128 velocities · 128 GM programs · drum ch 10), a Tracks-vs-Channels two-panel callout, an 11-card event grid (added the missing Aftertouch + GM-drum-map facts, renamed Key/Channel Pressure → Aftertouch, added Lyric meta-event), refreshed I/O section mentioning FluidSynth + RTP-MIDI + USB-MIDI, and a *Learn more* panel linking to **midi.org**, the official spec, GM sound set, MIDI 2.0, Wikipedia, plus internal cross-links. Old anchor IDs (`tracksandchannels`, `events`, `io`) preserved.

### Files Modified

* `src/midi/FfxivEqualizerService.h` / `.cpp` - NEW. Singleton mixer service: built-in instrument table (28 rows), `gainFor(program, isDrum)`, mute, master gain, preset CRUD (Save As / Delete / Reset / Revert), QSettings persistence. Emits `mixChanged()` on every mutating call.
* `src/midi/FluidSynthEngine.h` / `.cpp` - added `playPreviewArpeggio(program, isDrum)`, `applyFfxivEqualizerAttenuation(channel)`, `ffxivEqualizerCb(gain)`, and the static `_exportCurrentProgram[16]`. Wired `FfxivEqualizerService::mixChanged` in `initialize()` so slider edits push GEN_ATTENUATION instantly. Live `sendMidiData` PC handler and offline `exportPlaybackCallback` both now route through `applyFfxivEqualizerAttenuation()`.
* `src/gui/FfxivEqualizerDialog.h` / `.cpp` - NEW. Modal dialog with 28 rows (slider + spinbox + mute + reset + ▶ Preview), preset header (combo + Save As / Delete / Reset to Built-in), master gain, search filter, Apply / Cancel.
* `src/gui/MidiSettingsWidget.h` / `.cpp` - added the new **Open FFXIV SoundFont Equalizer…** button in the FluidSynth settings group (gated on the FFXIV mode checkbox) plus the `onOpenFfxivEqualizer()` slot and the `FfxivEqualizerDialog.h` include.
* `src/gui/MainWindow.h` / `.cpp` - added the **Tools → FFXIV SoundFont Equalizer…** menu entry, the matching `openFfxivEqualizer()` slot, and the `FfxivEqualizerService::loadFromSettings()` startup hook.
* `src/gui/AppearanceSettingsWidget.cpp` - Theme dropdown entry renamed to **MidiEditor AI (Default)** so the default is unambiguous.
* `src/gui/Appearance.cpp` - first-run theme default flipped to `ThemeBrand` (THEME-DEFAULT-001); `_toolbarTwoRowMode` and `_toolbarCustomizeEnabled` defaults flipped to `true` (TOOLBAR-DEFAULT-001).
* `src/gui/LayoutSettingsWidget.cpp` - `getDefaultToolbarOrder()`, `getDefaultToolbarEnabledActions()`, `getDefaultToolbarRowDistribution()` rewritten to emit the curated 2-row layout (TOOLBAR-DEFAULT-001).
* `src/gui/MainWindow.cpp` - guard around the 2-second startup updater `QTimer::singleShot` plus the tempo/timesig anchor guard in `deleteSelectedEvents()`. New `_voiceLaneAutoFollowAction` (View menu) + central `updateVoiceLaneVisibility()` helper + `FluidSynthEngine::ffxivSoundFontModeChanged` connection driving the OR-combined visibility rule (UX-VOICE-LANE-002).
* `src/gui/MainWindow.h` - added `_voiceLaneAutoFollowAction` and `updateVoiceLaneVisibility()` declarations (UX-VOICE-LANE-002).
* `src/gui/PerformanceSettingsWidget.cpp` - new *Updates* group with the **Check for updates at startup** checkbox.
* `src/gui/MatrixWidget.cpp` / `src/gui/ProtocolWidget.cpp` - DPR-aware back-buffer allocation (RENDER-DPR-001).
* `src/gui/FfxivVoiceLaneWidget.h` / `.cpp` - edit-cursor + live playback overlay (UX-VOICE-LANE-001).
* `src/gui/FfxivSoundFontHelper.cpp` - output-port switch + force-init + every-path registration in the FFXIV onboarding flow (B-FIELD-002).
* `src/ai/FFXIVChannelFixer.cpp` - new `dominantNoteChannel()` helper preserving CH9 percussion in Rebuild mode (B-FFXIV-PERC-001).
* `tests/test_ffxiv_equalizer_service.cpp` - NEW. 13 Qt Test methods covering the equalizer service (see Test Harness above).
* `tests/CMakeLists.txt` - registered the new test executable plus the WIN32 `set_tests_properties(... PATH=${_qt_bin_dir}; ...)` entry so `Qt6Test.dll` resolves under ctest.
* `manual/menu-tools.html` - new FFXIV SoundFont Equalizer row in the Tools-menu reference table.
* `manual/soundfont.html` - new `#ffxiv-equalizer` section with screenshots of the dialog and both entry points.
* `manual/screenshots/FFXIV-SoundFont-Equalizer.png`, `FFXIV-SoundFont-Equalizer_midi_menu.png`, `FFXIV-SoundFont-Equalizer-toolmenu.png` - NEW manual screenshots.
* `run_environment/midieditor.ico` - replaced legacy ICO with the new branded logo (B-FIELD-001).
* `manual/navigation.js` - flat `docPages` array replaced with grouped `docGroups` tree; renders an `<aside class="doc-sidebar">` rail with a hamburger toggle + backdrop drawer for small screens (DOC-NAV-001).
* `manual/site.css` - `.doc-subnav` block removed; new *DOC SIDEBAR* block (`.doc-sidebar`, `.doc-sidebar-toggle`, `.doc-sidebar-backdrop`, group / link styling, ≥1200 px docked-rail body shift, ≤1199 px drawer mode) (DOC-NAV-001). Body now uses `var(--gradient-hero)` + a fixed cyan grid `body::before` overlay, the docked sidebar became a floating card (20 px inset · rounded · soft shadow), and the prose column max-width grew to 1104 px (DOC-MANUAL-REFRESH-001).
* `manual/navigation.js` - Tempo Conversion moved from the FFXIV group into the Editor group of `docGroups` (DOC-MANUAL-REFRESH-001).
* `manual/shortcuts.html` - `.toc-shortcuts` "On this page" list converted from a 2-column `<ul>` into a `.toc-grid` of 14 emoji-iconed push-button cards with brand-cyan hover (DOC-MANUAL-REFRESH-001).
* `manual/midi-overview.html` - full rewrite: brand hero, 5-tile stats strip, Tracks-vs-Channels two-panel callout, 11-card event grid (added Aftertouch + GM drum-map + Lyric meta-event), refreshed I/O section, and a *Learn more* panel linking out to midi.org, the spec, GM, MIDI 2.0 and Wikipedia (DOC-MANUAL-REFRESH-001).

</details>

---

## [1.6.0] - 2026-05-02 - Voice Limiter, Tempo Conversion & Paste Special

### Summary

* **FFXIV voice-limiter awareness** (Phase 32) - read-only `analyze_voice_load` AI tool plus the **MidiPilot → Tools → Analyze Voice Load** menu surface a per-tick voice peak, the 16-voice ceiling, and per-channel rate hotspots so dense compositions can be audited *before* an in-game performance drops notes.
* **Time-preserving tempo conversion** (Phase 33) - new **Tools → Tempo Tools → Convert Tempo, Preserve Duration…** dialog plus right-click entry points on the channel/track list. Scales every event's tick position by `target_bpm / source_bpm` and rewrites the tempo meta in one atomic, undoable operation, so a 90 BPM vocal lines up with a 180 BPM project at the same real-time speed.
* **Paste Special - cross-instance track/channel assignment** (Phase 34) - copying a multi-track arrangement from another MidiEditor instance and pasting into a new file no longer collapses everything onto the current edit track. The new **Edit → Paste Special…** dialog offers three modes: *Create new tracks per source* (default), *Preserve source track + channel mapping (1:1)*, and *Paste to current edit track + channel (legacy)*. Track creation is part of the same protocol action so a single Ctrl+Z undoes the paste *and* the new tracks together. Ctrl+V automatically opens this dialog whenever cross-instance clipboard data is present.
* **Copy to Track / Copy to Channel** (Phase 36) - new **Tools → Copy events to track…** and **Tools → Copy events to channel…** entries duplicate the current selection 1:1 onto another track / channel while leaving the originals in place. The new copies become the active selection so an immediate *Octave Up* / velocity edit only touches the duplicates.

<details>
<summary>Full Changelog - Voice Limiter, Tempo Conversion & Paste Special</summary>

### Phase 32 - FFXIV Voice Limiter / Awareness

* **VOICE-001 - `analyze_voice_load` AI tool** - new entry in [src/ai/ToolDefinitions.cpp](src/ai/ToolDefinitions.cpp), gated on `AI/ffxiv_mode`. Returns `globalPeak`, `overflowRanges` (tick spans where simultaneous voices > 16), and `rateHotspots` (per-channel passages exceeding the 14 notes/sec/channel cap). Implemented in [src/ai/FfxivVoiceLoadCore.cpp](src/ai/FfxivVoiceLoadCore.cpp) so the analysis is testable in isolation without pulling in MidiFile/Selection.
* **VOICE-002 - Voice load lane** - optional dense-score visualiser stripe under the velocity lane in [src/gui/MatrixWidget.cpp](src/gui/MatrixWidget.cpp); colour-coded green/yellow/red against the 16-voice ceiling.
* **VOICE-003 - Test coverage** - [tests/test_ffxiv_voice_analyzer.cpp](tests/test_ffxiv_voice_analyzer.cpp) covers empty input, monophonic = 1 voice, 17-note chord overflow detection, per-channel rate hotspots, and simultaneous-chord-on-different-channels accounting.

### Phase 33 - Time-Preserving Tempo Conversion

* **TEMPO-CONV-001 - Convert Tempo dialog** - new [src/gui/TempoConversionDialog.cpp](src/gui/TempoConversionDialog.cpp) under **Tools → Tempo Tools**. Prompts for source/target BPM, scope (whole file / events only / per channel / selected events), and a tempo handling mode (replace fixed tempo / scale existing tempo curve / events only). Applied inside a single `Protocol::startNewAction()` so Ctrl+Z is one step.
* **TEMPO-CONV-002 - Engine in `TempoConversionService`** - [src/converter/TempoConversionService.cpp](src/converter/TempoConversionService.cpp) implements `preview()` and `apply()`. Three passes: (1) collect target events by scope, (2) scale tick positions by `target/source`, (3) rewrite tempo events according to the chosen `TempoMode` (`ReplaceFixed` / `ScaleTempoMap` / `EventsOnly`).
* **TEMPO-CONV-003 - Right-click entry points** - channel list and track list both surface **Convert Tempo, Preserve Duration…** scoped to the clicked row, in [src/gui/ChannelListWidget.cpp](src/gui/ChannelListWidget.cpp) and [src/gui/TrackListWidget.cpp](src/gui/TrackListWidget.cpp).
* **TEMPO-CONV-004 - Test coverage** - [tests/test_tempo_conversion_service.cpp](tests/test_tempo_conversion_service.cpp) ships eight fixtures covering null/zero-BPM error paths, identity-BPM warning, ReplaceFixed tempo collapse, EventsOnly per-channel scope isolation, selected-event-only scaling, and round-trip (90→180→90) restoration.

### Phase 32 - Voice-Awareness UI surfaces (UI counterparts to VOICE-001)

* **VOICE-GAUGE-001 - Toolbar voice gauge** - new [src/gui/FfxivVoiceGaugeWidget.cpp](src/gui/FfxivVoiceGaugeWidget.cpp), a 24-segment stereo-style LED meter with a fixed left `N/16` readout, a reserved `+N` overflow slot and a dedicated tick mark at the documented 16-voice ceiling. Registered as a customisable toolbar action `ffxiv_voice_gauge` so it survives toolbar customisation and *Reset to Defaults*.
* **VOICE-LANE-001 - Piano-roll voice lane** - new [src/gui/FfxivVoiceLaneWidget.cpp](src/gui/FfxivVoiceLaneWidget.cpp) renders an auto-scaled bar chart under the velocity lane: soft / red threshold colouring, dashed red ceiling at 16 with halo + `16` tag, plus a per-channel rate-hotspot strip for any 1-second window exceeding 14 notes/sec. Toggled from **View → Show Voice Lane** and from clicking the toolbar gauge.
* **VOICE-AUTOBIND-001 - Voice Awareness auto-binds to FFXIV SoundFont Mode** - new **Settings → MIDI → FFXIV → Voice Limiter** group; enabling FFXIV Mode flips Voice Awareness on (gauge + lane visible, analyser running), disabling it stops the analyser entirely so non-FFXIV users pay zero perf cost. Manual override persists at `FFXIV/voiceLimiter/userOverride`. Wired through `FluidSynthEngine::ffxivSoundFontModeChanged(bool)`, mirroring the bard-accurate-mode auto-bind from 1.5.3 (BARD-MODE-001).
* **VOICE-TAILS-001 - Empirical sample-tail model** - `FfxivVoiceLoadCore::sampleTailMs()` extends each NoteOn..NoteOff window by an estimated audible release per GM family / drum pitch (Lute / Harp / Piano 0.5-0.9 s, Cymbal 1.2 s, Snare 0.2 s, …) so the voice count matches in-game / MogNotate observations instead of under-reporting on plucked instruments. Visual thresholds (`green ≤18`, `yellow 19-23`, `red ≥24`) are intentionally relaxed from the documented hard ceiling per empirical in-game testing; the analyser still reports the raw count and overflow against `16` for the AI tool.

### Phase 34 - Paste Special (Cross-Instance Paste)

* **PASTE-SPEC-001 - `SharedClipboard` v2 wire format** - [src/tool/SharedClipboard.cpp](src/tool/SharedClipboard.cpp) bumps `CLIPBOARD_VERSION` from 1 → 2. The new prelude carries a `(trackId → trackName)` table plus a `qint32 sourceTrackId` per event record (per-event header is now 16 bytes). v1 buffers from older instances are rejected via the existing version check. New static accessors `SharedClipboard::sourceTrackList()` and `SharedClipboard::getPasteSourceInfo(index)` surface the metadata to callers.
* **PASTE-SPEC-002 - `PasteSpecialDialog`** - new [src/gui/PasteSpecialDialog.cpp](src/gui/PasteSpecialDialog.cpp). Modal, summary line *"Clipboard: N event(s), M source track(s), C channel(s), D of music"*, three radio buttons (`NewTracksPerSource` / `PreserveSourceMapping` / `CurrentEditTarget`), and *Don't ask again this session* / *Make this the new default* check-boxes (the latter only enabled when the former is). Persistent default lives under `QSettings("Editing/pasteSpecialDefault")`.
* **PASTE-SPEC-003 - `EventTool::pasteFromSharedClipboardWithOptions`** - [src/tool/EventTool.cpp](src/tool/EventTool.cpp). Builds a `QHash<int sourceTrackId, MidiTrack *>` according to `opts.assignment` (NewTracksPerSource creates `Pasted: <name>` tracks via `MidiFile::addTrack()`, PreserveSourceMapping reuses by name and falls back to creating with the original name, CurrentEditTarget collapses to `NewNoteTool::editTrack()` / `editChannel()`). Per-event channel + track is routed via `SharedClipboard::getPasteSourceInfo()`. Pre-snapshots every distinct source channel into `channelCopies` so the protocol covers all of them. Track creation happens inside the same `startNewAction(...)` block so a single Ctrl+Z unwinds everything.
* **PASTE-SPEC-004 - Backwards compatibility** - legacy `EventTool::pasteFromSharedClipboard()` becomes a thin wrapper using `CurrentEditTarget`, so the existing Ctrl+V cross-instance path is byte-identical to 1.5.x.
* **PASTE-SPEC-005 - `Edit → Paste Special…` menu** - [src/gui/MainWindow.cpp](src/gui/MainWindow.cpp) registers the new action, builds a `PasteClipboardSummary` from the deserialised metadata, opens the dialog, persists the chosen default to `QSettings`, and dispatches into `EventTool::pasteFromSharedClipboardWithOptions(opts)`.
* **PASTE-SPEC-006 - Ctrl+V routes through Paste Special** - [src/gui/MainWindow.cpp](src/gui/MainWindow.cpp) `MainWindow::paste()` now opens the Paste Special dialog whenever `EventTool::hasSharedClipboardData()` reports cross-instance data; the in-process clipboard keeps the legacy fast path. The dialog's *Don't ask again this session* toggle silences the modal for subsequent Ctrl+V presses and reuses the chosen assignment.

### Phase 36 - Copy to Track / Copy to Channel

* **COPY-TARGET-001 - `EventTool::copySelectionToTrack` / `copySelectionToChannel`** - [src/tool/EventTool.cpp](src/tool/EventTool.cpp). Duplicates the current selection 1:1 onto a chosen track or channel (0..15), keeps the originals in place, snapshots each touched `MidiChannel` exactly once for the protocol, and sets the new copies as the active selection so the user can immediately apply *Octave Up*, velocity edits, etc. NoteOn/Off pairing is preserved via `cloneEventOnto()`. Copy-to-Channel rejects meta channels (16/17/18) by contract.
* **COPY-TARGET-002 - Tools menu integration** - [src/gui/MainWindow.cpp](src/gui/MainWindow.cpp) adds **Tools → Copy events to track…** and **Tools → Copy events to channel…**. Channel submenu is populated once with channels 0-15; track submenu is rebuilt from `updateTrackMenu()` whenever the file's track list changes. Both menus are gated on a non-empty selection via `checkEnableActionsForSelection()`.

### Bug Fixes

* **DARKMODE-MOVETO-001 - Eye icons in Move-to context submenus were unreadable in dark themes (legacy bug)** - `MatrixWidget::contextMenuEvent()`'s **Move to Track** / **Move to Channel** submenus loaded `all_visible.png` / `all_invisible.png` directly via `QIcon(":/...")`, bypassing `Appearance::adjustIconForDarkMode()`. Result: black-on-dark glyphs that were effectively invisible in every dark theme since UX-CTX-001 shipped in v1.4.2. Both icons are now routed through `Appearance::adjustIconForDarkMode(QStringLiteral(...))` so the eye glyphs invert and stay readable in cascading menus across all themes. Regression since v1.4.2.

</details>

---

## [1.5.3] - 2026-04-29 - Bard-Accurate Playback (Closer to In-Game Sound)

### Summary

* **FFXIV bard-accurate playback mode** - when FFXIV SoundFont Mode is on, FluidSynth now reshapes its output so MidiEditor AI sounds much closer to the in-game bard performance instead of a generic GM player. Auto-enabled with FFXIV mode, persisted under `FluidSynth/bardAccurateMode` (default on); toggling either flag off restores the user's reverb/chorus state and 256-voice polyphony (BARD-MODE-001).
* **Phase 1 - Dry & capped** - in bard mode FluidSynth disables reverb (`fluid_synth_set_reverb_on(0)`) and chorus (`fluid_synth_set_chorus_on(0)`), caps polyphony to **16 voices** (`fluid_synth_set_polyphony(16)`) to match the in-game bard's hard voice limit, and the default sample rate is now **48 kHz** to match WASAPI shared-mode (BARD-DRY-001).
* **Phase 2 - Bard dynamics** - per-instrument-per-register **minimum note length** table modelled after the in-game bard's instrument behaviour (Harp ≥ 1.13 s, Piano ≥ 1.53 s, Flute clamp 0.5-4.5 s, Snare 0.26 s, …). NoteOff is held by `QTimer::singleShot` with a per-(channel,key) generation counter so engine reset / SoundFont reload can't fire stale lambdas. Volume (CC7) and expression (CC11) are reshaped through a **cubic perceptual curve** (`v = (CC7/127)·(CC11/127); v³`) and emitted on CC7 only. Velocity is forced to **127** on every NoteOn so dynamics flow through the curve (BARD-DYN-001).
* **Phase 3 - Percussion parity** - new `FluidSynthEngine::ffxivDrumProgramForGmNote()` maps GM Standard-Kit keys (35/36 kick → 117 BassDrum; 37/38/40 snare → 118; 41/43/45/47/48/50 toms → 47 Timpani; 42/44/46 hats + 49/51/52/53/55/57/59 cymbals → 119 Cymbal; 60-81 hand drums / blocks / shakers → 116 Bongo) to the closest FFXIV percussion preset. `MidiOutput::sendCommand` first tries the existing track-name lookup (`drumProgramForTrackName`), then falls back to the GM-key map so single-channel GM drum tracks finally route correctly instead of all hits sharing one preset (BARD-DRUM-001).
* **Audio export now honours FFXIV mode (all formats)** - offline rendering (Export → WAV / FLAC / OGG / MP3) used `fluid_player_t` directly and bypassed the live FFXIV remap, so e.g. *Acoustic Guitar (nylon)* exported as Piano. A new playback callback runs the same bank-select forcing and program-fallback table during export so every rendered file - regardless of format - sounds the same as live playback (BARD-EXPORT-001).
* **Mute- and solo-aware audio export (all formats)** - the Export Audio pipeline is now fully channel- *and* track-aware. Channel mute / solo state (`MidiFile::channelMuted()`) is forwarded to the offline render via a new `ExportOptions::mutedChannelsMask`, and any per-track mute is honoured by writing those tracks as empty `MTrk` chunks into the temp MIDI passed to FluidSynth. Drop a single drum track or solo a single guitar and the rendered WAV / FLAC / OGG / MP3 contains exactly that - same behaviour you'd get during live playback (BARD-MUTE-001, BARD-TRACK-MUTE-001).
* **Per-track FFXIV percussion routing in export (all formats)** - for FFXIV percussion tracks (Bass Drum / Snare Drum / Timpani / Bongo / Cymbal, with optional `+N` / `-N` octave suffix) the export pipeline now injects a CH9 Program Change before each NoteOn so the offline FluidSynth player picks the correct bard percussion preset per track. This mirrors the live per-note PC injection in `MidiOutput::sendCommand` and finally lets multi-drum-track arrangements export with the same drum kit balance you hear during playback. Format-agnostic - the routing happens before the encoder, so it applies to WAV, FLAC, OGG and MP3 alike (BARD-DRUM-EXPORT-001).
* **Per-program loudness trim** - the FFXIV SoundFont presets are sampled at uneven levels (ElectricGuitarClean is noticeably quieter than Lute / Harp / Piano). New `bardProgramAttenuationCb()` adds a per-program `GEN_ATTENUATION` (in centibels) on every Program Change in bard mode so the perceived loudness across instruments is balanced; cleared back to 0 when bard mode is turned off (BARD-LOUDNESS-001).

<details>
<summary>Full Changelog - Bard-Accurate Playback (Closer to In-Game Sound)</summary>

### New Features

* **BARD-MODE-001 - Bard-accurate playback mode** - new public API `FluidSynthEngine::setBardAccurateMode(bool)` / `bardAccurateMode()` plus `bardAccurateModeChanged(bool)` signal in [src/midi/FluidSynthEngine.h](src/midi/FluidSynthEngine.h), wired into `applyBardAccuracySettings()` in [src/midi/FluidSynthEngine.cpp](src/midi/FluidSynthEngine.cpp). The mode is gated on **`_ffxivSoundFontMode && _bardAccurateMode`** so toggling either flag restores the user's previous reverb/chorus state and the 256-voice polyphony default. Persisted under `FluidSynth/bardAccurateMode` in `QSettings` (default `true`); reapplied on every `initialize()` and on every `setFfxivSoundFontMode(bool)` call.
* **BARD-DRY-001 - Dry & capped output (Phase 1)** - `applyBardAccuracySettings()` calls `fluid_synth_set_reverb_on(synth, 0)`, `fluid_synth_set_chorus_on(synth, 0)`, `fluid_synth_set_polyphony(synth, 16)` because the in-game bard runs dry (no global reverb/chorus colouring) with a hard 16-voice limit per performer. Default `_sampleRate` raised from 44100.0 to **48000.0** in the constructor and in `loadSettings()` so the FluidSynth engine starts at 48 kHz / WASAPI shared-mode and gives the FFXIV SoundFont presets the sample-rate context they were authored against. Removes the boomy reverb tail that was making FFXIV preset attacks sound smeared compared to the in-game bard.
* **BARD-DYN-001 - Bard dynamics (Phase 2)** - three coordinated changes in `FluidSynthEngine::sendMidiData()`:
  * **Min note length** - new `bardMinNoteLengthMs(instrumentIndex, midiKey, duration)` carries per-instrument-per-register tables (Harp / Piano / Lute / Fiddle / Flute family / Timpani / Bongo / Bass Drum / Snare / Cymbal / Brass / Strings / E-Guitar variants) that match the in-game bard's minimum sustain per instrument and register. NoteOff timing: if `elapsed >= minLen` we send `fluid_synth_noteoff` immediately, else we schedule a `QTimer::singleShot(remaining, this, lambda)` that captures a `QPointer<FluidSynthEngine>` guard, the channel/key, and the current per-(channel,key) generation counter. `resetBardNoteState()` (also called from `initialize()`) bumps the generation counter so any pending lambdas drop their work - no spurious noteoffs after SoundFont reload, song change, or engine shutdown.
  * **Cubic CC7·CC11 curve** - new `applyBardVolumeCurve(channel)` computes `v = (CC7/127) * (CC11/127)`, raises it to the third power, rounds to 0..127 and emits the result on **CC7** while pinning CC11 to 127. The CC handler in `sendMidiData()` intercepts incoming CC7 / CC11, stores them in `_bardCC7[16]` / `_bardCC11[16]`, calls the curve, and short-circuits forwarding so the synth never sees the raw linear values. Matches the perceptual `(vol·expr)^3` response the in-game mix uses.
  * **Force vel=127** - every NoteOn in bard mode is forced to velocity 127; if a previous note for the same (channel,key) is still held by min-length, a NoteOff is flushed first so the synth retriggers cleanly. Mirrors the in-game bard's fixed-FFF note delivery and lets the cubic curve own all dynamics.
* **BARD-DRUM-001 - GM drum-key → FFXIV percussion fallback (Phase 3)** - new `FluidSynthEngine::ffxivDrumProgramForGmNote(int gmNote)` in [src/midi/FluidSynthEngine.h](src/midi/FluidSynthEngine.h) / `.cpp` returns the closest FFXIV bard percussion program for a GM Standard Kit key (35..81 covered). `MidiOutput::sendCommand` in [src/midi/MidiOutput.cpp](src/midi/MidiOutput.cpp) keeps the existing per-track-name path as the primary lookup and falls back to the GM-key map only when `drumProgramForTrackName()` returns -1, so well-tagged GP/MusicXML imports keep working unchanged while generic single-channel GM drum tracks (kick/snare/toms/hats/cymbals on CH9) now route each hit individually instead of all sharing the first injected preset.

### Improvements

* **BARD-CTOR-001 - Per-channel bard state** - `FluidSynthEngine` now tracks the active program per channel (`_bardCurrentProgram[16]`) so the min-note-length lookup can map by current FFXIV bard instrument. NoteOn timestamps and held flags live in `_bardNoteOnMs[16][128]` / `_bardNoteHeld[16][128]`, indexed by a `QElapsedTimer` (`_bardClock`) started from `initialize()`. The generation counter `_bardNoteGen[16][128]` invalidates pending QTimer lambdas without needing to track them explicitly.
* **BARD-INSTMAP-001 - FFXIV instrument index map** - new static `bardInstrumentIndexForProgram(int program)` collapses both common reference program numbers (115 snare, 127 cymbal) and our actual FFXIV SoundFont program numbers (118 snare, 119 cymbal) onto a unified 1..28 instrument index so `bardMinNoteLengthMs` works regardless of how the host sequencer numbered the percussion presets.
* **BARD-CC-001 - CC7/CC11 forwarding policy** - outside bard mode the CC handler keeps the existing FFXIV bank-select (`CC#0` / `CC#32` → 0) behaviour unchanged. Inside bard mode CC7/CC11 are intercepted *before* the bank-select short-circuit so the cubic curve is the only volume path; all other CCs (sustain, pan, modulation, …) pass through untouched.

### Bug Fixes

* **BARD-RESET-001 - Stale NoteOff lambdas after engine reset** - without the generation counter, `QTimer::singleShot` lambdas scheduled before a SoundFont reload or `shutdown()`/`initialize()` cycle could fire `fluid_synth_noteoff` against a freshly initialized synth, occasionally truncating the first notes of the next playback. `resetBardNoteState()` now bumps `_bardNoteGen[ch][key]` for every (channel,key), and the lambda body checks `guard->_bardNoteGen[channel][key] != gen` (plus `_initialized && _synth`) before touching the synth so stale callbacks are dropped silently.

### Audio Export Pipeline

* **BARD-EXPORT-001 - Live-parity FFXIV remap in audio export (all formats)** - offline rendering used `fluid_player_t` directly and bypassed the live `sendMidiData()` path, so the FFXIV bank-select forcing and the program-fallback table never ran during export. New static `FluidSynthEngine::exportPlaybackCallback(void*, fluid_midi_event_t*)` is installed via `fluid_player_set_playback_callback()` whenever FFXIV mode is on; it forces CC#0 / CC#32 to 0 and remaps program changes through the same fallback table as live playback (24→25 Lute, 26→27 Clean Guitar) before forwarding to `fluid_synth_handle_midi_event()`. Because the callback runs ahead of FluidSynth's audio renderer and `audio.file.format` (the encoder selector - WAV / FLAC / OGG / MP3), the remap applies uniformly to every export format the dialog offers. The export synth also picks up the dry/16-voice settings when bard mode is active and seeds `GEN_ATTENUATION` for default program 0 on every channel so tracks that never send a Program Change still get the same loudness trim as live playback. Tracks like *Acoustic Guitar (nylon)* (GM prog 24) now export with the same Lute voicing they have during live playback.
* **BARD-MUTE-001 - Channel mute / solo respected in audio export (all formats)** - `MainWindow::exportAudio()` and `exportAudioSelection()` in [src/gui/MainWindow.cpp](src/gui/MainWindow.cpp) build a `quint32 mutedChannelsMask` from `MidiFile::channelMuted(i)` (which already folds in solo logic) and pass it through the new `ExportOptions::mutedChannelsMask` field. `FluidSynthEngine::exportPlaybackCallback` drops every channel-bound MIDI message (0x80/0x90/0xA0/0xB0/0xC0/0xD0/0xE0) for any channel in the mask, so exporting with only the harp audible produces a harp-only WAV/FLAC/OGG/MP3. The callback is registered whenever the mask is non-zero even outside FFXIV mode, so generic exports also respect mute/solo state across every format. The callback re-applies per-program `bardProgramAttenuationCb()` on every Program Change in offline render so loudness balance matches live playback. Note: the cubic CC7·CC11 curve and per-instrument min-note-length still run only on the live `MidiOutput` timing path; full offline parity for those would require a larger export refactor.
* **BARD-TRACK-MUTE-001 - Per-track mute respected in audio export (all formats)** - `MidiFile::save(QString, bool skipMutedTrackEvents = false, const QHash<QString,int> &drumProgramByTrackName = {})` in [src/midi/MidiFile.cpp](src/midi/MidiFile.cpp) gained two new parameters. With `skipMutedTrackEvents=true`, muted tracks are written as empty `MTrk` chunks (header + end-of-track only) so the offline FluidSynth player can't see their events - required because the offline player flattens to channels and would otherwise still hear muted-track events if multiple tracks share a channel. `MainWindow::exportAudio()` / `exportAudioSelection()` scan `file->tracks()` for any muted track; if found, they force the temp-MIDI export path even for already-`.mid` sources and pass `skipMutedTrackEvents=true`. Applies to every export format because the temp MIDI is the input to a single render pipeline shared by WAV / FLAC / OGG / MP3.
* **BARD-DRUM-EXPORT-001 - Per-track FFXIV percussion routing in audio export (all formats)** - `MidiFile::save()`'s new `drumProgramByTrackName` parameter inserts a delta-0 CH9 Program Change before each NoteOn from a track whose name matches an FFXIV percussion preset (Bass Drum / Snare Drum / Timpani / Bongo / Cymbal, with `+N`/`-N` octave suffix stripped). `MainWindow::exportAudio()` builds this map from `FluidSynthEngine::drumProgramForTrackName()` for every track and forces the temp-MIDI path when the map is non-empty. `FluidSynthEngine::exportPlaybackCallback` flips a new `_exportExplicitPC[16]` flag whenever it sees an explicit Program Change, so the GM-drum-key fallback (`ffxivDrumProgramForGmNote()`) on CH9 NoteOn no longer overwrites the program a named track already requested. CH9 NoteOn / NoteOff in bard mode are now triggered via direct `fluid_synth_noteon` / `fluid_synth_noteoff` calls instead of `fluid_synth_handle_midi_event`, which was silently routing CH9 events into a non-existent percussion bank. Because both the temp-MIDI PC injection and the callback fallback run before FluidSynth's encoder stage, the per-track drum routing is identical for WAV, FLAC, OGG and MP3.

### Technical / Internal

* **FLUIDSYNTH-SR-001 - Default sample rate raised to 48 kHz** - both the constructor (`_sampleRate(48000.0)`) and `loadSettings()` (`settings->value("sampleRate", 48000.0)`) now default to 48 kHz so a fresh install or a settings file without the key matches WASAPI shared-mode and the sample-rate context the FFXIV SoundFont presets were authored against. Existing user overrides are honoured.
* **PLAN-08-001 - Phase status updated** - internal planning doc Phases 1-3 marked ✅ implemented with the actual function/setting names, leaving Phase 4 (audio period tuning, in-game OBS A/B reference) as the only outstanding item.

</details>

---

## [1.5.2] - 2026-04-28 - QoL Update: FFXIV SoundFont Toolbar Toggle & Auto-Setup

### Summary

* **One-click FFXIV SoundFont Mode toolbar toggle** - new `XIV` button next to the existing `MCP` button flips FFXIV SoundFont Mode on/off without opening Settings, stays in sync with the checkbox via a new `ffxivSoundFontModeChanged(bool)` signal, and is registered as a customisable toolbar action `ffxiv_toggle` (FFXIV-TOGGLE-001).
* **Auto-download + snapshot/restore orchestration** - toggling FFXIV Mode on auto-locates the FFXIV SoundFont (stack → disk → `DownloadSoundFontDialog`), snapshots the previous non-FFXIV selection to `QSettings("FFXIV/savedEnabledSoundFonts")`, and restores it verbatim on disable, with a Microsoft GS Wavetable Synth fallback when the FluidSynth stack ends up empty (FFXIV-AUTO-001).
* **Piano roll opens centred on C3..C6 by default** - empty/new files now position the matrix viewport so the playable middle octaves sit in the visible centre regardless of window height, instead of dropping the user at C7+ or C1- (QOL-VIEW-001).
* **Dark-mode tinting bug for the green `mcp_on` toolbar icon** - the *MCP server running* indicator was painted gray-on-gray in dark themes; added `mcp_on` to the `Appearance::adjustIconForDarkMode` skip list so coloured "active" icons render verbatim (DARKMODE-MCP-001).
* **Generic dark-mode artwork override via `<name>_dark.png`** - `Appearance::adjustIconForDarkMode(QString)` now auto-uses an explicit `*_dark.png` sibling when one exists, fixing the gold-text `ffxiv_fix` icon and giving every future icon a drop-in dark variant path (DARKMODE-VARIANT-001).
* **Manual updates for the new toolbar toggle** - added a Tools row in `manual/menu-tools.html` and a new "FFXIV SoundFont Mode - Toolbar Toggle" section in `manual/soundfont.html` with inline `XIV_on/off` previews and matching CSS exceptions in `manual/style.css` (DOC-XIV-001).

<details>
<summary>Full Changelog - FFXIV SoundFont Toolbar Toggle & Auto-Setup</summary>

### New Features

* **FFXIV-TOGGLE-001 - Toolbar toggle for FFXIV SoundFont Mode** - new dedicated `XIV` button next to the existing `MCP` toolbar button so the mode can be flipped with a single click instead of opening *MIDI Settings → FluidSynth → FFXIV SoundFont Mode* every time. Implemented as `FfxivToggleWidget` ([src/gui/FfxivToggleWidget.cpp](src/gui/FfxivToggleWidget.cpp)) using the same paint/hover idiom as `McpToggleWidget`: two preloaded pixmaps (`XIV_on.png` / `XIV_off.png` in [run_environment/graphics/tool/](run_environment/graphics/tool)) swapped per state, no opacity dim, fixed 40×40 px so the toolbar layout stays uniform. Stays in sync with the Settings checkbox via the new `FluidSynthEngine::ffxivSoundFontModeChanged(bool)` signal (only emitted on actual value change). Registered as a customisable toolbar action `ffxiv_toggle` in [src/gui/LayoutSettingsWidget.cpp](src/gui/LayoutSettingsWidget.cpp) with own default-list entry, so it survives toolbar customisation and *Reset to Defaults*.
* **FFXIV-AUTO-001 - Auto-download of the FFXIV SoundFont on first enable** - toggling FFXIV Mode on (button or checkbox) now goes through the new `FfxivSoundFontHelper` ([src/gui/FfxivSoundFontHelper.cpp](src/gui/FfxivSoundFontHelper.cpp)). Resolution order: FFXIV SF already in the FluidSynth stack → on disk in `<appDir>/soundfonts/` → otherwise the user is asked *"Download FFXIV SoundFont now?"* and the existing `DownloadSoundFontDialog` opens scoped to the FFXIV entry. The downloaded file is auto-loaded into the engine and selected, all other SoundFonts are disabled, and the engine flag flips on. If the user cancels the download the toggle reverts to OFF - no half-state. SF detection is by basename match (`ff14*` or `ffxiv*`, case-insensitive).
* **FFXIV-AUTO-001 - Snapshot + restore of the previous SoundFont selection** - before enabling FFXIV Mode the helper snapshots all currently enabled non-FFXIV SoundFonts to `QSettings("FFXIV/savedEnabledSoundFonts")`. On disable, the snapshot is restored verbatim (re-loading any SF that was unloaded in the meantime). If the snapshot is empty or all snapshotted files are gone, the first non-FFXIV SF in the stack is enabled as a sane fallback.
* **FFXIV-AUTO-001 - Microsoft GS Wavetable Synth fallback** - if disabling FFXIV Mode leaves the FluidSynth stack with zero enabled SoundFonts (clean install / freshly cleared list), the helper switches the active MIDI output to the system *"Microsoft GS Wavetable Synth"* port (matched by name) and shows a one-line info dialog so playback keeps working out of the box.
* **QOL-VIEW-001 - Piano roll opens centred on the C3..C6 range** - when MidiEditor AI starts with an empty file (or any file with no notes) the matrix viewport is now positioned so that the playable middle octaves (lines 43..79, midpoint line 61) sit in the centre of the visible area regardless of window height. Implemented in [src/gui/MatrixWidget.cpp](src/gui/MatrixWidget.cpp) `setFile()`: when the existing `maxNote - 5` heuristic reports no notes, `startLineY = 61 - linesInView/2` (clamped to 0). Files that contain notes keep the previous "scroll to the highest note in the song" behaviour byte-identically - only the empty-file QoL case changes, so the user can start drawing immediately without scrolling.

### Bug Fixes

* **DARKMODE-MCP-001 - Dark mode tinted the green `mcp_on` toolbar icon to gray** - `Appearance::adjustIconForDarkMode` paints a `(180,180,180)` overlay over every non-skipped icon to lift black artwork against dark backgrounds, but the MCP "active" icon is intentionally green and was missing from the `skipIcons` list. Result: the *MCP server running* state looked the same medium-gray as the *stopped* state in dark themes - original v1.4.0 oversight when the MCP toolbar toggle was first introduced. Added `mcp_on` (and the new `XIV_on`) to the skip list in [src/gui/Appearance.cpp](src/gui/Appearance.cpp) so coloured "active" toolbar icons render verbatim in every theme. Regression since v1.4.0.
* **DARKMODE-VARIANT-001 - Dark mode tinted the gold-text `ffxiv_fix` Tools icon** - the FFXIV Channel Fixer icon has a black harp glyph (hard to read on dark backgrounds) **and** gold lettering (which the gray overlay flattens). Solved generically: `Appearance::adjustIconForDarkMode(QString iconPath)` now looks for an explicit `<name>_dark.png` variant next to the original and, if present, returns it verbatim (no tinting, no inversion). Shipped `run_environment/graphics/tool/ffxiv_fix_dark.png` as the first variant. The same pattern works for any future icon - drop a `*_dark.png` next to the file and it is picked up automatically in dark mode.
* **DARKMODE-XIV-001 - `XIV_off` toolbar icon was unreadable in dark mode** - the new OFF state is intentionally black, but the `FfxivToggleWidget` constructor was loading the pixmap directly via `QPixmap(...)` instead of going through `Appearance::adjustIconForDarkMode`, so it stayed black on a dark toolbar. Routed both `XIV_on` and `XIV_off` through `Appearance::adjustIconForDarkMode(QPixmap, name)` (mirroring `McpToggleWidget`); the `mcp_on`/`XIV_on` skip-list entry above keeps the green ON variant untouched while the OFF variant is lifted to light gray for dark themes.

### Documentation

* **DOC-XIV-001 - Manual entries for the new FFXIV SoundFont toolbar toggle** - added a *FFXIV SoundFont Mode toggle* row to [manual/menu-tools.html](https://midieditor-ai.de/menu-tools.html) (right under the FFXIV Channel Fixer entry, with inline `XIV_on/off` previews) and a new *"FFXIV SoundFont Mode - Toolbar Toggle"* section to [manual/soundfont.html](https://midieditor-ai.de/soundfont.html) (`#ffxiv-toolbar-toggle`) covering Smart Enable (snapshot → locate → auto-download → activate) and Smart Disable / Fallback (restore snapshot → first non-FFXIV SF → Microsoft GS Wavetable Synth). [manual/style.css](https://github.com/happytunesai/MidiEditor_AI/blob/main/manual/style.css) gained a CSS exception for `XIV_on`/`XIV_off` (no inversion, native 72×25 size) so the inline previews render correctly in dark themes.

### Notes

* Version bumped to **1.5.2** in `CMakeLists.txt`.
* The FFXIV download URL is the existing release asset at `https://github.com/happytunesai/MidiEditor_AI/releases/download/soundfonts/FF14-c3c6-fixed.sf2`, already wired into `DownloadSoundFontDialog`.
* No agent / AI behaviour changes in this release.

### Files Added

* `src/gui/FfxivToggleWidget.h` - toolbar widget header for the new `XIV` button.
* `src/gui/FfxivToggleWidget.cpp` - toolbar widget implementation (paint/hover/click, syncs to `FluidSynthEngine::ffxivSoundFontModeChanged`).
* `src/gui/FfxivSoundFontHelper.h` - public namespace API for enable/disable orchestration.
* `src/gui/FfxivSoundFontHelper.cpp` - auto-download + snapshot/restore + Microsoft GS Wavetable Synth fallback logic.
* `run_environment/graphics/tool/XIV_on.png` - green ON-state toolbar icon (72×25 native).
* `run_environment/graphics/tool/XIV_off.png` - neutral OFF-state toolbar icon (72×25 native).
* `run_environment/graphics/tool/ffxiv_fix_dark.png` - explicit dark-mode variant of the FFXIV Channel Fixer icon (first user of the new `<name>_dark.png` lookup).
* `manual/tools/XIV_on.png` / `manual/tools/XIV_off.png` - manual copies of the toolbar icons for inline previews.

### Files Modified

* `src/midi/FluidSynthEngine.h` / `.cpp` - added `ffxivSoundFontModeChanged(bool)` signal, emitted only on actual value change to avoid feedback loops with the toolbar widget.
* `src/gui/MainWindow.h` / `.cpp` - created `ffxivToggleAction`, registered it in the action map, special-cased the toolbar widget instantiation in all four toolbar code paths, and seeded two action-order lists.
* `src/gui/LayoutSettingsWidget.cpp` - registered `ffxiv_toggle` in the toolbar registry and appended it to all five default action-order lists.
* `src/gui/MidiSettingsWidget.cpp` - `onFfxivModeToggled` now routes through `FfxivSoundFontHelper::requestEnable/Disable` and reverts the checkbox if the user cancels the download dialog.
* `src/gui/MatrixWidget.cpp` - empty-file branch in `setFile()` centres the viewport on the C3..C6 range (line 61); files with notes are unchanged.
* `src/gui/Appearance.cpp` - extended `skipIcons` with `XIV_on` + `mcp_on`; added automatic `<name>_dark.png` lookup in `adjustIconForDarkMode(QString)`.
* `resources.qrc` - registered `XIV_on.png`, `XIV_off.png`, `ffxiv_fix_dark.png`.
* `manual/menu-tools.html` - added the FFXIV SoundFont Mode toggle row with inline icon previews.
* `manual/soundfont.html` - added the new `#ffxiv-toolbar-toggle` section covering enable/disable orchestration.
* `manual/style.css` - added CSS exception so the wide `XIV_on/off` icons render at native 72×25 size and the green ON variant is not inverted in dark themes.

</details>

---

## [1.5.1] - 2026-04-28 - FFXIV SoundFont Mapping Fixes

### Bug Fixes

* **FFXIV SoundFont - Acoustic Guitar (nylon) silently played as Piano** - `FF14-c3c6-fixed.sf2` exposes Lute on GM program **25** (Acoustic Guitar steel slot), not 24, and `Snare Drum` / `Cymbal` on **118 / 119** rather than 115 / 127. The FFXIV instrument → GM-program tables in [src/ai/FFXIVChannelFixer.cpp](src/ai/FFXIVChannelFixer.cpp) and [src/ai/ToolDefinitions.cpp](src/ai/ToolDefinitions.cpp) used the old (wrong) numbers, so the FFXIV Channel Fixer and the AI agent emitted Program Changes onto empty preset slots; FluidSynth then silently fell back to bank 0 / prog 0 (= Piano). Verified against the SF2 `phdr` chunk and corrected to 25 / 118 / 119.
* **FluidSynth - GM program fallback when running with the FFXIV SoundFont** - old or imported MIDIs (e.g. Guitar Pro, MusicXML) frequently send Program Change 24 (Acoustic Guitar nylon) or 26 (Acoustic Guitar jazz). The FFXIV SoundFont contains no preset for those slots, so they collapsed to Piano. Added a small remap in `FluidSynthEngine::sendMidiData()` (only active when **FFXIV SoundFont Mode** is on): `24 → 25` (Lute), `26 → 27` (Clean Guitar). The remap is logged via `qDebug` as `prog 24 → 25 (FFXIV fallback)`. All other programs are passed through unchanged.

---

## [1.5.0] - 2026-04-21 - Live Agent Streaming, Dynamic Models, Prompt Profiles, Agent Conductor & GPT-5.5 Isolation

### Summary

* **Live agent streaming on every provider (Phase 25 + 27)** - the Agent loop streams assistant text, tool-call arguments and reasoning live for OpenAI Chat-Completions, OpenAI Responses-API (`gpt-5*`), OpenRouter Chat-Completions and native Gemini (`:streamGenerateContent?alt=sse` with `thinkingConfig.includeThoughts:true`). A single `extractReasoningFromJson()` covers Responses-API reasoning items, Chat-Completions `reasoning_content`, Gemini `parts[].thought` and Anthropic `thinking` blocks, so the MidiPilot 💭 thought block renders live everywhere. Gemini 3.x's mandatory `part.thoughtSignature` is captured during streaming and echoed back on the follow-up `functionCall`, so multi-step Gemini agent loops no longer 400 with *"missing thought_signature"*.
* **GPT-5-family Responses-API routing (Phase 27.8)** - OpenAI `gpt-5*` reasoning models with tools route through `/v1/responses` consistently, including reasoning summaries, tool-call argument reassembly, usage normalisation and a stable `prompt_cache_key` for repeated requests.
* **Per-session streaming fallback with Force Streaming override (Phase 27.7 + 31.1)** - every streaming request is armed with a non-streaming retry; on HTTP 4xx/5xx, network error, or HTTP 200 with no parsable content/tool calls, MidiPilot transparently retries via `sendRequest` / `sendMessages` and marks the `(provider, model, mode)` triple with a warning icon for the rest of the session - Simple Mode and Agent Mode are tracked separately so a streaming failure in one mode never poisons the other. The Settings model dropdown, MidiPilot footer dropdown and the **Force Streaming for This Model** button show which mode is blocked: `⚠ <model> (Simple)` / `(Agent)` / `(Simple+Agent)`.
* **Dynamic provider model list with favourites & non-LLM filter (Phase 26)** - model dropdowns drop their hardcoded entries; a 🔄 refresh button queries the active provider's `/models` endpoint, normalises the four response shapes (OpenAI / OpenRouter / Gemini / Custom) into `<userdata>/midipilot_models.json` (7-day TTL) and feeds `AiClient::contextWindowForModel` cache-first. Every cached model runs through `ModelFavorites::isLikelyChatModel` to drop image/audio/embedding/tts entries, and a new **Settings → AI → "Manage favourites…"** dialog persists per-provider favourites at `AI/favorites/<provider>` and shows favourites-only when any are pinned.
* **Persistent per-turn metadata + scrollable history popup (Phase 27.5 + 27.6)** - `MidiPilotHistory/<id>.json` now stores a `turns[]` array (reasoning text, agent steps, latency, provider, model, token counts) alongside `messages[]`; `loadConversation()` re-renders saved 💭 thoughts and `🔧 Steps` summaries so reopened conversations look like they did live. The history dropdown is a frameless `QDialog` with `QLineEdit` search, date-grouped scroll list and per-row Load / Delete buttons that stays usable past hundreds of conversations.
* **OpenRouter robustness (Phase 28)** - *transient upstream errors* (`"provider returned error"` / `"provider_name"` / HTTP 400 + openrouter) are reclassified as `RetryKind::Network` and ride the existing 3-attempt back-off so the retry routes to a different upstream. *Capability-aware* HTTP 404 *"No endpoints found that support tool use"* (and the generic *"does not support tools / function calling"* family) is now caught up-front: `AiClient::markToolsIncapableForCurrentModel` persists the flag at `AI/incapable_tools/<provider>:<model>`, MidiPilot posts a clear "Model does not support tool calling - pick a different model or switch to Simple mode" bubble instead of burning three retries on a permanent gap, and `onSendMessage` short-circuits the agent loop until the user changes model.
* **Per-Model Prompt Profiles (Phase 29)** - new `PromptProfileStore` and **Settings → AI → "Prompt Profiles…"** dialog let the user (or a built-in profile) attach a custom system prompt to one or more `provider:model` entries via checkbox, with optional glob suffixes (`gpt-5.5*`) and an "append to default" flag. Resolution runs in `MidiPilotWidget::buildSystemPrompt()` before the default is emitted; sidebar status shows *Prompt: <name>* whenever a profile is active. Ships read-only with **GPT-5.5 Decisive**, bound to `openai:gpt-5.5*` / `openrouter:openai/gpt-5.5*`, that appends explicit "commit after one short analysis paragraph; treat editor_state as pre-existing" rules.
* **Lightweight Agent Conductor & Working State (Phase 30)** - `AgentRunner` keeps a compact program-owned `AgentWorkingState` (goal, taskType, confirmedState, lastToolResult, activeConstraints, nextStepHint, repeatedFailureCount). A heuristic classifier tags every run as `composition` / `edit` / `analysis` / `repair`; tool results are summarised into confirmed facts (e.g. *"Tempo set to 82 BPM; 8 tracks created; bars 1-16 inserted"*) without growing `_messages`. Before each request a synthetic high-priority `Current Agent State` developer-layer is injected request-locally so the model resumes from confirmed facts after rejections instead of re-deriving them. Bounded-failure stop after 2 consecutive incomplete writes preserves partial progress and surfaces an actionable explanation.
* **GPT-5.5 model-isolation policy (Phase 31)** - central `AgentToolPolicy` table gates every GPT-5.5 mitigation behind `isGpt55Model(model, provider)`, so non-GPT-5.5 runs are byte-identical to the previous behaviour. For `gpt-5.5*` composition/edit on OpenAI-native: schema-light tools (no `pitch_bend` branch in `insert_events` / `replace_events`), positive-only rejection guidance that never echoes the `pitch_bend` token back into context, per-request `parallel_tool_calls:false` + `reasoning.effort:low` overrides on the Responses API, and a bounded-failure stop after two consecutive incomplete writes. OpenRouter passthrough of `gpt-5.5` keeps the schema/prompt mitigations but skips the API-body fields. Pitch Bend remains fully supported for every other model.
* **MidiPilot UX polish** - chat bubbles render Markdown (`**bold**`, `*italic*`, lists, fenced code, links) for both the live reasoning stream and the final assistant bubble; agent step outcomes are colour-coded `OK → green` / `retrying → orange` / `failed → red` in the bottom status pill, with the dot-pulse + cycling fun-message animation kept alive while the agent loop is in flight; a Braille spinner replaces the underscore blink on the live thought label; the final assistant bubble now sits above the Agent Steps widget; the footer ⚙ menu's "AI Settings…" entry is renamed to **"MidiPilot Settings…"** to avoid implying an OpenAI-specific action.
* **Fixed `MidiTrack` copy ctor / `reloadState` losing `_assignedChannel` (TEST-001, legacy bug)** - the default ctor initialises `_assignedChannel = -1`, but the copy ctor (`src/midi/MidiTrack.cpp`) and `reloadState()` only mirrored `_number`, `_nameEvent`, `_file`, `_hidden`, `_muted`. Because every `setNumber()/setNameEvent()/setHidden()/setMuted()` snapshots the track via `copy()` for the protocol stack, every track-attribute change produced a snapshot whose `_assignedChannel` was uninitialised heap memory; a subsequent undo would then `reloadState()` from that snapshot and overwrite the live track's channel assignment with garbage, silently corrupting FFXIV-channel routing across the undo stack. Discovered by `tests/test_midi_track.cpp` (which observed `513` in one run). Fixed by adding `_assignedChannel = other._assignedChannel;` to both methods; regression-tested.

### Test Coverage

* `tests/test_streaming_fallback.cpp` - covers the per-session, mode-aware streaming fallback surface (`streamingDisabledForCurrentModel` / `streamingBlockedForSession` / `markStreamingUnsupportedForCurrentModel` / `clearStreamingBlocklist`) and the `retrying` signal used by the MidiPilot UI.
* `tests/test_model_favorites.cpp` - chat-model heuristic, QSettings round-trip, and `visibleModels()` filter behaviour with and without favourites set.
* `tests/test_prompt_profiles.cpp` - glob resolution, replace-vs-append flag, disabled profiles, persistence round-trip, built-in immutability and ordering between user custom / profile / default.
* `tests/test_agent_runner_state.cpp` - task classification, working-state updates from successful tool results, request-local state-layer injection (does not permanently grow `_messages`), failure-to-steering conversion.
* `tests/test_agent_tool_policy.cpp` - `isGpt55Model` matrix, schema-light branch gating, sanitised rejection guidance and Responses-API overrides for every covered `(provider, model)` pair.
* `tests/test_provider_matrix.cpp` - live-API smoke runner that exercises all four `AiClient` code paths (non-stream / stream × no tools / +tools) for OpenAI, OpenRouter and Gemini; each provider is **skipped** unless its `MIDIPILOT_TEST_<PROVIDER>_KEY` env var is set.

<details>
<summary>Full Changelog - Live Agent Streaming, Dynamic Models, Prompt Profiles, Agent Conductor & GPT-5.5 Isolation</summary>

### Bug Fixes (Legacy)

* **TEST-001 - `MidiTrack` copy constructor / `reloadState` did not propagate `_assignedChannel`** - the default ctor initialises `_assignedChannel = -1`, but the copy ctor (`src/midi/MidiTrack.cpp` lines 36-43) only mirrored `_number`, `_nameEvent`, `_file`, `_hidden`, `_muted`. The same omission was present in `reloadState()`. Because every `setNumber()/setNameEvent()/setHidden()/setMuted()` call snapshots the track via `copy()` for the protocol stack, every track-attribute change produced a snapshot whose `_assignedChannel` was uninitialised heap memory. A subsequent undo would then `reloadState()` from that snapshot and overwrite the live track's channel assignment with garbage - silent FFXIV-channel-routing corruption that survived since the field was added. Fix: add `_assignedChannel = other._assignedChannel;` to both methods. `tests/test_midi_track.cpp::copy_clonesNumberHiddenMutedAndFile` now actively asserts `clone->assignedChannel() == 7`, and `reloadState_fromMidiTrackEntry_restoresAllFields` was extended to mutate and restore `assignedChannel` as well.

### New Features

* **Phase 25 + 27 - Live agent-loop streaming everywhere** - `AiClient::sendStreamingMessages(messages, tools)` mirrors the existing `sendMessages` but with `stream:true`. The OpenAI-CC parser handles `choices[0].delta.tool_calls[*].function.{name,arguments}` deltas: per-call accumulators keyed by `tool_calls[i].index` collect `id` + `name` from the first chunk and append `arguments` JSON fragments from subsequent chunks. New signals `streamAssistantTextDelta`, `streamReasoningDelta`, `streamToolCallStarted`, `streamToolCallArgsDelta`, `streamToolCallArgsDone` flow through the agent loop; the reassembled assistant message is emitted via the existing `responseReceived` signal so `AgentRunner::onApiResponse` is unchanged. Per-provider routing:
  * **OpenAI Chat-Completions / OpenRouter** - OpenAI-CC SSE shape, full text + tool-args + (OpenRouter only) `delta.reasoning` deltas.
  * **OpenAI Responses-API** (Phase 27.8) - `sendStreamingMessagesResponses` + `onResponsesStreamDataAvailable` parses event-typed SSE (`response.output_text.delta`, `response.reasoning_summary_text.delta`, `response.function_call_arguments.delta`, `response.completed`) and reassembles a synthetic Chat-Completions payload so AgentRunner is unchanged. Used for `gpt-5*` reasoning models when tools are present; reasoning summaries stream live.
  * **Native Gemini** - `sendStreamingMessagesGemini` posts to `https://generativelanguage.googleapis.com/v1beta/models/<model>:streamGenerateContent?alt=sse&key=<KEY>` because Google's OpenAI-compat endpoint rejects `stream:true + tools` with HTTP 400. Helpers convert OpenAI-shape `messages[]` → Gemini `contents[]` + `systemInstruction` (with a `tool_call_id → name` lookup so Gemini receives function names, not opaque OpenAI ids) and OpenAI tools → `tools[0].functionDeclarations[]`. `generationConfig.thinkingConfig.includeThoughts:true` is enabled on Gemini 2.5+/3.x with `thinkingBudget` mapped from the existing `reasoning_effort` (low=2048, medium=8192, high=24576, off=0, default=auto). Thought parts (`parts[].thought == true`) emit `streamReasoningDelta`; whole `functionCall` parts get a synthetic call id (`gemini_<n>`) so AgentRunner reassembly stays uniform. Gemini 3.x's mandatory `part.thoughtSignature` is captured per `StreamToolCall::thoughtSignature` and written back onto the `functionCall` on the next request via the synthetic `_gemini_thought_signature` field.
  * **Universal reasoning extractor** - `AiClient::extractReasoningFromJson(QJsonObject)` walks every known shape (Responses-API reasoning items, Chat-Completions `reasoning_content` / `reasoning`, Gemini `parts[].thought`, Anthropic `content[].type == "thinking"`, plus generic `reasoning` / `thoughts` fallbacks), so the 💭 thought block UI lambda is provider-agnostic.
  * **Gemini schema sanitiser** - `sanitizeSchemaForGemini()` strips OpenAPI-3.0-incompatible fields (`additionalProperties`, `$schema`, `$id`, `$ref`, `definitions`, `strict`) and removes integer `enum`s, so MidiPilot's strict-mode tool schemas no longer trip Gemini's validator with HTTP 400.
  * Setting: `AI/streaming_mode` (default `"on"`) gates the path in `AgentRunner::sendNextRequest`; checkbox **Settings → AI → Live Streaming → "Stream agent responses live (text + tool-call arguments)"**.

* **Phase 27.7 + 31.1 - Per-session streaming fallback safety net (mode-aware)** - every streaming request arms a per-request retry context (`armStreamingRetryAgent` / `armStreamingRetrySimple`) before the POST. Each streaming finished-lambda inspects the outcome via `shouldFallbackToNonStreaming(httpStatus, netError, gotContent, gotToolCalls)` and, when true, `tryStreamingFallback(reason)` dispatches to the regular `sendRequest` / `sendMessages` path and emits the new `retrying(QString)` signal so the UI can show the reason. The offending entry is persisted via `markStreamingUnsupportedForCurrentModel(reason)` keyed by `(provider, model, mode)` - Simple Mode (`tools=0`) and Agent Mode (`tools=1`) are tracked separately so a streaming failure in one mode never disables streaming for the other. Public 2-arg helpers (`streamingBlockedForSession(provider, model)`, `clearStreamingBlockForSession`) keep their meaning by OR-ing both modes. Wired into all four streaming entry points (Chat-Completions agent + simple, Responses-API agent, Gemini native). Explicitly **not** retried: `QNetworkReply::OperationCanceledError` (user pressed Cancel) and Gemini semantic finish reasons `SAFETY`, `RECITATION`, `MAX_TOKENS`, `MALFORMED_FUNCTION_CALL`. UI: Settings model dropdown, MidiPilot footer dropdown and **Force Streaming for This Model** button show `⚠ <model> (Simple)` / `(Agent)` / `(Simple+Agent)` with matching tooltips and button labels.

* **Phase 26 - Dynamic provider model list with favourites & non-LLM filter** - drops hardcoded `_modelCombo->addItem(…)` from `AiSettingsWidget::populateModelsForProvider` and `MidiPilotWidget::populateFooterModels`. New components:
  * `src/ai/ModelListCache.{h,cpp}` - JSON cache file at `<AppDataLocation>/midipilot_models.json` (versioned schema, 7-day TTL, per-provider entries with `id`, `displayName`, `contextWindow`, `supportsTools`, `supportsReasoning`).
  * `src/ai/ModelListFetcher.{h,cpp}` - single-shot `QNetworkAccessManager` worker that hits the per-provider `/models` endpoint, normalises four response shapes (OpenAI `data[].id`, OpenRouter `data[].{id,name,context_length,architecture,supported_parameters}`, Gemini `models[].{name,inputTokenLimit,supportedGenerationMethods,displayName}`, Custom `data[].id`) into the cache schema, filters out embedding/audio/image/legacy/preview entries, and emits `finished(provider, array)` or `failed(provider, error)`.
  * `AiClient::contextWindowForModel` consults `ModelListCache::contextWindowFor()` first, falls back to the hardcoded prefix-match table only when the cache has no entry.
  * UI: 🔄 button next to the model combo in both `AiSettingsWidget` and the MidiPilot footer; settings dialog shows a small "Models updated 2 days ago" status line. Combos remain editable so the user can still type a not-yet-published model id.
  * **`ModelFavorites` + non-LLM filter** - every cached model runs through `isLikelyChatModel` to drop image/audio/embedding/tts entries; **Settings → AI → "Manage favourites…"** dialog persists per-provider favourites at `AI/favorites/<provider>` and shows favourites-only when any are pinned.

* **Phase 27.5 + 27.6 - Persistent per-turn metadata + scrollable history popup**
  * `MidiPilotHistory/<id>.json` now persists a `turns[]` array alongside `messages[]`. Each turn anchors to its assistant message via `assistantIndex` and stores `reasoning`, `steps[]` (`{step, tool, success, recoverable}`), `streamed`, `latencyMs`, `effort`, `provider`, `model`, `promptTokens`, `completionTokens`, `status`. `MidiPilotWidget::resetTurnState()` snapshots provider/model/effort + start time at user-send; `streamReasoningDelta` and `streamAssistantTextDelta` lambdas accumulate the reasoning text and flip `_turnStreamed`; `onAgentStepCompleted` appends a compact step record; `finalizeTurn()` is called from `onAgentFinished` / `onAgentError` / `onResponseReceived` and seals the record. `loadConversation()` re-indexes `turns[]` by `assistantIndex` and re-renders the saved 💭 thought block above and the `🔧 Steps: ✓ tool1, ✗ tool2` summary below each assistant bubble.
  * `showHistoryMenu` rewritten from `QMenu` to a frameless `QDialog` with `QLineEdit` search, `QScrollArea` body capped at ~500 px, conversations grouped by date bucket (Today / Yesterday / weekday / Month Year), per-row Load + Delete buttons. Live filter hides non-matching rows and collapses now-empty section headers.

* **Phase 28 - OpenRouter robustness & capability-aware error handling**
  * **28.1 Transient-upstream classifier** - `AgentRunner::classifyError` and `MidiPilotWidget::onErrorOccurred::isRetriable` treat `"provider returned error"`, `"provider_name"` and `HTTP 400 + openrouter` as `RetryKind::Network`, so the existing self-healing retry kicks in (3 attempts, exponential back-off). Reuses `AI/agent_max_retries` / `AI/simple_max_retries`.
  * **28.2 Capability-aware error surfacing (HTTP 404 - no tool support)** - `AiClient::errorIndicatesNoToolSupport(error)` heuristic catches the OpenRouter HTTP 404 *"No endpoints found that support tool use"* family plus generic *"does not support tools / function calling is not supported"* variants. `AgentRunner::onApiError` checks this **before** the retry classifier, calls `markToolsIncapableForCurrentModel(reason)` and surfaces *"Model does not support tool calling - pick a different model in Settings → AI, or switch to Simple mode for this request."* The flag is persisted at `AI/incapable_tools/<provider>:<model>` via `toolsIncapableForCurrentModel()` / `markToolsIncapableForCurrentModel()` / `clearToolsIncapableFlag()` (mirrors the streaming-blocklist API). `MidiPilotWidget::onSendMessage` (agent branch) consults the flag **before** spinning up the agent loop and posts a friendly system bubble instead of round-tripping. Per-`(provider,model)`, so picking a different model re-enables agent mode automatically.

* **Phase 29 - Per-Model System Prompt Profiles**
  * `src/ai/PromptProfileStore.{h,cpp}` + `src/ai/PromptProfile.h` - store keyed under `AI/prompt_profiles/<id>/{name, system, append_to_default, builtin, models[], enabled}` plus `AI/prompt_profiles/order`. `models[]` is an array of `<provider>:<modelId>` entries with `*` glob suffixes (e.g. `openai:gpt-5.5*`). Resolution in `resolvePromptForModel(provider, model, defaultPrompt, userCustom)`:
    1. enabled profile whose `models[]` glob matches → if `append_to_default`, return `defaultPrompt + "\n\n" + profile.system`; else return `profile.system`.
    2. no profile match → existing behaviour: user custom OR default.
  * `src/gui/PromptProfilesDialog.{h,cpp}` - list with checkbox enable, Add/Duplicate/Delete; right pane has name, append-to-default flag, monospace prompt editor with token count, and the Provider → Model `QTreeWidget` from `ModelFavoritesDialog` for binding. Built-ins show a lock icon and can only be duplicated. Reachable from **Settings → AI → "Prompt Profiles…"** and the MidiPilot ⚙ menu.
  * `MidiPilotWidget::buildSystemPrompt()` calls `_profileStore->resolvePromptForModel(...)` at the existing custom-vs-default decision point; sidebar status line shows *"Prompt: <name> (auto-bound)"* when a profile resolved.
  * **Built-in: GPT-5.5 Decisive** - `builtin=true`, bound to `openai:gpt-5.5*` and `openrouter:openai/gpt-5.5*`, `append_to_default=true`. Body adds: commit after one short analysis paragraph; treat `editor_state` events as pre-existing user data; do not re-derive `ticksPerQuarter` / `timeSignature` across turns; do not "redo" or "fix" successful tool calls unless the user explicitly says so.

* **Phase 30 - Lightweight Agent Conductor & Working State**
  * `AgentRunner::AgentWorkingState` - `{goal, taskType, confirmedState, lastToolResult, activeConstraints, nextStepHint, repeatedFailureCount}`, kept under ~1200 chars by coalescing older facts (e.g. *"Tracks created: Piano, Bass, Drums, Lead"*).
  * `classifyTask(userMessage, systemPrompt)` - heuristic classifier produces `composition` / `edit` / `analysis` / `repair`; result steers cadence and policy.
  * **Working-state updates from tool results** (`updateWorkingStateFromToolResult`) - `create_track` / `set_tempo` / `insert_events` / `replace_events` successes append confirmed facts; `query_events` / `get_editor_state` summarise counts (not payload); rejected writes set `lastToolResult` and a corrective `nextStepHint`; duplicate-write rejections increment `repeatedFailureCount`.
  * **Dynamic state-layer injection** - `messagesForNextRequest()` clones `_messages` and inserts one synthetic high-priority `Current Agent State` message immediately after the developer/system prompt; the layer is regenerated every turn from `AgentWorkingState`. `_messages` itself never grows from this - it stays the canonical protocol transcript.
  * **Composition cadence** - for `taskType == composition`, `nextStepHint` favours one substantial `insert_events` / `replace_events` per track or section over inspect-after-every-phrase loops.
  * **Bounded-failure stop** - if `repeatedFailureCount >= 2`, the loop halts with an actionable user-facing explanation; partial successful changes remain in the protocol stack.
  * Diagnostics: every turn logs `[AGENT-STATE] step=N task=... confirmed="..." last="..." next="..."`.

* **Phase 31 - GPT-5.5 model-isolation policy**
  * `src/ai/AgentToolPolicy.{h,cpp}` - central policy table; every GPT-5.5 mitigation is gated behind `isGpt55Model(model, provider)`, so non-GPT-5.5 runs are byte-identical to the previous behaviour.
  * For `gpt-5.5*` composition/edit on **OpenAI-native**:
    * **Schema-light tools** - `insert_events` / `replace_events` are emitted without the `pitch_bend` event branch in their JSON schemas, removing the placeholder anti-pattern from the model's available actions for this model only.
    * **Sanitised rejection guidance** - `AgentRunner::processToolCalls` rewrites failure guidance to positive-only language and never echoes the `pitch_bend` token back into context.
    * **Per-request API overrides** - `parallel_tool_calls:false` + `reasoning.effort:low` injected into the Responses-API body to cap reasoning explosions on long composition prompts.
    * **Bounded-failure stop** - same 2-incomplete-write threshold as Phase 30, with model-specific guidance.
  * **OpenRouter passthrough of `gpt-5.5`** keeps the schema/prompt mitigations but skips the API-body fields (Responses-API specific).
  * **Pitch Bend is unchanged for every other model** - no schema diff, no rejection logic, no behaviour change.

* **MidiPilot UX polish**
  * Chat bubbles render Markdown (`Qt::MarkdownText` on the final assistant bubble, the live streaming bubble and the reasoning 💭 stream label, including loaded conversations). User and system bubbles stay `Qt::PlainText`.
  * Bottom status pill colour-codes step outcomes - `OK → green`, `retrying → orange`, `failed → red` - and the dot-pulse + cycling fun-message animation stays alive while the agent loop is in flight regardless of colour. A successful step's green flash auto-reverts to `Thinking…` (orange) after 700 ms so the bar never appears to freeze on `Step N: OK`.
  * Braille spinner (`⠋⠙⠹⠸⠼⠴⠦⠧⠇⠏`, ~8 fps) on the live thought label, replacing the underscore blink.
  * `onAgentFinished` / `onAgentError` lift the Steps widget out of the dock so the order in chat becomes `[thoughts] → [final response] → [steps]`.
  * Footer ⚙ menu's "AI Settings…" entry renamed to **"MidiPilot Settings…"** (and three matching streaming-block tooltip strings) - the old label looked like an OpenAI-specific action.

### New Files

* `src/ai/ModelListCache.{h,cpp}`, `src/ai/ModelListFetcher.{h,cpp}`
* `src/ai/ModelFavorites.{h,cpp}`, `src/gui/ModelFavoritesDialog.{h,cpp}`
* `src/ai/PromptProfile.h`, `src/ai/PromptProfileStore.{h,cpp}`, `src/gui/PromptProfilesDialog.{h,cpp}`
* `src/ai/AgentToolPolicy.{h,cpp}`
* `tests/test_streaming_fallback.cpp`, `tests/test_model_favorites.cpp`, `tests/test_prompt_profiles.cpp`, `tests/test_agent_runner_state.cpp`, `tests/test_agent_tool_policy.cpp`, `tests/test_provider_matrix.cpp`

### Files Modified

* `src/midi/MidiTrack.cpp` - copy ctor and `reloadState()` now copy `_assignedChannel` (TEST-001)
* `tests/test_midi_track.cpp` - `copy_clonesNumberHiddenMutedAndFile` flipped from "document gap" to active assertion; `reloadState_fromMidiTrackEntry_restoresAllFields` extended to cover `assignedChannel`
* `src/ai/AiClient.{h,cpp}` - streaming entry points for Chat-Completions, Responses-API and native Gemini; SSE parsers; mode-aware streaming-blocklist API; tools-incapable flag API; `contextWindowForModel` cache lookup
* `src/ai/AgentRunner.{h,cpp}` - streaming path selection, working-state conductor, task classifier, request-local state-layer injection, capability-aware error handling
* `src/ai/ToolDefinitions.{h,cpp}` - per-policy schema-light branch for `insert_events` / `replace_events`
* `src/gui/AiSettingsWidget.{h,cpp}` - model combo + 🔄 refresh button + status label; "Live Streaming" checkbox; "Manage favourites…" + "Prompt Profiles…" buttons; mode-aware streaming-block status
* `src/gui/MidiPilotWidget.{h,cpp}` - footer model combo + 🔄 button; per-turn metadata; history dialog; capability-aware send guard; Markdown chat bubbles; status pill colour coding; spinner; rename to "MidiPilot Settings…"
* `Planning/03_bugs.md` - TEST-001 marked **FIXED**
* `Planning/02_ROADMAP.md` - Phases 26, 27, 28.1, 28.2, 29, 30, 31 marked **DONE**

### Notes

* Version bumped to **1.5.0** in `CMakeLists.txt`. TEST-002 (SysExEvent VLQ length prefix) remains open in `Planning/03_bugs.md` - reader and writer are paired non-spec-conformant, fix needs a tolerant loader plus spec-conformant writer plus real third-party SysEx fixtures and is therefore deferred.
* Phase 26 keeps the existing hardcoded model lists as a fallback so a fresh install or an offline user still sees a populated picker. Refresh is opt-in (user clicks 🔄); we explicitly do **not** auto-refresh on app launch to avoid a network call on every startup.
* Phase 28 sub-phases 28.3 (per-model capability cache from `/models`), 28.4 (provider-pinning UI), 28.5 (upstream attribution in chat) and 28.6 (long-timeout awareness for reasoning models) remain on the roadmap for a later release.

</details>

---

## [1.4.2] - 2026-04-21 - Bulk-Op Memory/Perf Fixes + Test Harness Expansion + Live Playback Panels

### Summary
* **Side panels stay live during playback by default (UX-PLAY-001)** - `MainWindow::play()` and `record()` previously hard-disabled the Tracks, Channels, Event and Protocol panels for the entire duration of playback / recording, blocking visibility toggling and event inspection mid-song. Now unlocked by default; legacy lock-during-playback behaviour can be restored via **Settings → System & Performance → Playback → "Lock side panels during playback"** (`playback/lock_panels`, default `false`).
* **Eye icons in the Matrix "Move to Track" / "Move to Channel" context-menu submenus (UX-CTX-001)** - right-clicking a note now shows a quick-glance visibility cue next to every entry in both submenus (`all_visible.png` for visible / unmuted, `all_invisible.png` for hidden), so you can see at a glance which tracks/channels are currently shown without having to scroll the side panels.
* **Track deletion no longer eats 40-50 GB of RAM on heavy/CC-dense tracks (PERF-DEL-001)** - `MidiFile::removeTrack` deep-cloned the full channel `QMultiMap` once per removed event; brass tracks with thousands of Breath-Controller CCs blew the open undo step into tens of GB.
* **`MidiFile::deleteMeasures` and `MidiFile::setMaxLengthMs` got the same treatment (PERF-DEL-002, PERF-DEL-003)** - same per-event-protocol explosion in the two sibling mass-delete paths.
* **FFXIV Channel Fixer Tier 2 dropped from ~5 minutes / ~64 GB to seconds / bounded RAM (PERF-FFXIV-001)** - five hot mutation sites in `FFXIVChannelFixer::fixChannels()` were each cloning the full track + channel state per call.
* **`NoteOnEvent::setVelocity(int, bool toProtocol = true)` overload (API-002)** - needed by the FFXIV bulk-op refactor so the velocity-normalisation pass can skip the per-event Protocol clone; default behaviour unchanged for existing callers.
* **C++ test harness grown from 3 executables / 41 sub-tests to 19 / 229 (PHASE-25.3)** - new coverage across `MidiTrack`, `MidiChannel`, `MidiFile`, `Protocol`, `ProtocolItem`, `Selection`, `EventTool`, `LyricManager`, `LyricBlock`, `MidiEvent`, channel events, `SysExEvent`, and `MmlConverter`. Full ctest run: `100% tests passed, 0 tests failed out of 19` in ~14 s.

<details>
<summary>Full Changelog - Bulk-Op Memory/Perf Fixes + Test Harness Expansion + Live Playback Panels</summary>

### New Features

* **Live side panels during playback (UX-PLAY-001)** - historical MidiEditor behaviour was to call `setEnabled(false)` on `_miscWidgetContainer`, `channelWidget`, `protocolWidget`, `_trackWidget` and `eventWidget()` for the duration of every play/record session, then re-enable them in `stop()`. The intent was to prevent the user from mutating state mid-playback, but in practice it also blocked harmless interactions like toggling channel/track visibility, inspecting an event in the Event tab, or scrolling the Protocol log while listening. The disables are now gated on `_settings->value("playback/lock_panels", false).toBool()`, defaulting to **off** - panels remain interactive throughout playback. A new **"Lock side panels during playback"** checkbox under **Settings → System & Performance → Playback** restores the legacy behaviour for users who relied on it. The `stop()` re-enable path is unchanged (it's a safe no-op when the panels were never disabled in the first place).
* **Eye icons on the Matrix context-menu "Move to…" submenus (UX-CTX-001)** - `MatrixWidget::contextMenuEvent()` now sets a per-entry icon on every action inside the **Move to Track** and **Move to Channel** submenus, mirroring the visibility/audibility state from `MidiTrack::hidden()` and `MidiChannel::visible()`: visible entries get `:/run_environment/graphics/tool/all_visible.png`, hidden entries get `all_invisible.png`. Saves a trip to the side panel when you're trying to remember which channels are currently muted before reassigning a note.

### Bug Fixes

* **Fixed track deletion ballooning RAM to 40-50 GB on CC-dense brass tracks (PERF-DEL-001)** - `MidiFile::removeTrack` (`src/midi/MidiFile.cpp`) iterated every event on every channel and called `channels[ch]->removeEvent(event)` with the default `toProtocol=true`. That path runs `MidiChannel::copy()`, which deep-clones the channel's full `QMultiMap<int, MidiEvent*>` into a fresh `ProtocolItem` - so a Trumpet track with thousands of "Breath Controller (MSB)" CC events produced thousands of full-channel clones piling up inside one open undo step. On the user's reference file peak RSS hit ~50 GB and the UI stalled for minutes. Replaced with the proven bulk-snapshot pattern: one `channel->copy()` per touched channel **before** the event-removal loop, `removeEvent(ev, false)` inside the loop, then one `channels[i]->protocol(snap, channels[i])` commit per channel after. Undo semantics are identical because `MidiChannel::reloadState()` swaps the `_events` pointer back wholesale - a single pre-mutation snapshot covers any number of fine-grained mutations. Peak RAM during a track delete now scales with channel count (~19), not event count.
* **Fixed `MidiFile::deleteMeasures` having the same per-event clone explosion (PERF-DEL-002)** - same root cause as PERF-DEL-001 in the "Delete Measures" path: each `channel(ch)->removeEvent(event)` defaulted to `toProtocol=true` and cloned the full channel map. Rewritten to snapshot only the channels that actually have events to delete (skipping the snapshot when `toRemove` is empty), pass `false` to `removeEvent`, and commit the snapshots at the end.
* **Fixed `MidiFile::setMaxLengthMs` truncating long files via per-event protocol calls (PERF-DEL-003)** - `setMaxLengthMs` is called when a SoundFont/audio export needs to clip the tail; on long files the trailing-event delete loop produced the same blow-up. Reworked to use a `QHash<int, ProtocolEntry*> channelSnapshots` keyed by channel: snapshot lazily on first deletion in a channel, mutate fast, commit at the end.
* **Fixed FFXIV Channel Fixer Tier 2 taking ~5 minutes and ~64 GB on 20-track guitar files (PERF-FFXIV-001)** - `FFXIVChannelFixer::fixChannels()` (`src/ai/FFXIVChannelFixer.cpp`) had five hot mutation sites all defaulting to `toProtocol=true`: `MidiChannel::removeEvent` in the CLEAN phase, `MidiChannel::insertEvent` for relocated CCs/PCs, `MidiEvent::moveToChannel` during MIGRATE, `NoteOnEvent::setVelocity` during the velocity-normalisation pass, and the per-event `setTrack` calls. On a heavy file each call deep-cloned the whole channel + track snapshot, producing tens of thousands of clones inside the single open undo action. Now snapshots every touched track + channel **once** before the CLEAN/MIGRATE phases (`QVector<ProtocolEntry*> trackSnapshots`, `QVector<ProtocolEntry*> channelSnapshots`), runs all mutations with `toProtocol=false`, and commits the snapshots via `entry->protocol(snap, current)` before the JSON result is built. User confirmed: same file that previously took ~5 minutes now completes in seconds with bounded RAM.
* **Added `NoteOnEvent::setVelocity(int v, bool toProtocol = true)` overload (API-002)** - the FFXIV bulk-op refactor needs to mutate velocity without firing the per-event protocol path. Header (`src/MidiEvent/NoteOnEvent.h`) declares the overload with `toProtocol` defaulted to `true`, body (`src/MidiEvent/NoteOnEvent.cpp`) takes the fast path `if (!toProtocol) { _velocity = v; return; }` before reaching the existing copy/protocol calls. All existing call sites compile unchanged.

### Test Harness (PHASE-25.3)

* **Sixteen new test executables** added under `tests/`, bringing ctest to 19 executables / 229 sub-tests (was 3 / 41 in v1.4.1):
  * `tests/test_midi_track.cpp` - `MidiTrack` ctor / copy ctor / accessors.
  * `tests/test_midi_channel.cpp` - `MidiChannel` event insertion, removal, `progAtTick`, `eventMap` invariants.
  * `tests/test_midi_file.cpp` - `MidiFile` open/save round-trip, `pasteTrack`, `removeTrack`, `deleteMeasures`, `msOfTick` boundary cases.
  * `tests/test_protocol.cpp` and `tests/test_protocol_item.cpp` - `Protocol` action lifecycle, `goTo` undo/redo navigation, `ProtocolItem` reverse-action correctness.
  * `tests/test_selection.cpp` - `Selection` singleton return-by-value invariant (since v1.3.2), `setSelection` no-op detection, signal emission.
  * `tests/test_event_tool.cpp` - `EventTool` selection helpers, paste path local-list construction.
  * `tests/test_lyric_manager.cpp` and `tests/test_lyric_block.cpp` - block insert/sort/split/merge, overlap clamping.
  * `tests/test_midi_event.cpp` - base-class accessors and meta-channel routing.
  * `tests/test_channel_events.cpp` - save round-trips for `ControlChangeEvent`, `PitchBendEvent`, `ProgChangeEvent`, `ChannelPressureEvent`, `KeyPressureEvent` (status-byte / channel-nibble correctness).
  * `tests/test_sysex_event.cpp` - F0/F7 framing and length encoding round-trip.
  * `tests/test_mml_converter.cpp` - MML scale/tempo/length/dot/octave/tie/sharp/flat/instrument/garbage/empty cases (14 sub-tests).

### Technical Notes - The Bulk-Snapshot Pattern

The four perf fixes in this release all apply the same proven pattern (already in use by `MidiChannel::insertNote()` and the upstream `MidiEditor_meow` reference):

1. **Snapshot once, before any mutation:** `ProtocolEntry *snap = obj->copy()` deep-clones the full state into a fresh `ProtocolItem`.
2. **Mutate fast:** every per-event call (`removeEvent`, `insertEvent`, `moveToChannel`, `setVelocity`) is invoked with `toProtocol = false`, skipping the per-call clone.
3. **Commit once at the end:** `obj->protocol(snap, obj)` records exactly one `ProtocolItem` per touched object.

Undo correctness is preserved because `MidiChannel::reloadState()` does a pointer-swap of `_events` - restoring one snapshot at the start fully covers any number of fine-grained mutations made between snapshot and commit. Undo becomes one coarse step instead of thousands of fine steps, which is also the better UX.

### Files Modified

* `CMakeLists.txt` - version `1.4.1` → `1.4.2`
* `src/gui/MainWindow.cpp` - `play()` and `record()` panel-disable blocks gated behind `playback/lock_panels` QSettings key, default off (UX-PLAY-001)
* `src/gui/PerformanceSettingsWidget.h` / `.cpp` - new "Playback" group with **"Lock side panels during playback"** checkbox; persisted under `playback/lock_panels`; reset to unchecked in `resetToDefaults()` (UX-PLAY-001)
* `src/gui/MatrixWidget.cpp` - `contextMenuEvent()` sets visibility eye icons on every entry of the **Move to Track** and **Move to Channel** submenus (UX-CTX-001)
* `manual/editor-and-components.html` - new "Context Menu" subsection documenting the visibility eye icons (UX-CTX-001)
* `manual/playback.html` - new "Live Side Panels During Playback" subsection documenting the new default and the opt-out toggle (UX-PLAY-001)
* `manual/index.html` / `manual/download.html` - version bump 1.4.1 → 1.4.2; What's New card updated
* `manual/changelog.html` - regenerated from `CHANGELOG.md` via `scripts/build_changelog.py`
* `src/MidiEvent/NoteOnEvent.h` / `.cpp` - new `setVelocity(int, bool toProtocol = true)` overload with fast-path skip (API-002)
* `src/ai/FFXIVChannelFixer.cpp` - bulk-snapshot pattern applied to all five hot mutation sites, plus required `#include "../protocol/ProtocolEntry.h"` and `<QVector>` (PERF-FFXIV-001)
* `src/midi/MidiFile.cpp` - `removeTrack` snapshots all 19 channels, mutates with `removeEvent(ev, false)`, commits per-channel (PERF-DEL-001); `deleteMeasures` lazy-snapshots only channels with deletions (PERF-DEL-002); `setMaxLengthMs` uses `QHash<int, ProtocolEntry*>` lazy-snapshot map (PERF-DEL-003)
* `tests/CMakeLists.txt` - registered 16 additional test executables with the Qt 6 DLL-PATH workaround
* `tests/test_midi_track.cpp` (new)
* `tests/test_midi_channel.cpp` (new)
* `tests/test_midi_file.cpp` (new)
* `tests/test_protocol.cpp` (new)
* `tests/test_protocol_item.cpp` (new)
* `tests/test_selection.cpp` (new)
* `tests/test_event_tool.cpp` (new)
* `tests/test_lyric_manager.cpp` (new)
* `tests/test_lyric_block.cpp` (new)
* `tests/test_midi_event.cpp` (new)
* `tests/test_channel_events.cpp` (new) - covers CC, PC, PitchBend, ChannelPressure, KeyPressure save round-trips
* `tests/test_sysex_event.cpp` (new)
* `tests/test_mml_converter.cpp` (new)
* `Planning/03_bugs.md` - PERF-DEL-001/002/003 and PERF-FFXIV-001 noted as fixed in 1.4.2
* `Planning/06_TEST_CASES.md` - coverage table updated 3 → 19 executables / 41 → 229 sub-tests

</details>

---

## [1.4.1] - 2026-04-19 - Manual Bugfix + SrtParser Tests

### Summary
* **Fixed stale "What's New" card on the manual landing page (DOC-002)** - the `index.html` What's New block was hardcoded HTML still showing v1.3.2 content even after the v1.4.0 release. The sister `changelog.html` is auto-generated from `CHANGELOG.md` by `scripts/build_changelog.py`, so it had the right content; the landing card was the only place still drifting. `manual/site.js` now fetches `changelog.html` once (a promise shared with the existing dynamic bugfix counter), pulls the first `.cl-version` block, and rewrites the card's heading, italic subtitle, and bullet list at runtime. The static markup in `index.html` was also refreshed to v1.4.0 content as a no-JS fallback, and a small `.whats-new-subtitle` rule was added to `site.css`.
* **`SrtParser` unit tests (PHASE-25.2)** - new `tests/test_srt_parser.cpp` with 14 cases covering the happy path (two-block CRLF SRT), `.` accepted in place of `,` per the regex, multi-line cue text joined with a single space, final entry without a trailing blank, malformed timing line dropped while parser recovers, UTF-8 BOM stripped from the first line, missing file → empty list, null `MidiFile*` → empty list, full export↔import round-trip, empty / null export rejection, and canonical `HH:MM:SS,mmm` formatting for 1h+ timecodes. ctest is now 3 executables / 41 sub-tests, all green.
* **`CHANGELOG_TEMPLATE.md` removed from the repo** - added to `.gitignore` and `git rm --cached`'d. The file stays on disk locally as a personal scratch template; it is no longer part of the published source tree.

### Files Modified

* `CMakeLists.txt` - version `1.4.0` → `1.4.1`
* `manual/site.js` - shared `changelogDocReady` promise; new `populateWhatsNew()` rewrites the landing card from `changelog.html`
* `manual/index.html` - version bump (4 places); What's New static fallback refreshed to v1.4.0 content with new `.whats-new-subtitle`
* `manual/site.css` - `.whats-new-subtitle` rule (italic, muted, tight top margin)
* `manual/changelog.html` - regenerated from `CHANGELOG.md` via `scripts/build_changelog.py`
* `tests/test_srt_parser.cpp` (new) - 14 unit tests for `SrtParser`
* `tests/CMakeLists.txt` - register `test_srt_parser` with the Windows DLL-PATH workaround
* `Planning/06_TEST_CASES.md` - `SrtParser` row ⬜ → ✅; coverage table 2 → 3 executables / 24 → 41 sub-tests
* `.gitignore` - ignore `CHANGELOG_TEMPLATE.md`

---

## [1.4.0] - 2026-04-19 - MusicXML & MuseScore Import + C++ Test Harness

### Summary
* **MusicXML import** - open `.musicxml`, `.xml`, and compressed `.mxl` scores from Finale, Sibelius, MuseScore, Dorico, and any notation tool that exports MusicXML; parts, voices, chords, rests, tuplets, dotted notes, time/key signatures, tempo, and instrument program changes are converted to MIDI on the fly (PHASE-24.1)
* **MuseScore import** - open `.mscz` (zipped) and `.mscx` (plain XML) files from MuseScore 3/4 directly, with the same coverage as MusicXML plus grace notes (PHASE-24.2)
* **Shared SMF writer** - extracted `XmlScoreToMidi` so MusicXML and MuseScore importers emit Standard MIDI File bytes through a single, unit-tested code path instead of duplicating delta-time and meta-event logic in two places (PHASE-24.3)
* **Format-aware error dialogs** - failed file opens now report the actual format ("MusicXML import failed", "MuseScore .mscz import failed") instead of a generic "load failed", making it obvious whether the user picked the wrong file or a real parser error occurred (UX-OPEN-001)
* **First C++ unit test harness** - opt-in Qt Test executables under `tests/` (`-DBUILD_TESTING=ON`), runnable via `build_tests.bat`. Initial coverage: `XmlScoreToMidi` (6 cases) and `ChordDetector` (18 cases). See `Planning/06_TEST_CASES.md` for the test roadmap (PHASE-25.1)
* **Manual reorganization** - Guitar Pro Import page replaced by a unified **Supported Files** page covering MIDI, Guitar Pro, MusicXML, and MuseScore in one place; old URL redirects automatically (DOC-001)
* **`CHANGELOG_TEMPLATE.md`** - new top-level template documenting the canonical changelog entry format (Summary + `<details>` + Bug Fixes + Files Modified) so future entries stay consistent

<details>
<summary>Full Changelog - MusicXML & MuseScore Import + Test Harness</summary>

### New Features

* **MusicXML / MXL importer (PHASE-24.1)** - `src/converter/MusicXml/MusicXmlImporter.{h,cpp}` is a full XML → MIDI converter for the standard interchange format used by Finale, Sibelius, MuseScore, Dorico, and most notation software. Single-file `.musicxml` / `.xml` files are parsed directly via `QXmlStreamReader`; `.mxl` containers are auto-detected via the ZIP signature, unpacked through `QuaZip`, and the embedded `META-INF/container.xml` is read to locate the rootfile. The parser walks each `<part>`'s measures, tracking the running divisions value, time/key signature changes, tempo metas (`<sound tempo="…">` and `<direction>` BPM hints), and per-voice cursors so chords and grace notes accumulate at the correct tick. Output goes through the shared `XmlScoreToMidi` writer, producing one MIDI track per part with correct delta times. Sample files committed under the workspace root (`BeetAnGeSample.musicxml`, `MozartTrio.musicxml`, `il-vento-doro-giornos-theme.mxl`).
* **MuseScore `.mscz` / `.mscx` importer (PHASE-24.2)** - `src/converter/MusicXml/MsczImporter.{h,cpp}` is a native parser for MuseScore's own format. `.mscx` plain XML is read directly; `.mscz` containers are unzipped (the embedded `.mscx` is found by extension scan, since the inner filename varies). The parser handles MuseScore's part / staff / voice hierarchy, durationType strings (`whole`, `half`, …, `64th`), dotted notes via `<dots>`, tuplets via `<actualNotes>`/`<normalNotes>`, chord groupings via the `<Chord>` wrapper, instrument program changes via `<Channel><program value="…"/></Channel>`, and grace notes via the `<grace…>` element family. Tempo, time signature, and key signature metas land on the correct meta channels. Same `XmlScoreToMidi` back-end as the MusicXML path.
* **Shared SMF writer (PHASE-24.3)** - `src/converter/MusicXml/XmlScoreToMidi.{h,cpp}` is the single back-end used by both importers. Takes a `XmlScore` model (parts → events with absolute ticks and channels) and emits a complete Standard MIDI File: header chunk (format 1, division = 480 PPQ), one track per part, default tempo (500000 µs / quarter = 120 BPM) and time signature (4/4) inserted on track 0 when the score has none, correct VLQ delta times between events, and an explicit end-of-track meta on every track. Avoiding two parallel SMF emitters means parser bugs only have to be fixed in one place; it is also the first piece of the import pipeline with real unit tests.
* **Format-aware error dialogs (UX-OPEN-001)** - `MainWindow::openFile()` previously delegated to a generic "load failed" message regardless of which importer rejected the file. Now the open path inspects the file extension and produces "MusicXML import failed: <reason>", "MuseScore .mscz import failed: <reason>", or "Guitar Pro import failed: <reason>" so users immediately know whether the file was malformed or whether they accidentally pointed the importer at the wrong format.
* **Unified `manual/supported-files.html` (DOC-001)** - single reference page documenting every input format MidiEditor AI can open: MIDI (`.mid` / `.midi`), Guitar Pro (`.gp` / `.gp3` / `.gp4` / `.gp5` / `.gpx` / `.gtp`), MusicXML (`.musicxml` / `.xml` / `.mxl`), and MuseScore (`.mscz` / `.mscx`). Replaces the old Guitar-Pro-only page; `manual/guitar-pro.html` is now a meta-refresh redirect to `supported-files.html#guitar-pro` so existing bookmarks and external links still resolve.

### Test Harness (PHASE-25.1)

* **`tests/CMakeLists.txt`** - registers Qt Test executables behind a top-level `BUILD_TESTING` option (default OFF, opt-in via `-DBUILD_TESTING=ON`). Applies the Windows DLL-path workaround (`add_test … set_tests_properties(... PROPERTIES ENVIRONMENT "PATH=…")`) required for `ctest` to find Qt 6 at runtime; without it every test executable would fail to launch with `qt6Core.dll` not found.
* **`tests/test_xml_score_to_midi.cpp`** - six cases covering the SMF writer's invariants: `MThd` header bytes, expected track count for a multi-part score, NoteOn ordering when two events share a tick, presence of a default tempo meta on track 0 when none was supplied, presence of a default 4/4 time-sig meta, and the explicit end-of-track marker on every track.
* **`tests/test_chord_detector.cpp`** - eighteen cases covering pitch-class naming, major/minor triads, dominant/major/minor sevenths, suspended chords, all three triadic inversions, and the unknown-pattern fallback. Authored by the new `test-author` agent.
* **`build_tests.bat`** - convenience script that reconfigures with `-DBUILD_TESTING=ON`, builds all test targets, and runs `ctest --output-on-failure`. Useful both locally and from CI.
* **`tests/data/`** - local-only fixture directory (gitignored). Tests that need real-world files read the `MIDIEDITOR_FIXTURES` env var and `QSKIP` when the file is missing, so the suite stays green for contributors who do not have the proprietary tab files. Policy documented in `tests/data/README.md`.
* **`Planning/06_TEST_CASES.md`** - living test roadmap (gitignored under `Planning/`). Module inventory with per-module status, prioritized backlog, and conventions. Maintained by the `test-author` agent on every test addition.

### Documentation

* **`manual/supported-files.html` (new)** - comprehensive file-format reference with anchor sections `#midi`, `#guitar-pro`, `#musicxml`, `#musescore`, `#workflow-ffxiv`, `#general-tips`. Documents what each format supports, known limitations (e.g. MusicXML lyrics not yet imported, MuseScore tempo text without BPM hint not parsed), and which converter is invoked for which extension.
* **`manual/guitar-pro.html`** - replaced with a minimal meta-refresh redirect stub pointing at `supported-files.html#guitar-pro`, preserving deep links from prior releases.
* **Sidebar / dropdown / sitemap link migration** - every manual page's nav, footer, and the global `navigation.js` doc-subnav now point to the new Supported Files page instead of Guitar Pro Import. `sitemap.xml` URL updated. Landing-page feature card relabelled "Score & Tab Import" with the new copy.
* **Manual version display bumped to v1.4.0** - `index.html` (schema.org `softwareVersion`, hero badge, two download CTAs), `download.html` (current-release banner, download buttons, ZIP filename, GitHub release link), and `docs-index.html` (manual hero badge).
* **Docs landing chat-demo widget synced with marketing landing** - `docs-index.html`'s decorative MidiPilot chat widget now uses the same markup as `index.html`'s newer version (token display, three-mode select, status bar, model tags) instead of the older single-mode layout.
* **`CHANGELOG_TEMPLATE.md` (new, top-level)** - canonical template for future changelog entries. Documents the Summary + `<details>` + Bug Fixes + Files Modified pattern with rules and reference entries (`[1.3.2.2]`, `[1.3.2]`, `[1.2.1]`).

### Files Modified

* `CMakeLists.txt` - version `1.3.2.2` → `1.4.0`; opt-in `BUILD_TESTING` option + `add_subdirectory(tests)`; new `MusicXml/` source files added to the editor target
* `README.md` - version bump; Features table now lists MusicXML and MuseScore alongside Guitar Pro
* `src/gui/MainWindow.cpp` - file-open filter extended to include `*.musicxml *.xml *.mxl *.mscz *.mscx`; `openFile()` rewrite with format-aware error dialogs (UX-OPEN-001)
* `src/converter/MusicXml/MusicXmlImporter.{h,cpp}` - new MusicXML / MXL parser (PHASE-24.1)
* `src/converter/MusicXml/MsczImporter.{h,cpp}` - new MuseScore .mscz / .mscx parser (PHASE-24.2)
* `src/converter/MusicXml/XmlScoreToMidi.{h,cpp}` - new shared SMF writer (PHASE-24.3)
* `src/converter/MusicXml/MusicXmlModels.h` - shared score data model (parts, voices, events, metas)
* `tests/CMakeLists.txt` - new test harness configuration with Qt 6 DLL-path workaround
* `tests/test_xml_score_to_midi.cpp` - 6 unit tests for the shared SMF writer
* `tests/test_chord_detector.cpp` - 18 unit tests for `ChordDetector`
* `tests/data/README.md`, `tests/data/.gitkeep` - fixture directory policy + placeholder
* `build_tests.bat` (new) - reconfigure + build + ctest convenience script
* `.gitignore` - ignore `tests/data/*` real fixtures, keep `README.md` + `.gitkeep`
* `manual/supported-files.html` (new) - unified import-format reference
* `manual/guitar-pro.html` - replaced with meta-refresh redirect stub
* `manual/index.html` - version bump (4 places); Score & Tab Import feature card
* `manual/download.html` - version bump (4 places); Score & Tab features item; meta description
* `manual/docs-index.html` - manual hero badge → v1.4.0; Supported Files section card; chat-demo widget synced with `index.html`
* `manual/editor-and-components.html` - File → Open description updated for new formats
* `manual/navigation.js` - doc-subnav entry: Guitar Pro → Supported Files
* `manual/sitemap.xml` - `guitar-pro.html` → `supported-files.html`
* 6 other manual pages - sidebar/footer link migration to Supported Files
* `CHANGELOG_TEMPLATE.md` (new, top-level) - canonical entry template

</details>

---

## [1.3.2.2] - 2026-04-17 - Hotfix: Paste Selection + v1.3.1 Audit Fallout

### Summary
* **Paste (Ctrl+V) now re-selects the pasted notes** - another fallout of the v1.3.2 selection overhaul; pasted notes appeared but were not highlighted, making them hard to move (PASTE-001)
* **AI no longer misreads minor keys as their parallel major** - v1.3.1's AI-008 scanned the wrong channel for `KeySignatureEvent`s; every minor-key file was silently reported to the AI as the parallel major (AI-008-FIX)
* **Lyric Visualizer no longer freezes when a position update arrives without a preceding `playerStarted`** - defensive timer restart in `onPlaybackPositionChanged()` (P3-008-RESIDUAL)
* **Clipboard deserialize UAF eliminated** - added `NoteOnEvent` destructor that symmetrically removes itself from the static `OffEvent::onEvents` map; a corrupt clipboard payload no longer leaves a dangling pointer for the next file load to dereference (V131-P2-03)
* **Agent `setup_channel_pattern` tool no longer leaks events** - the AI-tool entry point now wraps the FFXIV fixer in `startNewAction/endAction` so the CLEAN-phase `removeEvent` calls actually record into Protocol instead of silently discarding the undo items (V131-P2-04)
* **Lyric Visualizer first phrase after file change now fades in** - `setFile()` was resetting `_fadeIn` to `1.0f` (fully visible), skipping the fade-in for the seek+play case; now starts at `0.0f` (V131-P2-06)
* **FFXIV Tier 3 now renames switching tracks by their first note's channel** - v1.3.0's Bug #4 fix was too rigorous: it skipped renames entirely for tracks with notes on >1 guitar channel. But if the user moves a track's opening notes onto a different guitar channel (e.g. Clean track now starts with Overdriven), the rename should follow. Fixed to use the chronologically earliest NoteOn's channel for the rename decision, which works correctly for both single-channel and switching tracks (FFXIV-RENAME-001)
* **Second-pass v1.3.1 audit** via bug-hunter subagent (Claude Opus 4.7) against the `MidiEditor_meow` upstream - full report in `Planning/03_bugs.md` → "v1.3.1 Audit - Second Pass"

<details>
<summary>Full Changelog - Paste Selection + v1.3.1 Audit Fallout</summary>

### Bug Fixes

* **Fixed Paste (Ctrl+V) not selecting the pasted notes (PASTE-001)** - Another fallout from the v1.3.2 selection overhaul: `EventTool::pasteAction()` and `pasteFromSharedClipboard()` called `selectEvent(event, false, true, /*setSelection=*/false)` in a loop, then `Selection::setSelection(Selection::selectedEvents())` at the end. This pattern worked before v1.3.2 because `selectedEvents()` returned by reference, so `selectEvent(..., setSelection=false)` accumulated the selection by mutating the internal list directly. After v1.3.2 made `selectedEvents()` return by value (SEL-001 proper fix), each `selectEvent` call built a throwaway local copy, and the final `setSelection(selectedEvents())` just read the still-empty selection and set it back. Pasted notes were inserted correctly (visible in Protocol panel as "Paste N events") but were not selected/highlighted, making them hard to move - especially when pasted on top of the originals. Rewrote both paste paths to build a local `pastedSelection` list while inserting events and call `Selection::setSelection()` once with the complete list (same pattern as the v1.3.2 SelectTool box-selection fix). Respects channel visibility, track hidden flag, and skips OffEvents. **Regression since v1.3.1.**
* **Fixed AI context reporting every minor key as its parallel major (AI-008-FIX)** - v1.3.1's AI-008 "optimization" moved `captureKeySignature()` from scanning all 19 channels to scanning channel **18** - but `KeySignatureEvent`s actually live on channel **16** (the meta-event channel for KeySig, Text, Lyrics, Marker). Channel 18 holds `TimeSignatureEvent`s. The `dynamic_cast<KeySignatureEvent*>` on a ch18 iterator never matched any event, so `isMinor` was always `false`. Every minor-key file was silently reported to the AI as its relative major (e.g. A minor as C major, E minor as G major), causing wrong scale/chord suggestions and drum fills that clashed with the actual tonality. Verified against `MidiEvent::loadMidiEvent()` (meta events default to ch16) and `MidiFile::tonalityAt()` (reads `channels[16]`). One-line fix: channel `18` → `16`. **Silent regression since v1.3.1.**
* **Fixed Lyric Visualizer staying animation-dead after idle timer stop (P3-008-RESIDUAL)** - v1.3.1's P3-008 stops the Visualizer's 30 fps refresh timer when not playing and fully faded in. v1.3.2 patched the main `playerStarted` signal path on Windows where `PlayerThread` is recreated per `play()`, but `onPlaybackPositionChanged()` did not itself restart the timer. Any code path delivering a position update without a preceding `playerStarted` (AI tool play toggles, scrubbing, future signal-order changes) would leave the widget frozen until the next `showEvent`. Added a defensive `if (!_timer.isActive()) _timer.start(REFRESH_MS)` in the slot.
* **Fixed dangling `NoteOnEvent*` in static `OffEvent::onEvents` map (V131-P2-03)** - `NoteOnEvent::NoteOnEvent()` registers `this` in the process-wide static `OffEvent::onEvents` map so the next matching `OffEvent` can find it. There was no symmetric removal in the destructor, so any `delete event` path that freed a `NoteOnEvent` before an `OffEvent` consumed it (corrupted `SharedClipboard` payload, truncated file load, cancelled parse) left a dangling pointer in the map. The next `OffEvent` constructor on the same line would iterate `onEvents->values(line())`, dereference the freed pointer via `->channel()`, and either crash or produce a silent use-after-free. Added `NoteOnEvent::~NoteOnEvent()` that calls `OffEvent::onEvents->remove(line(), this)` (a no-op when `this` isn't in the map, safe for copies). Adjacent to v1.3.1's CLIP-001 dead-catch removal - not caused by it, but surfaced by the audit that cleared CLIP-001 as safe.
* **Fixed Agent `setup_channel_pattern` tool leaking events and discarding undo steps (V131-P2-04)** - `ToolDefinitions::execSetupChannelPattern()` called `FFXIVChannelFixer::fixChannels()` directly without an active Protocol action. The fixer's CLEAN phase uses `MidiChannel::removeEvent(ev, true)`, which routes through `Protocol::enterUndoStep()` - but that method silently `delete`s the undo item when `_currentStep == nullptr`. Every removed program change / CC / pitch bend became an unrecorded leak, and the operation was un-undoable. The interactive `MainWindow` path already wraps in `startNewAction/endAction`, but the AI-tool entry point did not. Wrapped `execSetupChannelPattern` in the same.
* **Fixed Lyric Visualizer skipping fade-in on seek+play after file change (V131-P2-06)** - `LyricVisualizerWidget::setFile()` reset `_fadeIn` to `1.0f` (fully visible), so when playback began inside an existing block (seek+play) the first phrase appeared without fading in. Changed to `0.0f`.
* **Fixed FFXIV Tier 3 not renaming switching tracks based on their first note's channel (FFXIV-RENAME-001)** - v1.3.0's Bug #4 fix added an `if (chsWithNotes.size() != 1) continue;` gate, skipping the rename for any track whose notes spanned multiple guitar channels. This broke the legitimate use case where a user manually moves a track's opening notes to a different variant (e.g. takes an "ElectricGuitarClean" track and moves the first phrase onto the Overdriven channel so the track *starts* with Overdriven) - the fixer was supposed to then rename it to "ElectricGuitarOverdriven". Replaced the "skip if multi-channel" gate with an explicit chronologically-earliest NoteOn lookup: iterate all guitar channels, take the first NoteOn per channel (already the earliest on that channel thanks to the sorted event map), then pick the channel whose first note has the smallest tick. That channel's variant determines the new name. Works correctly for single-channel tracks (identical to old behaviour) and for switching tracks (renames to whichever variant they start on). Updates `Planning/05_FFXIV_Channel_Fix.md` Bug #4 section to reflect the revised rule.

### v1.3.1 Audit - Second Pass

Re-audited all 14 v1.3.1 fix IDs against the `MidiEditor_meow` upstream reference using the `bug-hunter` subagent on Claude Opus 4.7. First pass (Sonnet) had incorrectly cleared AI-008 as safe; second pass caught it by cross-checking `MidiEvent.cpp`, `MidiFile::tonalityAt`, and the actual ch16 vs ch18 semantics. Twelve v1.3.1 fixes (AI-001, AI-002, AI-004, AI-005, AI-006, AI-009, AI-010, AI-011, CLIP-001, FLUID-002, P2-007, P3-007, P3-011) verified correct on re-inspection with line-level evidence. Two additional pre-existing medium-risk issues flagged for future work: `NoteOnEvent` destructor doesn't remove from static `OffEvent::onEvents` map (dangling pointer risk on clipboard deserialize failure), and `MidiChannel::removeEvent(..., true)` can leak `ProtocolItem`s when called outside an active protocol action. Full report appended to `Planning/03_bugs.md`.

### Files Modified
* `src/tool/EventTool.cpp` - PASTE-001 rewrite of both paste paths with local selection list
* `src/ai/EditorContext.cpp` - AI-008-FIX channel `18` → `16` in `captureKeySignature()`
* `src/gui/LyricVisualizerWidget.cpp` - P3-008-RESIDUAL defensive timer restart + V131-P2-06 `_fadeIn = 0.0f` in `setFile()`
* `src/MidiEvent/NoteOnEvent.h`/`.cpp` - V131-P2-03 new destructor removes `this` from static `OffEvent::onEvents` map
* `src/ai/ToolDefinitions.cpp` - V131-P2-04 `execSetupChannelPattern` wrapped in `startNewAction/endAction`
* `src/ai/FFXIVChannelFixer.cpp` - FFXIV-RENAME-001 Tier 3 rename now uses chronologically-earliest NoteOn's channel
* `Planning/03_bugs.md` - second-pass audit report appended
* `Planning/05_FFXIV_Channel_Fix.md` - Bug #4 section revised

</details>

---

## [1.3.2.1] - 2026-04-16 - Hotfix: Ctrl+Drag Deselection & CI Workflow

* **Fixed Ctrl+drag box deselection not working** - The v1.3.2 selection system rewrite (`SelectTool::release()`) built a local event list but only had code to *add* events - there was no code path to *remove* already-selected events when Ctrl was held. Ctrl+drag box selection over selected notes did nothing instead of deselecting them. Added `ctrlHeld` check: when Ctrl is held, events inside the selection box are removed from the current selection instead of added. Applied to box selection, single selection, and left/right selection tools. **Regression since v1.3.1.**
* **Added GitHub Actions CI/Release workflow** - New `.github/workflows/ci.yml` automates the full build-and-release pipeline. Triggers on push to `main`, `v*` tag push, or manual dispatch with optional release tag. Build job: checks out repo, installs Qt 6.5 (cached), sets up MSVC x64, downloads FluidSynth 2.5.2, configures and builds via CMake/NMake, deploys Qt with `windeployqt`, uploads build artifact (14-day retention for CI, 90-day for releases). Release job: downloads artifact, creates versioned ZIP, extracts release notes from CHANGELOG.md (falls back to git log), publishes GitHub Release with the ZIP attached. Includes build summary with duration, commit, and toolchain info.
* **Files modified:** `SelectTool.cpp`, `.github/workflows/ci.yml`

---

## [1.3.2] - 2026-04-15 - MCP Server, Documentation System & Prompt Architecture v3

### Summary
* **MCP Server** - Built-in Model Context Protocol server exposing all MidiEditor AI tools (15 tools) with security, rate limiting, and client identification
* **MCP toolbar toggle** - Clickable MCP Server button in the toolbar (green when running, gray when stopped); toggleable in Customize Toolbar; synced with the Settings checkbox
* **Centralized Navigation System** - Single-source-of-truth for all doc pages (navigation.js); automatic active page highlighting and easy maintenance
* **Global Audio Player System** - Reusable audio player component (audio.css) with browser controls and download links
* **Enhanced Manual** - Lightbox on all images/videos, audio demos with players, improved MCP documentation, showcase integration
* **Prompt Architecture v3** - FFXIV simplification, token budgeting, conditional sections, retry logic, truncation recovery
* **Selection system overhaul** - Fixed empty Event tab on note click, broken box selection, and broken deselect; reverted flawed SEL-001 early-return and O(n) comparison from v1.3.1/v1.3.1.2; `selectedEvents()` now returns by value to prevent internal list mutation
* **Fixed Lyric Visualizer not displaying during playback** - v1.3.1 P3-008 timer idle stop exposed a latent bug: on Windows, `PlayerThread` is destroyed and recreated on each `play()`, breaking the `playerStarted`/`playerStopped` signal connections established at toolbar creation time; now reconnects all three signals in `play()` and `record()`
* **Fixed MCP toolbar button showing as text placeholder** - `_mcpServer` was created after `setupActions()`, so the toolbar widget check (`if _mcpServer`) always failed during construction; moved server creation before toolbar build
* **Fixed Lyric Timeline not showing after LRC import** - `importLyricsLrc()` was missing `_lyricArea->setVisible(true)` that both SRT and plain text import had; the timeline stayed hidden while the Visualizer displayed lyrics correctly

<details>
<summary>Full Changelog - MCP Server + Documentation System + Prompt v3</summary>

### MCP Server (Phase 23.5)
* **Built-in MCP server** - Exposes all MidiEditor AI tools via the Model Context Protocol (2025-03-26), allowing Claude Desktop, VS Code Copilot, Cursor, and other MCP clients to edit MIDI files directly
* **Streamable HTTP transport** - Single `/mcp` endpoint on localhost (default port 9420) with JSON-RPC 2.0
* **MCP Resources** - Three read-only resources: `midi://state`, `midi://tracks`, `midi://config`
* **Security** - Localhost-only binding, Origin header validation, optional Bearer token auth, rate limiting (100 calls/min), session management with 1-hour expiry
* **Settings UI** - Enable/disable, port, auth token generation, and "Copy MCP Config" button for easy client setup
* **MCP toolbar toggle** - New `McpToggleWidget` adds a clickable MCP Server button to the toolbar; shows `mcp_on.png` (green) when the server is running, `mcp_off.png` when stopped; click to start/stop without opening Settings; selectable and repositionable in Customize Toolbar dialog; checkbox in Settings stays synced bidirectionally
* **Client identification in Protocol panel** - MCP actions show the client name and model (e.g. "MidiPilotMCP (VS Code Copilot Claude Opus 4.6): Agent insert events") - parsed from `clientInfo` sent during MCP `initialize`
* **MCP Documentation** - Setup guide for Claude Desktop, VS Code, Cursor, and Windsurf in the built-in manual; removed unnecessary restart requirement (server starts immediately when toggled)
* **MCP Demo** - Metal remix of Mozart's Eine kleine Nachtmusik (20 measures with guitar solo) composed via MCP protocol; includes MIDI file, WAV audio with embedded player, and screenshots in both manual and showcase

### Documentation System
* **Centralized Navigation (navigation.js)** - Single file controls all 17 doc pages; auto-injects doc-subnav on every page with automatic active link highlighting; new pages inherit full nav by including 2 scripts
* **Global Audio Player System (audio.css)** - Reusable `.audio-box` component with native browser player, download links, and dark theme; added to all 20 pages
* **Lightbox on All Pages** - Images and videos click-to-enlarge; automatically excludes tiny icons and video fallbacks; no special markup required
* **Showcase Enhancement** - Added MCP demo (webp) as slide 11 in the carousel; now 11 slides showing all major features

### Prompt Architecture v3 (Phase 23.x)
* **FFXIV prompt simplification** - Streamlined FFXIV context for lower token usage
* **Enhanced tool result summaries** - Improved tool output formatting for AI readability
* **Token budgeting** - Smart history truncation when approaching context window limits
* **Conditional prompt sections** - Only include drum/guitar sections when relevant to the file
* **GM program_change reminder** - Strengthened create_track and insert_events tool descriptions
* **Retry logic** - Automatic retry on 429/5xx errors with exponential backoff
* **Truncation auto-recovery** - Detects and retries when API response is truncated
* **Effort-based prompt selection** - Low/medium/high effort selects compact/standard/detailed prompts

### Selection System Overhaul (3 compounding bugs)
The v1.3.1 SEL-001 fix (early-return when selection unchanged) and v1.3.1.2 hotfix (O(n) comparison threshold) were both reverted because they masked a deeper architectural issue: `selectedEvents()` returned a reference to the internal `_selectedEvents` list, allowing callers to mutate it directly. This caused the early-return comparison to always see identical lists (the parameter was already the same object), so `setSelection()` never reached `_eventWidget->setEvents()`.

* **Fixed empty Event tab when clicking a note** - `selectedEvents()` now returns by value instead of by reference. Code that previously accumulated events through the reference (EventTool, SelectTool) now builds a local list and calls `setSelection()` once. The SEL-001 early-return optimization has been removed entirely.
* **Fixed box selection not selecting any events** - `SelectTool::release()` called `selectEvent(event, false, false, false)` with `setSelection=false`, relying on reference mutation to accumulate events. With return-by-value, each call modified a throwaway copy. Rewritten to build a local `QList<MidiEvent*>` and call `setSelection()` once with the complete list.
* **Fixed deselect not updating Event tab** - `EventTool::deselectEvent()` removed an event from the local copy but never called `setSelection()` to propagate the change. Added `setSelection(selected)` after removal.
* **Fixed Protocol::endAction() not emitting signals** - `endAction()` only emitted `actionFinished()` and `protocolChanged()` when protocol items were recorded. Since selection changes don't record protocol items, the signals never fired and `EventWidget::reload()` was never triggered. Now always emits signals and marks file unsaved.
* **Reverted v1.3.1.2 O(n) comparison** - The <200 event threshold comparison in `setSelection()` is no longer needed since the early-return was removed entirely.
* **Files modified:** `Selection.h`, `Selection.cpp`, `EventTool.cpp`, `SelectTool.cpp`, `EditorContext.cpp`, `MainWindow.cpp`, `Protocol.cpp`

### Bug Fixes
* **Fixed Lyric Visualizer not displaying during playback** - The v1.3.1 P3-008 fix (timer stops when idle) exposed a latent bug: on Windows, `MidiPlayer::play()` deletes and recreates the `PlayerThread` object, breaking the `playerStarted`/`playerStopped` signal connections established at toolbar creation time. The timer only restarts via `playbackStarted()`, which never fired because it was connected to the destroyed object. Before P3-008 the timer ran at 30fps forever, masking the broken connection. Fixed by reconnecting all three visualizer signals (`playerStarted`, `playerStopped`, `timeMsChanged`) in both `play()` and `record()`
* **Fixed MCP toolbar button showing as text placeholder** - `_mcpServer` was created after `setupActions()` built the toolbar, so the check `if (actionId == "mcp_toggle" && _mcpServer)` always failed during construction, falling through to the placeholder text path. Moved `_mcpServer` creation to before `setupActions()` and removed the duplicate creation at the later location
* **Fixed Lyric Timeline not showing after LRC import** - `importLyricsLrc()` did not call `_lyricArea->setVisible(true)` or update `_toggleLyricTimeline`, so the timeline lane stayed hidden after importing an LRC file. Both `importLyricsSrt()` and `importLyricsText()` already had this. The Lyric Visualizer in the toolbar displayed lyrics correctly because it doesn't depend on `_lyricArea` visibility

### Files Added/Modified
* **New:** `src/gui/McpToggleWidget.h/.cpp` - MCP Server toolbar toggle button widget
* **New:** `navigation.js` (2.6 KB) - Centralized navigation controller
* **New:** `audio.css` (620 bytes) - Global audio player styles
* **Modified:** All 17 doc pages - Added centralized navigation and audio support
* **Modified:** mcp-server.html - Added MCP demo with audio player, updated Quick Start
* **Modified:** index.html - Added MCP demo slide to showcase
* **Added:** midieditor_ai_MCP.mid, midieditor_ai_MCP.wav (manual demos)
* **Added:** Screenshots and webp in manual/screenshots/

</details>

---

## [1.3.1.2] - 2026-04-12 - Hotfix: Selection Regression (superseded by v1.3.2)

> **Note:** Both fixes below were reverted in v1.3.2 and replaced by a proper architectural fix (`selectedEvents()` returns by value, SEL-001 early-return removed entirely). See v1.3.2 "Selection System Overhaul" for details.

* **Fixed Ctrl+A / large selection freezing the UI** - `batchSelectEvents()` obtained a reference to the internal `_selectedEvents` list and modified it in-place (clear + append), so `setSelection()`'s equality check (SEL-001) always saw them as identical and returned early - no protocol entry, no EventWidget update, no Ctrl+T. Fixed by building a new local list instead of mutating through the reference.
* **Fixed O(n) selection comparison blocking large files** - `setSelection()` did an element-by-element `QList::operator==` on every call, taking seconds for 4000+ events. Now only performs the full comparison for selections under 200 events; larger selections skip the check entirely.

---

## [1.3.1.1] - 2026-04-12 - Hotfix: Post-Update Changelog

* **Fixed "Could not load patch notes" in post-update and update-available dialogs** - `fetchChangelog()` shared the same `QNetworkAccessManager` whose `finished` signal was already connected to `onResult()`, consuming the response before the changelog lambda could read it. Additionally, the GitHub Pages URL redirected to the custom domain, but Qt6 does not follow redirects by default. Fixed by using a separate `QNetworkAccessManager`, correcting the URL to `midieditor-ai.de`, and adding `NoLessSafeRedirectPolicy` as a safety net.

---

## [1.3.1] - 2026-04-12 - Bugfix Release

* **16 bug fixes** across AI subsystem, lyric editor, clipboard, selection, FluidSynth export, and FFXIV Channel Fixer - memory leaks, use-after-free, undo spam, overlap prevention, and performance improvements
* **Fix FFXIV Channel Fixer undo crash** - Reverting Fix XIV Channels (Tier 2 or Tier 3) caused a crash due to use-after-free; removed incorrect event deletion that conflicted with the Protocol undo system
* **Documentation fixes** - Fixed lyrics manual page layout, removed dead CLI argument documentation
* **Website UX tweaks** - Showcase carousel videos, 16:9 aspect ratio, darker caption bar, What's New section updates

<details>
<summary>Full Changelog - 15 Bug Fixes + Documentation + Website</summary>

### Bug Fixes (Pass 4 - AI Subsystem & Core)

* **AI cancel safety** - Disconnect network reply signals before `abort()` in streaming cancel, preventing potential use-after-free (AI-002)
* **Agent cancel after processEvents** - Added `_cancelled` check immediately after `QCoreApplication::processEvents()` in the tool-call loop (AI-001)
* **Conversation store O(1) lookup** - `loadConversation()` now uses direct path lookup instead of scanning all JSON files (AI-009)
* **FFXIV Channel Fixer memory leaks** - Removed events (ProgChange, CC, PitchBend) are now properly `delete`d in the CLEAN phase (AI-010, AI-011)
* **Selection undo spam** - `setSelection()` returns early when selection is unchanged, avoiding redundant Protocol entries (SEL-001) - **reverted in v1.3.2** (caused empty Event tab; see Selection System Overhaul)
* **SharedClipboard dead catch** - Removed `try/catch(...)` around `delete` (destructors are noexcept in C++11+) (CLIP-001)
* **Export temp file cleanup** - `ExportOptions::deleteMidiFileAfterExport` flag is now honored; temp MIDI files are deleted after export (FLUID-002)
* **Key signature scan** - `captureKeySignature()` now only scans channel 18 (meta) instead of all 19 channels (AI-008)
* **API log truncation** - Non-streaming request/test logs now truncate body to 4000 chars, matching the streaming pattern (AI-005)

### Bug Fixes (Remaining Lyric & AI Bugs)

* **Insert overlap prevention** - Double-click, Insert Before, and Insert After now clamp new blocks to avoid overlapping adjacent blocks (P2-007)
* **Split encapsulation** - Split operation now uses `addBlockDirect()` instead of calling `insertSorted()` + emitting `lyricsChanged()` from outside LyricManager (P3-007)
* **Visualizer timer idle stop** - `LyricVisualizerWidget` timer now stops when not playing and fully faded in, eliminating unnecessary 30fps CPU usage (P3-008)
* **Multi-timestamp LRC import** - LRC import now handles karaoke-style multi-timestamp lines like `[00:12.34][01:56.78]Text`, creating one block per timestamp (P3-011)
* **Truncated response logging** - Truncated API responses now log partial content (up to 500 chars) for debugging before emitting the error (AI-004)
* **FFXIV polyphony sort** - `execValidateFFXIV` now sorts notes by tick before the polyphony check, ensuring the first reported overlap is chronologically first; inner loop early-breaks for better performance (AI-006)

### Documentation Fixes

* **Fixed lyrics manual page** - "Lyric Metadata" section was a mismatch of Customize Toolbar and metadata content. Split into two proper sections: "Customize Toolbar" (toggle Lyric Visualizer on/off) and "Lyric Settings & Metadata" (LRC metadata fields with `lyric_settings.png` screenshot)
* **Removed dead documentation** - "Larger Playback Toolbar" section in setup.html referenced a `--large-playback-toolbar` CLI argument that doesn't exist in the codebase. Removed section and screenshot reference

### Website UX Tweaks

* **Showcase carousel videos** - Replaced static screenshots with webm videos for MidiPilot, Lyric Visualizer, and other features
* **Showcase aspect ratio** - All slides now use a fixed 16:9 aspect ratio with `object-fit: cover` cropping for a consistent, clean layout; click any slide for the full uncropped view in the lightbox
* **Showcase caption bar** - Darker, taller gradient overlay for better text readability
* **What's New section** - Fixed year (2025 to 2026), updated version to v1.3.1, added bug fix count

</details>

---

## [1.3.0] - 2026-04-11 - Lyric Editor & Visualizer

* **Lyric Timeline** - New dedicated lane below the piano roll for visual lyric editing (add, delete, move, resize, split, merge, inline text editing)
* **Sync Lyrics dialog** - Tap-to-sync: hold Space while each phrase is sung to capture precise timing in real time
* **Import/Export** - Import from plain text, SRT subtitles, or MIDI Text/Lyric events; export to SRT or LRC (karaoke) format
* **Lyric Visualizer** - Karaoke-style toolbar widget with left-to-right color sweep, two-line display (current + next phrase), dynamic sizing (200-600px)
* **Full undo/redo** - All lyric operations integrate with the Protocol system for complete undo/redo support
* **FluidSynth fixes** - `synth.reverb.engine` compatibility guard for FluidSynth 2.5.2; bundled SoundFonts survive clean builds
* **FFXIV Channel Fixer - 5 Tier 3 bugs fixed** - wrong programs, broken renames, unwanted event migration; `progAtTick(0)` now single source of truth for channel programs
* **Website & documentation** - New Lyrics manual page, version bump to 1.3.0 across all pages, GIF→webm migration for bandwidth savings, video lightbox support

<details>
<summary>Full Changelog - Lyric Editor, Visualizer & FluidSynth Fixes</summary>

### Lyric Timeline Widget

* **New Lyric Timeline lane** - A dedicated lane below the piano roll displays lyric blocks
  aligned to the MIDI timeline. Blocks show text, timing, and playback highlighting with a
  pop/glow effect on the currently playing phrase.
* **Full lyric editing** - Add, delete, move, resize, split, and merge lyric blocks directly
  in the timeline. Drag blocks to reposition, drag edges to resize, double-click to edit text
  inline, and use Delete/Backspace to remove. Shift+Click for multi-select with range support.
* **Sync Lyrics dialog** - Tap-to-sync mode: play the song and hold Space while each phrase
  is being sung. Press = phrase starts, Release = phrase ends. Captures precise timing in real
  time. Features a teleprompter view showing the next 8 upcoming phrases, separate Play/Stop
  buttons, and progress tracking.
* **Import lyrics** - Import from plain text (one phrase per line), SRT subtitle files
  (with timestamp conversion), or existing MIDI Text/Lyric events. Automatically creates
  properly timed lyric blocks from any source.
* **Export lyrics** - Export to SRT subtitle format or LRC (karaoke) format. LRC export
  supports both 2-digit centisecond and 3-digit millisecond timestamps on import.
* **Undo/Redo support** - All lyric operations (add, delete, move, resize, edit, split,
  merge, sync, import) integrate with the Protocol system for full undo/redo. A dedicated
  `undoRedoPerformed` signal ensures lyric blocks stay in sync after undo without disrupting
  forward editing operations.
* **Context menu** - Right-click any block for Edit Text, Delete, Split at Cursor, Merge
  with Next, Insert Before/After. Right-click empty space to insert a new block.

### Lyric Visualizer (Karaoke Display)

* **Karaoke toolbar widget** - A compact toolbar widget that shows the current lyric phrase
  during playback with a karaoke-style left-to-right color sweep. Two-line display: current
  phrase (large, bold, with highlight animation) and next phrase (small, dimmed preview).
  Includes a thin progress bar at the bottom of the widget.
* **Dynamic sizing** - The visualizer box dynamically expands (200-600px) based on the
  current phrase length. Long text is gracefully elided with "…" when the toolbar constrains
  the available width. `updateGeometry()` called on phrase change for smooth toolbar relayout.
* **Always visible** - Stays visible at all times (matching the MIDI Visualizer pattern).
  Shows "♪ ♪ ♪" idle state when no lyrics are loaded; shows song title from lyric metadata
  when stopped.
* **Full toolbar integration** - Appears in the Customize Toolbar dialog with its own icon,
  can be repositioned via drag-and-drop, and persists across layout changes (single-row /
  double-row). Registered in all 4 toolbar creation sites and both migration blocks for
  seamless upgrades from older settings.
* **Toolbar integration fixes** - Added `lyric_visualizer` to all three "single source of
  truth" methods (`getComprehensiveActionOrder`, `getDefaultEnabledActions`,
  `getDefaultRowDistribution`) so it appears in the Customize Toolbar dialog. Added icon to
  `resources.qrc` and `ToolbarActionInfo` entry in `getDefaultActions()`. Fixed inconsistent
  widget creation placement in `createCustomToolbar()` two-row mode.

### FluidSynth Fixes

* **`synth.reverb.engine` compatibility** - FluidSynth 2.5.2 doesn't support the
  `synth.reverb.engine` setting. Added `fluid_settings_get_type()` guard before calling
  `fluid_settings_setstr()` to prevent initialization errors.
* **Bundled SoundFonts survive clean builds** - Added CMake post-build rule to copy
  `soundfont/*.sf2` to `build/bin/soundfonts/`. Previously, a clean build (`Remove-Item build`)
  deleted the user's downloaded SoundFont files.

### Technical Notes
* **New files:** `src/gui/LyricVisualizerWidget.h/.cpp`, `run_environment/graphics/tool/lyric_visualizer.png`
* **Modified files:** `MainWindow.h/.cpp` (action registration, 4 toolbar creation sites, 2 migration blocks, signal connections), `LayoutSettingsWidget.cpp` (ToolbarActionInfo entry, 3 single-source-of-truth methods, default order/distribution), `resources.qrc` (icon), `FluidSynthEngine.cpp` (reverb engine guard), `CMakeLists.txt` (SoundFont copy rule)
* **Lyric Editor files (from Phase 21):** `src/midi/LyricManager.h/.cpp`, `src/midi/LyricBlock.h`, `src/gui/LyricTimelineWidget.h/.cpp`, `src/gui/LyricEditorDialog.h/.cpp`, `src/gui/SyncLyricsDialog.h/.cpp`

### Website & Documentation

* **New Lyrics manual page** - Full `manual/lyrics.html` with 10+ sections: Timeline overview,
  editing, context menu, Tap-to-Sync, import/export, Lyric Visualizer, appearance settings,
  keyboard shortcuts, tips, and menu reference. Includes screenshots and video demos.
* **Version bump to 1.3.0** - Updated `CMakeLists.txt`, `README.md`, `index.html` (4 locations),
  and `docs-index.html`.
* **README.md updated** - 3 new feature rows, 2 architecture entries, full Lyric Editor section,
  4 project structure entries.
* **Navigation updated on all pages** - Doc-subnav (🎤 Lyrics link) added to all 16 doc pages;
  nav dropdown (Lyric Editor) added to all 19 HTML pages; index.html updated with feature card,
  What's New section, and comparison table row.
* **GIF→webm migration** - All 11 standalone GIF `<img>` tags across 8 HTML pages replaced with
  `<video autoplay loop muted playsinline>` using webm as primary source and GIF as `<img>`
  fallback. Saves significant bandwidth (webm is ~10× smaller than GIF).
* **Video lightbox** - Extended `lightbox.js` to support click-to-enlarge on `<video>` elements.
  Clicking any inline video opens it full-screen in the lightbox overlay with autoplay+loop.
  Added matching CSS for `video.lightbox-thumb` hover states and overlay styling in both
  `style.css` and `site.css`.
* **Lightbox added to lyrics page** - Added missing `lightbox.js` script include; wrapped
  `lyric_context_menu.png` and `lyric_tool_menu.png` in `<a class="lightbox-link">` anchors.
* **Fixed mojibake in FFXIV page** - Corrected `â€"` (corrupted UTF-8 em dash) to proper `-`
  in `ffxiv-channel-fixer.html` aria-label attributes during webm migration.
* **Lightbox click-to-close on images** - Fixed enlarged images not closing when clicked (only
  overlay edge or × button worked). Root cause: the lightbox's own `<img>` element was picked up
  by the thumbnail handler, causing close+reopen on every click. Added skip for `lbImg` in the
  image loop and changed enlarged image/video cursor to `pointer`.

### FFXIV Channel Fixer - Tier 3 Overhaul (5 bugs)

* **Bug #1:** Reserved guitar channels (from Tier 2) were invisible to rename/switch logic - `allGuitarChs` now includes `guitarChToProgram` channels
* **Bug #2:** Track name was used instead of actual channel program for PC insertion and `chToVariant` - now uses `guitarChToProgram` as primary source
* **Bug #3:** Duplicate guitar track names caused event migration between channels - removed all duplicate logic from Tier 3 (every track keeps its own channel)
* **Bug #4:** Rename on switching tracks (notes on multiple channels) was unreliable - now only renames single-channel guitar tracks
* **Bug #5:** `guitarChToProgram` scan took the first PC at tick 0 instead of the effective one - now uses `channel->progAtTick(0)` (matches channel view display)
* **Files modified:** `src/ai/FFXIVChannelFixer.cpp`

### Lyric System Bug Fixes (Pass 3 Audit - 7 fixes)

* **P3-001 (Critical)** - `lyricsChanged` signal unconditionally cleared the timeline selection
  during an active drag operation. Added `_dragActive` guard in the lambda so drags are never
  interrupted by a background lyrics refresh.
* **P3-002 (High)** - `importLyricsLrc()` called `addBlock()` in a loop, each creating its own
  Protocol action - importing 50 lines produced 50 separate undo steps. Rewritten to use
  `insertSorted()` with direct event creation inside a single `startNewAction`/`endAction` pair.
* **P3-003 (Medium)** - Consecutive MIDI Text events at the same tick produced zero-duration
  lyric blocks (`endTick == startTick`), which were invisible and unmovable. Added 120-tick
  minimum duration enforcement in `importFromTextEvents()`.
* **P3-004 (Medium)** - `LyricTimelineWidget::paintEvent()` directly overwrote the `_file`
  member from `matrixWidget->midiFile()`, bypassing `setFile()` signal connections. Changed to
  a local variable with a conditional `setFile()` call when the file actually changes.
* **P3-005 (Medium)** - `LyricSyncDialog::onDone()` did not re-sort blocks after applying
  tap-to-sync timings. Added `sortBlocks()` method to `LyricManager`; called after all timings
  are applied.
* **P3-006 (Medium)** - `LyricTimelineWidget::setFile()` never disconnected the old file's
  `lyricsChanged` signal, causing accumulated connections and stale callbacks over multiple
  file loads. Added `disconnect()` before connecting the new file.
* **P3-009 (Low)** - `LyricVisualizerWidget::onLyricsChanged()` did not reset
  `_currentBlockIndex`, so the visualizer could display a stale phrase after lyrics were
  re-imported or edited. Now resets to `-1` before calling `update()`.

</details>

---

## [1.2.2] - 2026-04-11 - FFXIV Channel Fixer Bugfix & Website Fixes

* **Fix XIV Channels - Tier 3 (Preserve) now sees reserved guitar channels**
  Previously, Tier 3 only recognized guitar channels that had an active track assigned.
  Reserved channels from a prior Tier 2 run (e.g. ElectricGuitarSpecial on CH6) were
  invisible to the rename logic and switch-point detection. This caused:
  - Notes manually placed on a reserved guitar channel were ignored
  - Track was not renamed when the first note sat on a reserved channel
  - Guitar switch program changes were not inserted for reserved channels
  - Re-running Tier 3 after a manual track rename could reassign *all* notes to the wrong variant

  **Fix:** `allGuitarChs` now includes channels from `guitarChToProgram` (reserved channels
  from previous Tier 2 runs). A new `guitarChsFromTracks` set limits PC cleaning to channels
  with actual guitar tracks, keeping reserved channel PCs intact. The `chToVariant` reverse
  map used by rename and switch logic is now built from both `guitarChannelMap` and
  `guitarChToProgram`.

* **Fix lightbox on manual pages** - Images wrapped in `<a class="lightbox-link">` on
  split-channels, themes, editing-midi-files, playback, and editor-and-components pages
  did not open the lightbox overlay on click. Added `preventDefault` / `stopPropagation`
  to the image click handler so the enclosing anchor no longer intercepts the event.
  Also added the missing `lightbox.js` script include on the Themes page.

* **Updated FFXIV Channel Fixer manual page** - Clearer Tier 2 / Tier 3 descriptions,
  especially around reserved guitar channels and Preserve mode behavior.

---

## [1.2.1] - 2026-04-09 - Stability & Bugfix Release

* **72 bug fixes** across the entire codebase - memory leaks, crashes, undefined behavior, protocol corruption, concurrency issues, parser security hardening, and correctness fixes
* **Guitar Pro 5 parser fixes** - 4 byte-alignment bugs fixed; GP5 files that previously failed to open now load correctly
* **MidiPilot timestamp readability** - Chat timestamps moved from inside the bubble to a clean label above each message; uses light gray text for dark themes, muted gray for light themes - readable across all 5 themes

<details>
<summary>Full Changelog - 72 Bug Fixes + GP5 Parser</summary>

### Critical: Crash & Hang Prevention (9 fixes)

* **EVT-001** - `loadMidiEvent()` infinite recursion on malformed MIDI data. Added recursion guard: bail when running status byte is 0 instead of recursing forever
* **EVT-002** - SysEx loader infinite loop on truncated stream (missing 0xF7 terminator). Added `content->atEnd()` check in the read loop
* **EVT-003** - `TempoChangeEvent` constructor division by zero on zero tempo value. Guards `value <= 0` with 120 BPM default
* **EVT-004** - `TempoChangeEvent::save()` division by zero when `_beats` is 0. Guards `_beats > 0` before division
* **PROTO-005** - `Protocol::goTo()` use-after-free when navigating to a redo step. Replaced dangling-pointer `contains()` loop with index-based count
* **CONV-001** - `readIntByteSizeString()` negative size from file → SIZE_MAX string read. Returns empty string when `d < 0`
* **CONV-002** - `readIntSizeString()` negative length from file → SIZE_MAX string read. Returns empty string when `length < 0`
* **CONV-005** - GP6 BitStream `powers[]` array out-of-bounds read for wordSize > 10. Replaced lookup table with direct `(1 << i)` bit shift
* **CONV-010** - Stack buffer overflow: `lastNoteIdx[10]` OOB write from untrusted GP6/7 string number. Added `MAX_STRINGS` constant with `std::min` clamping

### Protocol System Memory Leaks (5 fixes)

* **PROTO-001** - `Protocol` had no destructor - both undo/redo stacks and all contained steps leaked on file close. Added `~Protocol()` with `qDeleteAll` cleanup
* **PROTO-002** - `startNewAction()` cleared redo stack without deleting `ProtocolStep` objects. Added `qDeleteAll` before `clear()`
* **PROTO-006** - `enterUndoStep()` leaked `ProtocolItem` when no action step was open. Added `delete item` fallback
* **PROTO-007** - `ProtocolStep` destructor didn't delete contained `ProtocolItem` objects. Added `qDeleteAll(*_itemStack)`
* **PROTO-008** - `releaseStep()` leaked old items after calling `release()`. Added `delete item` after extracting reverse action

### MIDI Engine (8 fixes)

* **MIDI-001** - `msOfTick()` leaked a heap-allocated QList on every call (the most-called timing function). Changed to stack allocation - eliminates the single largest memory leak in the codebase
* **MIDI-002** - `save()` leaked QFile and QDataStream on every save. Changed to stack allocation
* **MIDI-003** - `timeSignatureEvents()`/`tempoEvents()` used `reinterpret_cast` from `QMultiMap*` to `QMap*` - undefined behavior in Qt 6 where these are different types. Changed return types to `QMultiMap*`, updated 12 callers
* **MIDI-004** - `MidiChannel::number()` checked `this == nullptr` (UB in C++) and used useless try/catch. Removed dead guards
* **MIDI-005** - `PlayerThread::stopped` used `volatile bool` instead of `std::atomic<bool>` - data race between main and player threads
* **MIDI-006** - `playedNotes` QMap accessed from multiple threads without synchronization. Added `QMutex` protection around all accesses
* **MIDI-007** - `setMaxLengthMs()` leaked QList from `eventsBetween()`. Added `delete ev`
* **MIDI-008** - `reloadState()` leaked old `_tracks` list on every undo/redo. Added `delete _tracks` before reassignment

### MidiEvent Layer (5 fixes)

* **EVT-005** - `OnEvent::moveToChannel()` null dereference when OffEvent is missing. Added null check
* **EVT-006** - `TimeSignatureEvent::ticksPerMeasure()` used `powf` for integer power-of-2 (float precision loss) and could divide by zero. Replaced with `1 << denominator` and added null/zero guards
* **EVT-007** - `KeySignatureEvent::save()` OR'd meta type byte 0x59 with channel - latent corruption if channel != 16. Changed to hardcoded `char(0x59)`
* **EVT-008** - `ProtocolEntry::protocol()` leaked the `copy()` allocation when `file()` is null (during file loading). Added `delete oldObj` fallback - fixes memory leak of 2 objects per TextEvent loaded
* **EVT-009** - `TempoChangeEvent::msPerTick()` null dereference when `file()` is null. Added null/zero guards with 1.0ms fallback

### Tools & Selection (8 fixes)

* **TOOL-001** - `SelectTool::draw()` used the macro literal `SELECTION_TYPE_BOX` (always 2, always true) instead of `stool_type == SELECTION_TYPE_BOX`. All selection types incorrectly drew box rectangles
* **TOOL-005** - `EventTool::copiedEvents` leaked old clipboard events on each copy operation. Added `qDeleteAll` before `clear()`
* **CONV-003** - `GpBinaryReader::checkBounds()` integer overflow: `count * N` could wrap negative for large counts. Added `count < 0` / `pointer_ < 0` guards with `size_t` cast
* **CONV-006** - GP7/8 ZIP `extract()` didn't validate data offset+size against buffer. Added bounds check
* **CONV-007** - GP7/8 ZIP `inflateData()` trusted claimed uncompressed size for allocation (DoS). Added 256MB cap
* **CONV-008** - `readDuration()` left-shift overflow from out-of-range signed byte. Clamped to `std::clamp(byte + 2, 0, 7)`
* **CONV-011** - `SimileMark::simple` on first measure accessed `measures[-1]`. Added `measureIndex > 0` guard
* **CONV-013** - `GpMidiExport::createBytes()` accessed `raw[0]` on empty vector for unrecognized message types. Added empty check

### Medium-Severity Fixes (29 fixes)

#### Protocol & Undo

* **PROTO-003/004** - `endAction()` marked file unsaved and emitted signals even with no active action step. Now only triggers when items were actually recorded
* **PROTO-009** - `ProtocolItem::release()` deletion guard checked the wrong variable (`entry` instead of `_oldObject`)

#### MIDI Engine Correctness

* **MIDI-011** - `PlayerThread` had no destructor - QTimer and QElapsedTimer leaked on every play/stop cycle (Windows). Added `~PlayerThread()`
* **MIDI-012** - MIDI input `receiveMessage` callback wrote shared state from RtMidi thread without synchronization. Added `QMutex` protection
* **MIDI-013** - `endInput()` invalidated QMultiMap iterator during container modification. Changed to `erase()` which returns next valid iterator
* **MIDI-014** - `progAtTick()` off-by-one skipped the first element in backward search. Fixed loop to check `begin()` element
* **MIDI-015** - Metronome sent triple NoteOn with single NoteOff, creating stuck notes that accumulated. Reduced to single NoteOn
* **MIDI-016** - `MidiFile(int, Protocol*)` protocol-copy constructor left `channels[]`, `_tracks`, etc. uninitialized. Added safe defaults
* **MIDI-018** - `MidiInput::inputPorts()` crashed if `init()` failed (null `_midiIn`). Added null check

#### MidiEvent Correctness

* **EVT-010** - `PitchBendEvent::toMessage()` sent "cc" instead of "pitchbend" command - wrong MIDI messages during playback
* **EVT-011** - `_tempID` uninitialized in MidiEvent constructors. Initialized to -1
* **EVT-012** - Tempo loading used fragile magic-number subtraction (`value -= 50331648`). Replaced with `value &= 0x00FFFFFF` bitmask
* **EVT-014** - `NoteOnEvent::setNote()` had no range validation. Added `qBound(0, n, 127)`

#### Tool System

* **TOOL-002** - `NewNoteTool()` constructor reset static `_channel`/`_track` to 0, losing user's selection when StandardTool was created
* **TOOL-003** - `Tool::setImage()` leaked previous QImage on reassignment. Added `delete _image` before `new`
* **TOOL-004** - `Tool` copy constructor shallow-copied QImage pointer (shared ownership → double-free risk). Changed to deep copy
* **TOOL-006** - `EventTool` copy/paste null dereference if OnEvent has no OffEvent. Added null check
* **TOOL-007** - `EventMoveTool::computeRaster()` null dereference on missing OffEvent. Added null check
* **TOOL-012** - `TempoTool::release()` leaked TempoDialog after `exec()`. Stack-allocated instead
* **TOOL-013** - `TimeSignatureTool::release()` leaked TimeSignatureDialog after `exec()`. Stack-allocated instead

#### Converter & Parser

* **CONV-004** - `GpBinaryReader::skip()` didn't validate pointer stayed in bounds. Added negative count guard and `checkBounds()`
* **CONV-009** - Tuplet `enters=0` from GP6/7 XML caused float division by zero. Added `enters > 0` guard
* **CONV-012** - `SimileMark::secondOfDouble` with notes underflow accessed negative indices. Added `measureIndex >= 2` bounds check
* **CONV-014** - GP6/7 outer parser leaked when transferring to inner GP5 object. Fixed `self` pointer transfer to null before `reset()`
* **CONV-017** - GP1/2 `gpReadStringBSoB` with byte=0 → negative size → same crash as CONV-001. Added `size < 0` guard

#### Terminal & System

* **TERM-001** - `Terminal::execute()` leaked old QProcess on re-execute. Added `deleteLater()` before creating new process
* **TERM-002** - `Terminal::processStarted()` leaked QTimer on each retry (one per second). Connected `timeout` to `deleteLater()`
* **MAIN-001** - `wstrtostr()` buffer overflow with multi-byte characters (CJK usernames). Rewrote with two-pass `WideCharToMultiByte`

### Low-Severity Fixes (8 fixes)

* **MIDI-019** - `MidiChannel::visible()` was hardcoded to `return true` (dead code). Now delegates to `ChannelVisibilityManager`
* **MIDI-020** - `MidiChannel::setVisible()` used try/catch for control flow. Replaced with `_num` range guard
* **MIDI-021** - `MidiTrack::reloadState()` called `setNumber()` which re-entered the protocol system during undo. Changed to direct member assignment
* **EVT-017** - `OffEvent::onEvents` static map was heap-allocated and never freed. Changed to static local storage
* **TOOL-009** - `GlueTool::mergeNoteGroup()` null dereference on `lastNote->offEvent()`. Added null guard
* **TOOL-010** - `ToolButton::refreshIcon()` dereference of potentially null tool image. Added null guard
* **TOOL-011** - `StandardTool` copy constructor didn't copy `newNoteTool` (uninitialized pointer). Added missing copy
* **MAIN-002** - `MainWindow` heap-allocated in `main()` but never deleted. Added `delete w` before return

### Guitar Pro 5 Parser Fixes (4 fixes)

* **GP5 readGrace() override** - GP5 grace notes have 5 bytes (fret, dynamic, transition, duration, flags) but MidiEditor inherited GP3/4's 4-byte version. Added `Gp5Parser::readGrace()` override reading the missing dead/onBeat flags byte. This was the primary cause of cumulative byte misalignment
* **GP5 readMixTableChange() skip(1)** - Added missing `reader.skip(1)` after allTracksFlags byte, matching TuxGuitar's reference implementation
* **GP5 readMixTableChange() v5.1+ strings** - Changed conditional RSE string reads to always read 2 strings for GP5.1+ files, matching TuxGuitar
* **GP5 readMeasureHeader() field order** - Moved repeatAlternative (flag 0x10) from before marker/keySignature to after beams section, matching TuxGuitar's byte ordering

### Deferred Bugs (8 - low risk, high complexity)

* **EVT-013** - On/OffEvent copy constructor dangling pointers (deep protocol architecture issue)
* **EVT-015** - SysEx VLQ length prefix omission (load/save internally consistent; changing one breaks the other)
* **EVT-016** - QDataStream status checks throughout loadMidiEvent (too invasive for low crash risk)
* **EVT-018** - Dead `< 0` checks on `quint8`-sourced values (harmless defensive code)
* **CONV-015** - Unchecked `std::stoi()` on ~30+ GP6/7 XML sites (needs helper + mass update)
* **CONV-016** - Custom GP6 XML parser edge cases (design-level issue)
* **MIDI-017** - RtMidi static objects never deleted (OS reclaims at exit)
* **TOOL-008** - ScissorsTool protocol recording (already works - `setMidiTime()` defaults to `toProtocol=true`)

### Technical Notes

* **Bug audit**: 137 bugs reported by automated analysis, 130 confirmed (7 false positives), 50 already fixed in v1.1.9/v1.2.0, 80 remaining → 72 fixed + 8 deferred
* **Files modified (40+)**: MidiEvent.cpp, TempoChangeEvent.cpp, TimeSignatureEvent.cpp, KeySignatureEvent.cpp, OnEvent.cpp, NoteOnEvent.cpp, PitchBendEvent.cpp, OffEvent.cpp, ProtocolEntry.cpp, Protocol.h/.cpp, ProtocolStep.cpp, ProtocolItem.cpp, MidiFile.h/.cpp, MidiChannel.cpp, MidiTrack.cpp, MidiInput.h/.cpp, MidiOutput.h/.cpp, PlayerThread.h/.cpp, Metronome.cpp, MidiPlayer.cpp, GpBinaryReader.cpp, Gp345Parser.h/.cpp, Gp678Parser.cpp, GpToNative.cpp, GpMidiExport.cpp, GpUnzip.cpp, GpImporter.cpp, GpModels.h, Gp12Parser.cpp, SelectTool.cpp, EventTool.cpp, EventMoveTool.cpp, NewNoteTool.cpp, Tool.cpp, GlueTool.cpp, ToolButton.cpp, StandardTool.cpp, TempoTool.cpp, TimeSignatureTool.cpp, Terminal.cpp, main.cpp
* **GP5 parser reference**: TuxGuitar's `GP5InputStream.java` used to identify byte-alignment differences
* **Bug report**: `Planning/03_bugs.md` - full scan results with verification status

</details>

---

## [1.2.0] - 2026-04-08 - Audio Export, MP3, FluidSynth Hardening

* **Audio Export** - Export MIDI as WAV, FLAC, or OGG Vorbis using loaded SoundFonts (File → Export Audio, Ctrl+Shift+E)
* Export Dialog with format selection (WAV/FLAC/OGG/MP3), quality presets (Draft/CD/Studio/Hi-Res), range options (full song/selection/custom measures), reverb tail toggle, and estimated file size
* Selection export via right-click context menu - select notes, right-click → "Export Selection as Audio..."
* Export Audio button added to SoundFont settings panel
* Background export with progress dialog and cancel support
* **MP3 Export** - Built-in LAME 3.100 encoder compiled as static C library; export directly to MP3 without external tools
* **Export Completion Dialog** - After export finishes, shows dialog with Open File, Open Folder, and Close buttons
* **Guitar Pro Audio Export Fix** - Exporting audio from Guitar Pro files (.gp3-.gp8) no longer produces silent/empty output; saves in-memory MIDI to temp file for rendering
* **SoundFont Enable/Disable** - Per-SoundFont checkboxes in the settings list; uncheck to temporarily disable a font without removing it; state persists across sessions
* **FFXIV SoundFont Mode Auto-Toggle** - SoundFonts with "ff14" or "ffxiv" in the filename automatically enable/disable FFXIV SoundFont Mode when checked/unchecked
* **FluidSynth Audio Driver Fallback** - If the preferred audio driver fails (e.g., SDL3 after restart), automatically tries wasapi → dsound → waveout → sdl3 → sdl2
* **FluidSynth Settings Always Accessible** - SoundFont list and settings are now configurable even when Microsoft GS Wavetable Synth is the active output
* **FluidSynth Error Dialog** - Shows a clear error message when FluidSynth initialization fails, with automatic revert to previous output
* **Drum Channel Reset Fix** - Switching from FFXIV SoundFont back to GM mode now properly restores channel 9 drums (bank select 128 + program change); previously drums played as piano
* **Radio button styling fix** - checked radio buttons now render as proper circles in all 5 themes (dark, light, amoled, materialdark, pink)

<details>
<summary>Full Changelog</summary>

### Added
* **MP3 export via LAME** - LAME 3.100 compiled from source as a static C library (`libmp3lame.a`) and linked directly into the build. No DLL or external encoder needed. Export dialog shows MP3 as a format option alongside WAV/FLAC/OGG. Supports VBR quality presets matching the existing quality tiers.
* **Export completion dialog** - `QMessageBox` with three buttons after any audio export: **Open File** (launches default audio player), **Open Folder** (opens containing directory in Explorer), **Close** (dismiss). Previously there was no feedback after export completion.
* **SoundFont enable/disable checkboxes** - Each SoundFont in the FluidSynth settings list has a checkbox. Unchecking removes it from the active FluidSynth stack without deleting it from the list. Re-checking reloads it. Disabled state persisted in QSettings across sessions. Dual-state system: runtime (`_soundFontStack` + `_disabledSoundFontPaths`) and pending (`_pendingSoundFontPaths` + `_pendingDisabledPaths`) for before/after FluidSynth initialization.
* **FFXIV SoundFont Mode auto-toggle** - `updateFfxivModeFromSoundFonts()` scans checked SoundFonts for "ff14" or "ffxiv" in the filename (case-insensitive). Auto-enables FFXIV SoundFont Mode when a matching font is checked; auto-disables when all matching fonts are unchecked. Reads from UI list widget directly to ensure correctness before engine commits.
* **Audio driver fallback chain** - `FluidSynthEngine::initialize()` tries multiple audio drivers in sequence: user preference → wasapi → dsound → waveout → sdl3 → sdl2. Common with SDL3 failures after a shutdown/restart cycle. Driver combo in settings reflects the actual driver used.
* **FluidSynth settings always enabled** - Removed `setEnabled(false)` on the FluidSynth settings group when non-FluidSynth output is selected. Users can manage SoundFonts at any time; settings applied when FluidSynth is next activated.
* **Pre-init SoundFont management** - `addPendingSoundFontPaths()` method allows adding SoundFonts before FluidSynth is initialized. `setSoundFontStack()` and `removeSoundFontByPath()` also update pending paths when engine is not initialized.
* **FluidSynth error feedback** - `QMessageBox::warning` shown when switching to FluidSynth output fails, with error details. Output automatically reverts to previous working port.
* **Output port fallback** - `MidiOutput::setOutputPort()` saves previous port; if new port's FluidSynth init fails, previous port restored automatically.

### Fixed
* **Guitar Pro audio export producing silence** - `file->path()` returned the `.gp5`/`.gpx` path which FluidSynth cannot parse. Now saves the in-memory MidiFile to a temporary `.mid` file, exports from that, then cleans up via `_exportTempMidiPath`.
* **Drum channel playing piano after FFXIV→GM switch** - Two issues: (1) `updateFfxivModeFromSoundFonts()` was called AFTER `setSoundFontEnabled()`, so `applyChannelMode()` still used old FFXIV flag during stack rebuild. Reordered to update mode FIRST. (2) `applyChannelMode()` GM restore didn't reset channel 9 properly - now sends `bank_select(ch9, 128)` + `program_change(ch9, 0)` to restore drum kit, plus `program_change(0)` on all melodic channels.
* **SoundFont state lost on shutdown** - `shutdown()` only preserved `_loadedFonts` (enabled fonts), losing disabled font paths. Now preserves full stack via `allSoundFontPaths()` → `_pendingSoundFontPaths` + `_pendingDisabledPaths`.
* **SoundFont list empty before init** - `allSoundFontPaths()` returned empty when `_soundFontStack` was empty (before initialization). Now falls back to `_pendingSoundFontPaths`.
* **Disabled SoundFonts lost on settings change** (V12-002) - Changing audio driver, sample rate, or reverb engine silently discarded disabled SoundFonts from the stack. Removed redundant `setSoundFontStack()` calls; `shutdown()`+`initialize()` already preserves and restores the full stack.
* **MP3 export reported success after encoding error** (V12-003) - LAME encoder returned true even when `lame_encode_buffer_interleaved()` reported an error. Now tracks error state, skips flush, deletes corrupt output, and returns false.
* **Cancel button ineffective during MP3 encoding** (V12-004) - Cancel only worked during WAV rendering phase. Now passes the cancel flag to `LameEncoder::encode()`, which checks it each iteration and aborts cleanly.
* **Export failure showed file path instead of error** (V12-005) - Error dialog displayed the output file path rather than an actionable message. Now shows descriptive success/failure messages with guidance.
* **Misleading comment in driver fallback loop** (V12-007) - Removed incorrect comment about re-creating settings+synth per driver attempt.
* **Radio button styling** - checked radio buttons render as proper circles in all 5 themes.

### Changed
* Export dialog now shows MP3 as a fourth format option
* Phase 20 title updated to "Audio Export & FluidSynth Hardening"
* Version bump to 1.2.0

### Technical Notes
* **LAME integration:** `lame/` directory contains LAME 3.100 source; compiled as static C library via `add_library(mp3lame STATIC ...)` in CMakeLists.txt. `LameEncoder.h/.cpp` wraps the LAME API for Qt integration.
* **FluidSynth driver fallback:** Preferred driver stored in `QSettings("FluidSynth/audio_driver")`. Fallback order: wasapi (Windows native) → dsound (DirectSound) → waveout (legacy) → sdl3 → sdl2. Each attempt calls `fluid_settings_setstr` + `new_fluid_audio_driver`; on failure, deletes settings/synth and tries next.
* **SoundFont state management:** Four containers: `_soundFontStack` (active ordered list), `_disabledSoundFontPaths` (runtime disabled QSet), `_pendingSoundFontPaths` (pre-init ordered list), `_pendingDisabledPaths` (pre-init disabled QSet). `shutdown()` merges runtime → pending. `initialize()` consumes pending → runtime.
* **Files created:** `src/midi/LameEncoder.h/.cpp`
* **Files modified:** `FluidSynthEngine.h/.cpp`, `MidiSettingsWidget.h/.cpp`, `MainWindow.h/.cpp`, `MidiOutput.cpp`, `CMakeLists.txt`

</details>

---

## [1.1.9] - 2026-04-07 - MidiPilot AI Improvements + GUI Bug Sweep

* Granular agent undo - each tool call gets its own Ctrl+Z step instead of one compound action
* Token counting fix - OpenAI Responses API, Anthropic, and Gemini usage fields now correctly normalized
* Persistent conversation history - conversations auto-saved as JSON, loadable from history menu
* Context window management - sliding-window truncation prevents exceeding model context limits
* Token label now shows context window size and warns at 80% usage
* Agent progress steps now theme-aware (dark/light mode colors)
* Response streaming (SSE) for Simple mode - text appears incrementally
* Per-file AI presets - save/load model, provider, mode, FFXIV, effort, and custom instructions per MIDI file
* 4 runtime bugfixes from Phase 19 testing - stop button crash, streaming JSON dump, vanishing prompt bubble, preset save on unsaved files
* MidiPilot Send/Stop buttons now use proper themed icons instead of Unicode emoji (consistent with toolbar style)
* **45 bug fixes** across 18 GUI source files - memory leaks, crash-causing null derefs, undo/redo corruption, data loss, division-by-zero, deprecated Qt6 API usage, and more

<details>
<summary>Full Changelog</summary>

### Phase 19 - MidiPilot AI Improvements

#### Fixed
* **Granular agent undo (19.1)** - Previously, all tool calls from one Agent request were wrapped in a single `startNewAction/endAction` pair, so Ctrl+Z reverted everything at once. Now each tool call (e.g. transpose, edit, rename) creates its own protocol step. Undo reverts one action at a time.
* **Token counting for non-OpenAI providers (19.3)** - `normalizeResponsesApiResponse()` was not copying the `usage` field from OpenAI Responses API responses (`input_tokens`/`output_tokens`). Also added normalization for Anthropic (`input_tokens`/`output_tokens`) and Gemini (`usageMetadata.promptTokenCount`/`candidatesTokenCount`) formats. All downstream code uses canonical `prompt_tokens`/`completion_tokens` field names.
* **Stop button crash** - Clicking Stop during an API request could crash because `cancel()` called `cancelRequest()` first, which triggered a synchronous `abort()` → `onReplyFinished` → `errorOccurred` double-fire. Fixed by reordering: `cleanup()` runs before `cancelRequest()`.
* **Simple mode JSON dump** - Streaming in Simple mode displayed raw JSON `{"actions":[...]}` in chat instead of executing it. Added `_streamIsJson` flag to suppress the streaming bubble for JSON action responses; `onStreamFinished` now delegates to `onResponseReceived` for proper action dispatch.
* **User prompt bubble disappearing** - `onResponseReceived` and `onErrorOccurred` blindly removed the last chat widget (intended for the "Thinking..." indicator), which sometimes deleted the user's own prompt bubble. Now checks for "Thinking" text via `qobject_cast<QLabel*>` before removing.
* **Preset save on unsaved file** - Saving an AI preset when the MIDI file had never been saved showed an error. Replaced with a `QFileDialog::getSaveFileName` fallback so the user can pick a file path first.

#### Added
* **Persistent conversation history (19.2)** - New `ConversationStore` class saves conversations as JSON files in `AppData/MidiPilotHistory/`. Auto-saves after every assistant response (debounced 2s). History button in toolbar shows past conversations sorted by date. Click to load and resume any previous conversation.
* **Context window management (19.5)** - Before each API request, conversation history is estimated for token count (~4 chars/token). If exceeding 70% of the model's context window, a sliding window keeps the first 2 messages + most recent messages that fit, inserting a truncation marker. Token label now shows `session / contextWindow` and turns yellow at 80% usage.
* **Model context window lookup** - `AiClient::contextWindowForModel()` returns known context windows for GPT-5/4o/4.1, Claude 3/4, Gemini 1.5/2.0/2.5, o-series models.
* **Agent progress polish (19.4)** - `AgentStepsWidget` step labels now use theme-aware colors via `Appearance::isDarkModeEnabled()`. Dark and light mode each have distinct pending/active/success/retry/failed colors.
* **Response streaming (19.6)** - Simple mode now uses SSE streaming (`"stream": true`). Text appears incrementally in a streaming bubble. On completion, the bubble is replaced with a proper styled chat bubble. Handles `[DONE]` sentinel, captures usage from final chunk. Agent mode remains non-streaming.
* **Per-file AI presets (19.7)** - Gear button now opens a menu with "Open AI Settings" and "Save AI preset for this file". Presets are stored as `<filename>.midipilot.json` sidecar files. Saves provider, model, mode, FFXIV, effort, and custom instructions. Auto-loaded when a file is opened via `onFileChanged()`. Custom instructions are appended to both Agent and Simple mode system prompts.

### GUI Bug Sweep - 45 fixes across 18 files

Automated bug-hunter scan of all 98 GUI source files identified 47 potential issues; 45 confirmed, 2 false positives. All fixes applied and verified.

#### Data Loss Prevention (3 fixes)
* **CORE-006/007/014** - `newFile()`, `loadFile()`, and `load()` now check the return value of `saveBeforeClose()`. Previously, clicking Cancel in the save prompt was ignored and unsaved work was silently discarded.

#### Undo/Redo Protocol Corruption (3 fixes)
* **CORE-005** - `equalize()` called `endAction()` without a matching `startNewAction()` when ≤1 notes were selected, corrupting the undo stack. Moved `endAction()` inside the guard.
* **WIDGET-001** - `EventWidget::setModelData()` left the protocol in a dangling state on validation error returns. Added `endAction()` before early returns.
* **WIDGET-002** - `MiscWidget::mouseReleaseEvent()` left the protocol open when track was null. Added `endAction()` before early returns.

#### Crash Fixes - Null Derefs & Out-of-Bounds (5 fixes)
* **CORE-009** - `MatrixWidget::mouseDoubleClickEvent()` null dereference when no file loaded. Added null check.
* **CORE-013** - `MainWindow::editChannel()` null dereference when `file` is null. Wrapped in `if (file)`.
* **MISC-004** - `TweakTarget::getTimeOneDivEarlier/Later()` crashed on single-element divs list (out-of-bounds access). Added `if (divs.size() < 2) return time` guard.
* **MISC-005** - `NoteTweakTarget` and `ValueTweakTarget` missing upper-bound checks - arrow keys could push note/velocity/CC past 127, pitch bend past 16383. Added `qBound()` clamping.
* **WIDGET-005** - `MiscWidget` `trackIndex` could go out-of-bounds if undo changed data between mouse press and release. Added bounds check.

#### Memory Leaks (14 fixes)
* **CORE-001/002** - `forward()` and `back()` leaked heap-allocated `QList` on every call. Changed to stack allocation.
* **CORE-003/004** - `saveas()` and `load()` leaked heap `QFile` and discarded directory result. Changed to stack `QFile`, assigned `dir` properly.
* **CORE-008** - `MatrixWidget::paintEvent()` leaked `QPainter` on two early-return paths. Added `delete painter` before returns.
* **CORE-012** - Multiple dialog functions leaked heap-allocated dialogs. Added `WA_DeleteOnClose` for `show()` dialogs, `delete` after `exec()` dialogs.
* **DLG-001** - `AboutDialog::loadContributors()` returned heap `QList*` that was never freed. Changed to return by value.
* **DLG-002/003** - `RecordDialog::enter()` leaked filtered-out MidiEvent objects; no destructor to clean up `_data`. Added destructor and cleanup loop.
* **DLG-005** - `TransposeDialog` leaked parentless `QButtonGroup`. Added `this` as parent.
* **DLG-006** - `SettingsDialog` leaked heap-allocated `_settingsWidgets` QList. Changed to stack allocation.
* **MISC-001** - `Appearance::decode()` leaked `defaultColor` parameter on success path. Added `delete defaultColor` before returning new color.
* **MISC-002** - `ClickButton::setImageName()` leaked previous `QImage` on reassignment. Added `delete image` before `new`, initialized to `nullptr`.
* **MISC-010** - `AppearanceSettingsWidget` leaked heap-allocated `_channelItems`/`_trackItems` QLists. Changed to stack allocation.

#### Division by Zero (2 fixes)
* **CORE-010** - `MatrixWidget::xPosOfMs()`, `msOfXPos()`, `timeMsOfWidth()` could divide by zero with zero-length files or very narrow widget. Added zero-checks.
* **WIDGET-006** - `MiscWidget::value()` divided by `height()` without checking for zero. Added `if (h <= 0) return 0` guard.

#### Signal & Resource Management (2 fixes)
* **CORE-011** - `play()` and `record()` accumulated `timeMsChanged` signal connections on each play/stop cycle, causing N+1 repaints per tick. Added `disconnect()` before `connect()`.
* **MISC-008** - `Appearance::processNextQueuedIcon()` used try/catch on potentially dangling `QAction*` pointer (undefined behavior). Changed `iconUpdateQueue` to use `QPointer<QAction>` for safe null detection.

#### Logic & Correctness (4 fixes)
* **WIDGET-003** - `EventWidget::setEditorData()` called `setMaximum()` instead of `setMinimum()` in 7 places (copy-paste error). Time signature allowed numerator 0. Fixed to `setMinimum()`.
* **WIDGET-008** - `InstrumentChooser::accept()` called `hide()` instead of `QDialog::accept()`, leaving result code as Rejected. Fixed to call base class.
* **DLG-004** - `TransposeDialog` constructor didn't pass `parent` to `QDialog` base class. Added `: QDialog(parent)` initializer.
* **DLG-009** - `TempoDialog::accept()` integer overflow in smooth tempo interpolation for long ramps. Changed to `qint64` arithmetic.

#### Download Robustness (2 fixes)
* **DLG-007** - `DownloadSoundFontDialog` didn't flush remaining network buffer before closing file. Added `readAll()` flush in finished handler.
* **DLG-008** - Download write errors silently ignored (disk full → corrupt SoundFont). Added return value check on `write()`, abort on failure.

#### Deprecated/Wrong Qt6 API (2 fixes)
* **WIDGET-009** - `TrackListWidget::dropEvent()` used deprecated `QDropEvent::pos()`. Changed to `position().toPoint()`.
* **MISC-011** - `PaintWidget::enterEvent(QEvent*)` didn't match Qt6 signature `enterEvent(QEnterEvent*)`. Fixed signature.

#### Initialization & Hardening (5 fixes)
* **MISC-003** - `GraphicObject::shownInWidget` never initialized (undefined behavior on read). Initialized to `false`.
* **MISC-009** - `MidiSettingsWidget::_inputPorts/_outputPorts` pointer members uninitialized. Set to `nullptr`.
* **WIDGET-010** - `ChannelListItem::loudAction/soloAction` uninitialized for channel ≥ 16. Set to `nullptr`.
* **WIDGET-011** - `ChannelListItem::toggleVisibility()` silent catch-all exception handler. Added `qWarning()` logging.
* **MISC-006** - `OpenGLPaintWidget::paintGL()` used `static QSize lastSize` shared across all instances, causing unnecessary GPU reallocations. Changed to member `_lastPaintSize`.

#### UI & Cosmetic (3 fixes)
* **DLG-010** - `DeleteOverlapsDialog::paintEvent()` called `update()` on child widget, creating redundant repaint cycles. Removed override.
* **DLG-011** - `DeleteOverlapsDialog::resizeEvent()` didn't call base class `QDialog::resizeEvent()`. Fixed.
* **MISC-007** - `AutoUpdater::applyUpdate()` PowerShell command injection via single-quote in paths. Added `'` → `''` escaping.

### Technical Notes
* **Phase 19 files created:** `src/ai/ConversationStore.h/.cpp`
* **Phase 19 files modified:** `src/gui/MidiPilotWidget.h/.cpp`, `src/ai/AiClient.h/.cpp`
* **Bug sweep files modified (18):** `MainWindow.cpp`, `MatrixWidget.cpp`, `EventWidget.cpp`, `MiscWidget.cpp`, `RecordDialog.cpp/.h`, `TransposeDialog.cpp`, `SettingsDialog.cpp/.h`, `AboutDialog.cpp/.h`, `DownloadSoundFontDialog.cpp`, `TempoDialog.cpp`, `DeleteOverlapsDialog.cpp`, `GraphicObject.cpp`, `ClickButton.cpp`, `Appearance.cpp`, `TweakTarget.cpp`, `InstrumentChooser.cpp`, `TrackListWidget.cpp`, `ChannelListWidget.cpp`, `OpenGLPaintWidget.cpp/.h`, `PaintWidget.h`, `MidiSettingsWidget.h`, `AppearanceSettingsWidget.cpp/.h`, `AutoUpdater.cpp`
* **Bug report:** `Planning/03_bugs.md` - full scan results with verification status

</details>

---

## [1.1.8.1] - 2026-04-06 - Bugfix: FFXIV Channel Fixer

* Fixed undo crash when reverting Channel Fixer operations
* Restored Tier 3 guitar track renaming with reliable data source
* Added Tier 2 event cleanup (remove CC, PitchBend, etc.; keep Text/lyrics)
* Context menu "Move to Channel" now shows instrument names
* 4 bug fixes from v1.1.8 regression + 2 improvements

<details>
<summary>Full Changelog</summary>

### Fixed
* **Undo crash after Channel Fixer** - v1.1.8 introduced `toProtocol=false` as a performance optimization for bulk operations, but this caused the Protocol undo system to record an empty step (discarded by `endAction`). Undoing past the Channel Fixer operation crashed because no undo entry existed and deleted events left dangling pointers. Reverted to `toProtocol=true` (default) so all changes are properly recorded; removed `delete ev` on removed Program Changes since the Protocol system keeps events alive for undo
* **Tier 3 guitar track renaming restored** - v1.1.8.0 removed all Tier 3 renaming as a workaround for unreliable `chToVariant` data. Now that `guitarChannelMap` is built from `assignedChannel()` (the v1.1.8.0 fix), the reverse-map is reliable again. Tier 3 now detects when a guitar track's first note is on a different variant's channel and renames accordingly (e.g. Overdriven track with first note on Distortion channel → renamed to PowerChords)
* **Tier 3 crash / wrong channel on first run after Tier 2** - (carried forward from v1.1.8.0) Uses `track->assignedChannel()` as sole source of truth
* **Free channel reservation Tier 2 only** - (carried forward from v1.1.8.0)

### Added
* **Tier 2 event cleanup** - Tier 2 (Rebuild) now removes non-essential MIDI events (ControlChange, PitchBend, ChannelPressure, KeyPressure, SysEx, etc.) from all channels. FFXIV performance mode doesn't use these events. Text events (lyrics) and notes are preserved
* **Context menu channel names** - Right-click "Move to Channel" submenu now shows instrument names (e.g. `0: Piano`, `1: ElectricGuitarOverdriven`) matching the toolbar channel menus, instead of bare channel numbers

### Technical Notes
* **Undo root cause:** `toProtocol=false` prevents `MidiChannel::removeEvent`/`MidiEvent::moveToChannel` from calling `protocol(copy, this)`, so `startNewAction/endAction` recorded 0 items and silently discarded the step
* **Files modified:** `src/ai/FFXIVChannelFixer.cpp` (undo fix, rename restoration, event cleanup), `src/gui/MatrixWidget.cpp` (channel names in context menu)

</details>

---

## [1.1.8] - 2026-04-06 - Mewo Feature Sync

> *Cherry-picking the best upstream features: context menus, note presets, timeline markers, chord detection, MML import, drum presets, and a whole lotta polish.*

* Right-click context menu, note duration presets, smooth playback scrolling
* Timeline markers (CC/PC/Text), status bar with chord detection
* MML importer (.mml/.3mle), drum kit presets, DLS SoundFont support
* 7 bug fixes · 3 UI changes · Cherry-picked 16 features from Mewo upstream

<details>
<summary>Full Changelog</summary>

### Added
* **Right-Click Context Menu** - right-click on selected events in the piano roll for quick access to Quantize, Copy, Delete, Transpose, Move to Track/Channel, Scale, and Legato operations. Plain right-click opens the menu; Ctrl+Right-Click still creates notes
* **Note Duration Presets** - when the pencil tool is active, select a fixed note duration (whole, half, quarter, 8th, 16th, 32nd) from the toolbar with keyboard shortcuts (1-6). Shows a semi-transparent ghost preview on hover before clicking
* **Smooth Playback Scrolling** - playback cursor now smoothly scrolls the viewport instead of jumping by screen-widths. Toggle in Settings → Appearance or Additional Midi Settings
* **Timeline Markers** - visual CC, Program Change, and Text/Marker event indicators on the timeline:
  - Dashed vertical lines through the note area with event-colored markers
  - Dedicated 16px marker row below the ruler with labeled badges (PC0, CC7, lyrics, etc.)
  - Toggleable per type in Settings → Appearance
  - Color by Track or by Channel mode
* **Status Bar with Chord Detection** - bottom status bar showing selected note info, chord analysis (major/minor/7th/dim/aug/sus), tick position, and event count. Togglable in Settings → System & Performance
* **MML Importer** - import Music Macro Language (.mml/.3mle) text files as MIDI. Supports 3MLE format used by FFXIV bard performers with multi-track channels, tempo, octave, note length, volume, and program change commands
* **DrumKit Preset Mapping** - Split Channels dialog now includes a "Drum Kit Preset" dropdown for channel 9 with 17 standard GM drum kits (Standard, Room, Power, Electronic, etc.) that auto-insert the correct Program Change event
* **DLS SoundFont Support** - file dialog now accepts `.dls` (Downloadable Sound) files alongside `.sf2`/`.sf3`

### Fixed
* **Null-byte text event truncation** - MIDI text events containing `\0` null bytes no longer truncate or show `[]` boxes in the UI
* **SizeChangeTool improvements** - resize handle behavior refined for more precise note length editing
* **Measure numbers shifting with markers** - measure numbers now use a fixed Y position (`textY = 41`) so they don't jump when the timeline marker bar appears/disappears
* **TrackList/ChannelList stale toolbar colors** - added `refreshColors()` methods that properly update toolbar palettes on theme change, instead of just repainting
* **FFXIVChannelFixer memory leak** - Program Change events removed during channel fixing are now properly `delete`d after removal from the channel
* **FFXIVChannelFixer bulk operation performance** - `moveToChannel()` and `removeEvent()` now accept a `toProtocol` parameter; Channel Fixer passes `false` to skip hundreds of individual undo entries during batch operations
* **Appearance Settings UI** - collapsible Channel/Track Colors sections now use clickable arrow buttons (▶/▼) instead of checkboxes, readable in all themes. Settings panel wrapped in QScrollArea

### Changed
* **Timeline layout** - separate `MarkerArea` rect for the 16px marker row below the 50px ruler; cleaner hit-testing separation
* **Full-height vertical divider** - the divider between piano/header area and the note area now extends from top to bottom of the widget
* **Removed bottom/right border lines** - cleaner look without redundant edge borders on the piano roll
* Version bump to 1.1.8

### Technical Notes
* **Mewo upstream sync:** Cherry-picked 16 features/fixes from Meowchestra/MidiEditor commits `28eb14c..5080ff3` (62 commits after fork-point `25ebba3`)
* **New files:** `src/gui/ChordDetector.h`, `src/gui/StatusBarSettingsWidget.h/cpp`, `src/gui/SplitChannelsDialog.h/cpp`, `src/midi/DrumKitPreset.h/cpp`, `src/converter/MML/ThreeMleParser.h/cpp`, `src/converter/MML/MmlConverter.h/cpp`
* **Core modifications:** `MatrixWidget.h/cpp` (context menu, smooth scroll, marker bar, MarkerArea), `MainWindow.h/cpp` (status bar, duration presets, MML import), `Appearance.h/cpp` (marker settings, refreshColors), `MidiEvent.h/cpp` + `OnEvent.h/cpp` + `MidiChannel.h/cpp` (`toProtocol` parameter), `FFXIVChannelFixer.cpp` (leak fix + toProtocol), `TrackListWidget.h/cpp` + `ChannelListWidget.h/cpp` (refreshColors), `AppearanceSettingsWidget.cpp` (collapsible arrows, scrollable layout)

</details>

---

## [1.1.7] - 2026-04-05 - The Totally Unnecessary Glow Up

> *Adding Dark/Light Mode and a totally useless but cool MIDI Visualizer.*

* 7 dark/light QSS themes (Dark, Light, Sakura, AMOLED, Material Dark, System, Classic)
* Real-time 16-channel MIDI Visualizer in the toolbar
* 10 note bar color presets, Sakura piano keys, dark title bar (Windows)
* Dark mode icon adjustment, checkbox visibility fix
* 2 bug fixes · Theme restart mechanism

<details>
<summary>Full Changelog</summary>

### Added
* **Dark & Light QSS Themes** - full application theming with seven modes:
  - **Dark** - deep blue-black palette (`#0d1117` bg, `#58a6ff` accent) for late-night editing sessions
  - **Light** - clean white palette (`#ffffff` bg, `#0969da` accent) for daytime use
  - **Sakura** - light cherry blossom theme (`#fff5f8` bg, `#db7093` accents) with slightly pink piano keys
  - **AMOLED** - pure black `#000000` backgrounds with orange `#e67e22` accents, optimized for OLED screens
  - **Material Dark** - charcoal `#1e1d23` backgrounds with teal `#04b97f` accents, Material Design aesthetic
  - **System** - auto-detects your OS dark/light preference
  - **Classic** - original system-native look, unchanged
  - Theme selector in Settings → Appearance
  - All standard Qt widgets styled: toolbars, lists, scrollbars, checkboxes, dialogs, menus
  - Custom-painted widgets (piano roll, velocity, misc) auto-adapt via `Appearance` color methods
* **Dark Title Bar (Windows)** - native Windows dark title bar using DWM API (`DWMWA_USE_IMMERSIVE_DARK_MODE`), applies to all windows and dialogs automatically
* **Theme Change Restart** - changing themes triggers app restart with confirmation dialog; reopens Settings → Appearance tab automatically via `--open-settings` CLI flag
* **MIDI Visualizer** - real-time 16-channel equalizer bars in the toolbar:
  - One bar per MIDI channel, green-to-blue color interpolation based on velocity
  - Smooth decay animation at ~30fps
  - Thread-safe: reads atomic `channelActivity` values written by the player thread
  - Polls `MidiPlayer::isPlaying()` directly - resilient to signal connection breaks
  - Togglable via Customize Toolbar settings
  - Custom `midi_visualizer.png` icon with dark mode auto-inversion
* **Note Bar Color Presets** - 10 one-click channel color schemes in Settings → Appearance:
  - Default, Rainbow, Neon, Fire, Ocean, Pastel, Sakura, AMOLED, Emerald, Punk
  - Preset selection persisted across sessions
* **Sakura piano keys** - white keys tinted lavender blush (`#FFF0F5`), black keys dark rose (`#502837`), with matching hover/selected/highlight states
* **Toolbar icon dark mode adjustment** - black toolbar icons automatically recolored to light gray in dark themes for visibility (colored icons like FFXIV Fix, Explode Chords, MidiPilot preserved as-is)
* **Checkbox visibility in dark mode** - brighter borders for checkboxes in dark theme

### Fixed
* **Color preset combo always showing "Default"** - added `_colorPreset` persistence to QSettings; combo now correctly shows the saved preset when re-entering Settings
* **Piano key note labels unreadable in dark mode** - C1/C2/C3 octave labels on the piano bar changed from hardcoded `Qt::gray` to light gray (`QColor(200,200,200)`) in dark themes for readability

### Changed
* Toolbar inline styles refactored to use centralized `Appearance` helper methods for theme consistency
* Version bump to 1.1.7

### Technical Notes
* **New files:** `src/gui/themes/dark.qss`, `src/gui/themes/light.qss`, `src/gui/themes/pink.qss`, `src/gui/themes/amoled.qss`, `src/gui/themes/materialdark.qss`, `src/gui/MidiVisualizerWidget.h/cpp`, `run_environment/graphics/tool/midi_visualizer.png`
* **Core modifications:** `Appearance.h/cpp` (theme management, 7 themes, 10 color presets, piano key overrides, DWM dark title bar, icon adjustment), `AppearanceSettingsWidget.h/cpp` (theme selector + preset combo UI), `MainWindow.h/cpp` (toolbar theming, visualizer lifecycle, restart mechanism), `SettingsDialog.h/cpp` (`setCurrentTab()`), `main.cpp` (`--open-settings` CLI arg), `LayoutSettingsWidget.cpp` (visualizer in customize toolbar)
* **Visualizer lifecycle:** Widget created fresh on each toolbar rebuild via `toolbar->addWidget()` - avoids Qt `QWidgetAction` ownership bugs where `setDefaultWidget()` transfers ownership to the toolbar which destroys the widget on rebuild
* **AMOLED/Material themes inspired by:** [GTRONICK/QSS](https://github.com/GTRONICK/QSS) (MIT License) - color palettes adapted into our QSS structure

</details>

---

## [1.1.6.1] - 2026-04-04 - Bugfix: Duplicate Guitar Track Channels

* Fixed duplicate guitar variants mapped to wrong channel in Fix X|V
* Fixed Tier 3 duplicate guitar notes not migrated to shared channel

<details>
<summary>Full Changelog</summary>

### Fixed
* **Fix X|V Channels: duplicate guitar variants mapped to wrong channel** - when two or more tracks shared the same guitar variant name (e.g. two "ElectricGuitarPowerChords" tracks), the second track was assigned its own channel instead of sharing the first occurrence's channel. This caused the duplicate track to receive a wrong program (e.g. Piano on CH3 instead of Distortion Guitar). Now all tracks with the same guitar variant name share a single channel with the correct program change, in both Rebuild (Tier 2) and Preserve (Tier 3) modes
* **Fix X|V Channels Tier 3: duplicate guitar notes not migrated** - in Preserve mode, duplicate guitar tracks had their notes stranded on the original channel. Added note migration for duplicate guitar tracks to move events to the shared target channel

### Changed
* Version bump to 1.1.6.1

</details>

---

## [1.1.6] - 2026-04-04 - Guitar Pro Import (GP1-GP8)

* Native Guitar Pro import: GP1-GP8 (.gtp, .gp3, .gp4, .gp5, .gpx, .gp)
* Fixed GP3/GP4/GP5 binary parser bugs, GP6 BCFZ decompression, GP7/GP8 ZIP extraction
* GP1/GP2 legacy parser ported from TuxGuitar reference
* Explode Chords toolbar icon

<details>
<summary>Full Changelog</summary>

### Added
* **Native Guitar Pro import** - all Guitar Pro formats from 1990s DOS to 2024 are now supported:
  - **GP3 (.gp3)** - Guitar Pro 3 binary format (v3.00)
  - **GP4 (.gp4)** - Guitar Pro 4 binary format (v4.00-v4.06), adds lyrics, RSE, key signatures
  - **GP5 (.gp5)** - Guitar Pro 5 binary format (v5.00-v5.10), adds RSE2, extended note effects
  - **GP6/GPX (.gpx)** - Guitar Pro 6 BCFZ-compressed GPIF XML
  - **GP7/GP8 (.gp)** - Guitar Pro 7/8 ZIP-packaged GPIF XML
  - **GP1 (.gtp)** - Guitar Pro 1 legacy DOS format (v1.0-v1.04, French header "GUITARE")
  - **GP2 (.gtp)** - Guitar Pro 2 legacy DOS format (v2.20-v2.21), adds triplet feel, repeat markers, capo
  - Header-based format detection - works even with misnamed file extensions
* **GP3/GP4/GP5 binary parser fixes** (Phase 16.1) - the upstream Meowchestra fork contained an unfinished Guitar Pro parser skeleton that failed on every real-world file. Fixed:
  - Added missing `Gp5Parser::readNoteEffects()` override for GP5-specific effect flags
  - Fixed field ordering in `readNote()` (`accentuatedNote`/`ghostNote` flags)
  - Added EOF boundary checking to prevent crashes on truncated files
* **GP6 BCFZ decompression rewrite** (Phase 16.2) - upstream used zlib `inflate()` on BCFZ data which is completely wrong (BCFZ is a custom bit-level LZ77 algorithm, not zlib/DEFLATE). Rewrote `decompressGPX()` with the correct algorithm, ported from C# BardMusicPlayer/LightAmp source code
* **GP7/GP8 ZIP extraction rewrite** (Phase 16.3) - upstream parsed local file headers which have unreliable sizes when ZIP data descriptors are present. Rewrote to parse the **central directory** from the end of the file for correct entry sizes
* **GPIF XML node lookup fix** (Phase 16.4) - `getSubnodeByName()` could find nested elements (e.g. `<Bars>` inside `<MasterBar>`) before the top-level collection, causing silent data loss. All lookups now use `directOnly=true`
* **GP1/GP2 legacy parser** (Phase 16.6) - new `Gp12Parser` classes ported from TuxGuitar's `GP1InputStream.java` / `GP2InputStream.java` reference implementation
* **Explode Chords to Tracks icon** - toolbar icon added for the Explode Chords tool

### Changed
* Version bump to 1.1.6

### Technical Notes
* **Origin:** Meowchestra/MidiEditor upstream contained a non-functional Guitar Pro parser (`src/converter/GuitarPro/`) with basic structure for GP3-GP7. Binary parsers had field-ordering bugs, BCFZ used the wrong algorithm, ZIP extraction failed on data descriptors, XML lookups returned wrong elements. All bugs were fixed, GP1/GP2 support was added from scratch.
* **Architecture:** Three parser families - binary (`Gp345Parser` inheritance chain), XML (`Gp678Parser` with BCFZ/ZIP decompression), and legacy (`Gp12Parser` inheritance chain). All share `GpImporter` as entry point with header-based detection.
* **Tested formats:** GP1 (You've Got Something There.gtp, 8 tracks/12 measures), GP3 (U2 - Lemon.gp3, 9/199), GP4 (Sakuran.gp4, 5/137), GP5 (Flogging-Molly.gp5, 5/74), GP6 (Sweet Child O Mine.gpx, 6/180), GP7 (The Mirror.gp, 6/147)

</details>

---

## [1.1.5] - 2026-03-31 - Auto-Updater

* Seamless in-app auto-updater from GitHub Releases (Update Now / After Exit / Download / Skip)
* Self-update: renames running EXE, extracts new, restarts - no installer needed
* Fixed MidiPilot chat Ctrl+C copy and context menu styling

<details>
<summary>Full Changelog</summary>

### Added
* **Auto-Updater** - seamless in-app update directly from GitHub Releases:
  - **Update Now**: downloads ZIP, saves your work, replaces the EXE in-place, and restarts automatically - your open MIDI file is reopened after restart
  - **After Exit**: downloads ZIP in the background, applies the update when you close the application
  - **Download Manual**: opens the GitHub release page in your browser for manual download
  - **Skip**: dismisses the update notification
  - Progress dialog with download size and percentage
  - Self-update approach: renames running EXE to `.bak`, extracts new files, launches new EXE - no external batch file or installer needed
  - Old `.bak` files are automatically cleaned up on next startup
* **Manual: Auto-Update section** updated with screenshots (Update dialog, Progress bar, Scheduled confirmation)

### Fixed
* **MidiPilot chat: Ctrl+C copy** - selected text in chat bubbles can now be copied with Ctrl+C (previously only right-click → Copy worked)
* **MidiPilot chat: context menu** - replaced the unstyled default system context menu with a compact dark-themed menu (Copy / Select All) that matches the application style

### Changed
* Feature table: "Auto-Update Checker" renamed to "Auto-Updater" reflecting the new in-app update capability
* Version bump to 1.1.5

</details>

---

## [1.1.4.1] - 2026-03-30 - Chat UX Fix

* Fixed MidiPilot chat Ctrl+C copy and styled context menu

<details>
<summary>Full Changelog</summary>

### Fixed
* **MidiPilot chat: Ctrl+C copy** - selected text in chat bubbles can now be copied with Ctrl+C (previously only right-click → Copy worked)
* **MidiPilot chat: context menu** - replaced the unstyled default system context menu with a compact dark-themed menu (Copy / Select All) that matches the application style

### Changed
* Version bump to 1.1.4.1

</details>

---

## [1.1.4] - 2026-03-29 - Split Channels to Tracks

* Split single-track multi-channel MIDI into one track per instrument
* Preview dialog with GM instrument names, auto-naming, drum track option
* Single undo action, toolbar migration for existing users

<details>
<summary>Full Changelog</summary>

### Added
* **Split Channels to Tracks** - convert single-track multi-channel GM MIDI files into one track per instrument:
  - Toolbar button + menu entry under Tools → Split Channels to Tracks (Ctrl+Shift+E)
  - Preview dialog showing all active channels with GM instrument names and note counts
  - Auto-names tracks from GM Program Change events (e.g. "Synth Bass 1", "Vibraphone", "Drums")
  - Option to keep Channel 9 (Drums) on the original track
  - Option to remove empty source track after split (preserves meta events automatically)
  - Configurable track insertion position (after source or at end)
  - Entire operation wrapped in a single undo action
  - Toolbar migration code ensures button appears for existing users with saved toolbar settings
* **Manual: Split Channels to Tracks page** added with screenshots and animated GIF

### Changed
* Version bump to 1.1.4

</details>

---

## [1.1.3.1] - 2026-03-29 - Auto-Save

* Auto-save with sidecar `.autosave` backups after configurable idle period
* Crash recovery for untitled documents, orphaned backup detection
* Configurable interval (30-600s), toggle in Settings → System & Performance

<details>
<summary>Full Changelog</summary>

### Added
* **Auto-Save** - automatic backup saves to prevent data loss during editing:
  - Saves a sidecar backup (`.autosave`) alongside your file after a configurable idle period
  - Untitled (never-saved) documents are backed up to `AppData/MidiEditor AI/autosave/`
  - Original file is never overwritten - the backup is a separate `.autosave` file
  - On next open, if a newer autosave backup exists, offers to recover it
  - On startup, checks for orphaned untitled backups from crashes and offers recovery
  - Backup is automatically deleted on normal save or clean exit
  - Auto-save events appear in the Protocol (undo history) panel as "Auto-saved" markers
* **Auto-Save settings** in Settings → System & Performance:
  - Enable/disable auto-save (default: enabled)
  - Configurable idle interval from 30 to 600 seconds (default: 120 sec)
* **Manual: Auto-Save section** added to MidiPilot documentation page with screenshot

### Changed
* Version bump to 1.1.3.1

</details>

---

## [1.1.3] - 2026-03-28 - Prompt Architecture v2, Crash Fix & Provider Selector

* Provider selector in MidiPilot footer (OpenAI / OpenRouter / Gemini / Custom)
* Prompt v2: priority rules, validation block, timing reference, truncation fallback
* Fixed crash on New File during playback (use-after-free)

<details>
<summary>Full Changelog</summary>

### Added
* **Provider selector in MidiPilot footer** - switch between OpenAI, OpenRouter, Gemini, and Custom directly in the chat panel without opening Settings. Automatically swaps API key, base URL, and model list per provider
* **Prompt: Priority Rule (Phase 12.1)** - mode-specific prompts (e.g. FFXIV) now explicitly override general rules, eliminating the #1 source of FFXIV agent errors (inserting `program_change` when the mode says not to)
* **Prompt: Final Validation Block (Phase 12.2)** - compact checklist appended to system prompts that the LLM reviews before responding (field requirements, value ranges, FFXIV constraints)
* **Prompt: Timing Reference (Phase 12.3)** - explicit note duration formulas (quarter = ticksPerQuarter, eighth = ticksPerQuarter/2, etc.) so LLMs no longer miscalculate rhythms
* **Prompt: Truncation Fallback (Phase 12.4)** - instruction to produce the smallest complete musically coherent version instead of truncated output when a request is too large
* **Prompt: Schema unification (Phase 12.6)** - Simple mode prompt now always requires the `actions[]` array format, reducing ambiguity (parser still accepts single-action format for backward compat)
* **Agent mode: Invalid event feedback (Phase 12.5)** - `deserialize()` now collects validation errors and returns them in the tool result (`skippedErrors` array), allowing the LLM to self-correct in subsequent tool calls instead of silently losing events

### Fixed
* **Crash: New File during playback** - `newFile()` now stops playback before replacing the MIDI file, and `MidiPlayer::stop()` waits for the player thread to finish (`wait()`), preventing a use-after-free crash when the old file was deleted while `PlayerThread` still accessed it on a separate thread

### Changed
* Removed unused `tsEvents` variable in `EditorContext::captureKeySignature()` (Phase 12.7)
* Version bump to 1.1.3

</details>

---

## [1.1.2.2] - 2026-03-28 - Manual Update: Prompt Examples & CI

* Prompt Examples with screenshots and downloadable MIDI files
* Fixed broken download links, stray `n` artifact, navbar overflow
* CI dependency bumps (GitHub Actions v6/v7)

<details>
<summary>Full Changelog</summary>

### Added
* **Prompt Examples: screenshots & MIDI downloads** - every prompt section (Composing, Editing, Harmony, Arrangement) now includes result screenshots and downloadable MIDI files
* **New manual assets** - `manual/midi/` and `manual/wav/` directories for hosting example files locally on GitHub Pages

### Fixed
* **Broken download links** - MIDI/WAV links in Prompt Examples pointed to non-existent `../examples/` path (404); now link to `midi/` and `wav/` within the manual
* **Stray `` `n `` artifact** in 15 HTML pages - a PowerShell newline literal was rendered as visible text in the navbar
* **Navbar overflow** - reduced font size, gap, and disabled wrapping so all 12 links fit in a single row

### Changed
* README: documentation link now points to the manual index instead of directly to the MidiPilot page
* CI: bumped GitHub Actions dependencies (checkout v6, upload-artifact v7, configure-pages v6, upload-pages-artifact v4, deploy-pages v5)

</details>

---

## [1.1.2.1] - 2026-03-26 - Hotfix: SoundFont Persistence & CI Fix

* Fixed SoundFont stack lost when switching MIDI output
* Fixed CI/Release FluidSynth download 404

<details>
<summary>Full Changelog</summary>

### Fixed
* **SoundFont stack lost when switching MIDI output** - switching from FluidSynth to another output (e.g. Microsoft GS Wavetable) and back no longer loses loaded SoundFonts; the engine now preserves font paths across shutdown/reinitialize cycles
* **CI/Release workflow: FluidSynth download 404** - updated FluidSynth v2.5.2 asset URL to match upstream's renamed zip (`fluidsynth-v2.5.2-…` instead of `fluidsynth-2.5.2-…`)

</details>

---

## [1.1.2] - 2026-03-26 - FluidSynth & FFXIV SoundFont Mode

* Built-in FluidSynth synthesizer with SoundFont stack management
* FFXIV SoundFont Mode: melodic channels + per-note drum program injection
* Velocity normalization in Fix X|V Channels (all notes → 127)
* Version in title bar, DLS support, SoundFont download dialog
* 2 bug fixes (guitar channel migration, transpose dialog)

<details>
<summary>Full Changelog</summary>

### Added
* **Built-in FluidSynth synthesizer** (upstream merge from [Meowchestra/MidiEditor](https://github.com/Meowchestra/MidiEditor)) - no external softsynth needed. Select *FluidSynth (Built-in Synthesizer)* as MIDI output and load any SF2/SF3 SoundFont directly in Settings
* **SoundFont stack management** (upstream) - load multiple SoundFonts with drag-and-drop priority ordering; highest-priority font is checked first for presets
* **SoundFont download dialog** (upstream) - one-click download of recommended SoundFonts (General MIDI, FFXIV) from within the application
* **FFXIV SoundFont Mode** - single toggle in FluidSynth settings that:
  - Sets all 16 MIDI channels to melodic (bank 0) for FFXIV SoundFonts where percussion uses melodic presets
  - Injects per-note program changes on CH9 based on track name, so each drum instrument (Snare Drum, Bass Drum, Cymbal, Bongo, Timpani) plays with the correct SoundFont preset - no MIDI file modification needed
* **Velocity normalization** in Fix X|V Channels - Tier 2 (Rebuild) and Tier 3 (Preserve) now set all NoteOn velocities to 127 (max), since FFXIV performance has no dynamics
* **Manual: SoundFont & FluidSynth page** - new documentation section covering built-in synth setup, SoundFont management, FFXIV SoundFont Mode, and audio settings
* **Version in title bar** - application window title now shows `MidiEditor AI v1.1.2` (with version number) on startup, file open, save, and new document

### Fixed
* **Fix X|V Channels Rebuild mode: guitar notes stuck on wrong channel** - removed an incorrect guitar-channel exemption that prevented notes from being moved to their target channel when the source channel belonged to another guitar variant (e.g., Track 5 PowerChords notes stayed on CH1 instead of moving to CH5)
* **Transpose dialog button order** - swapped Cancel/Accept buttons back to original MidiEditor layout (Cancel left, Accept right) to match muscle memory from the original editor

### Changed
* **Fix X|V Channels** - "All Channels Melodic (FFXIV)" checkbox renamed to **"FFXIV SoundFont Mode"** with updated tooltip explaining both melodic channels and drum program injection
* **Fix X|V Channels result dialog** - now shows velocity normalization count (🔊 Normalized X note velocity(ies) to 127)
* **Fix X|V Channels tier descriptions** - both Rebuild and Preserve modes now list velocity normalization as a bullet point
* Manual: updated Fix X|V Channels page with new screenshots and velocity normalization info
* README: added FluidSynth / SoundFont section and updated Features table
* Version bump to 1.1.2

</details>

---

## [1.1.1] - 2026-03-25 - Upstream merge

* Metronome rewrite: GM drum notes instead of WAV files
* Removed Qt6::Multimedia and Qt6::Xml dependencies
* Plugin path fix, rtmidi updated

<details>
<summary>Full Changelog</summary>

### Changed
* **Metronome rewrite** - replaced `QSoundEffect` audio playback with General MIDI drum notes on Channel 10 (High/Low Wood Block). No more WAV file dependency, works through the connected MIDI output device. Downbeats and regular beats now use distinct drum sounds
* **Metronome timing** - all PlayerThread→Metronome signal connections now use `Qt::DirectConnection` for tighter timing in the audio thread
* **Removed Qt6::Multimedia and Qt6::Xml** dependencies - fewer Qt modules required, smaller deployment footprint
* **Plugin path fix** - `QCoreApplication::addLibraryPath(appDir + "/plugins")` added before QApplication construction; windeployqt now deploys to `plugins/` subdirectory for reliable Qt plugin discovery
* **rtmidi updated** - submodule bumped to latest upstream (`a3233c2`)
* Version bump to 1.1.1

### Removed
* Metronome WAV/MP3 audio files (no longer needed - metronome clicks via MIDI)
* Qt6::Xml and Qt6::Multimedia from build dependencies

</details>

---

## [1.1.0] - 2026-03-25

* Fix X|V Channels: one-click deterministic FFXIV channel fixer
* 5-step algorithm with Rebuild/Preserve modes, guitar variant channels
* Rich result summary, progress dialog, single undo action
* Fixed QSettings mismatch, stale channel menus

<details>
<summary>Full Changelog</summary>

### Added
* **Fix X|V Channels** - one-click deterministic FFXIV channel fixer (no AI call needed):
  - Toolbar button + menu entry under Tools → Fix X|V Channels
  - 5-step algorithm: Analyze → Clean all program_change → Migrate channels → Program mapping → Report
  - Guitar tracks automatically get 5 channels for variant switching (Clean, Muted, Overdriven, PowerChords, Special)
  - **Confirmation dialog** with two modes: Rebuild (Full Reassignment) or Preserve (Minimal Changes), auto-detected based on file analysis
  - **Rich result summary** - HTML-formatted info panel showing channel mapping table, removed/inserted program changes, track renames, and undo hint
  - **Progress dialog** - shows percentage and phase description during channel fix to prevent apparent UI freeze on large files
  - Entire operation wrapped in a single undo action
* `FFXIVChannelFixer` class - static deterministic fixer delegated from `setup_channel_pattern` tool
* Toolbar migration code ensures Fix X|V button appears for existing users

### Fixed
* **QSettings constructor mismatch** - FFXIV tools (`setup_channel_pattern`, `validate_ffxiv`, `convert_drums_ffxiv`) were never sent to the LLM because `ToolDefinitions` read from a different registry path than `MidiPilotWidget` wrote to. Both now use `QSettings("MidiEditor", "NONE")`
* **Stale channel menus** - "Move events to channel" and similar channel context menus now refresh after Fix X|V Channels (added `updateChannelMenu()` to `updateAll()`)

### Changed
* **Fix X|V Channels dialog** - removed redundant Tier 1 (Abort) option; Abort button already cancels. Tier labels simplified to "Rebuild (Full Reassignment)" and "Preserve (Minimal Changes)" without tier numbers
* **Fix X|V Channels result** - replaced debug text popup with structured HTML info log showing success status, channel mapping table, program change stats, and track renames
* FFXIV system prompts simplified - removed verbose channel/program tables, now instructs the LLM to call `setup_channel_pattern` once
* UI label renamed from "Fix FFXIV Channels" to "Fix X|V Channels" across all dialogs and menus
* README: added Fix X|V Channels to Features table, FFXIV constraint table, and Tools reference
* Manual: new Fix X|V Channels section in MidiPilot page with before/after screenshots and animated GIF
* Manual: new Fix X|V Channels entry in Tools Menu page
* Manual: separate Rebuild and Preserve GIF animations replacing single animation
* **Version single source of truth** - `setApplicationVersion()` now reads from CMake define `MIDIEDITOR_RELEASE_VERSION_STRING_DEF` instead of a hardcoded string. Only update version in `CMakeLists.txt` line 3
* Version bump to 1.1.0

</details>

---

## [1.0.2] - 2026-03-24

* FFXIV Bard Mode system prompts rewritten for better LLM compliance

<details>
<summary>Full Changelog</summary>

### Changed
* FFXIV Bard Mode system prompts rewritten for better LLM compliance:
  - Strict 8-track maximum enforced in both full and compact prompts
  - Clear Track→Channel mapping (T0→CH0, T1→CH1, etc.; drums share CH9)
  - Concrete 8-track Octett example with guitar switch channels
  - All tracks must include program_change events for ALL used channels at tick 0
  - Guitar switches clarified: 5 variants share channels, no extra tracks needed
  - Track name determines instrument - channels are cosmetic except for guitar switches
  - Drum tracks ordered at end (highest track indices)
* Version bump to 1.0.2

</details>

---

## [1.0.1] - 2026-03-24

* Manual: Prompt Examples page with screenshots, MIDI downloads, demo videos
* New Chat button redesign + confirmation dialog
* FFXIV example prompts improved

<details>
<summary>Full Changelog</summary>

### Changed
* New Chat button: replaced ambiguous ➕ icon with a dedicated "message-plus" icon for clarity
* New Chat now shows a confirmation dialog when conversation history exists
* Manual: added Prompt Examples page with real-world prompts, screenshots, and demo videos
* Manual: added API Log documentation to MidiPilot page
* Manual: added navigation links on all pages for Prompt Examples
* MidiPilot page hero image updated to animated Agent Run GIF
* Manual: added lo-fi hip hop example files (MIDI + WAV) as downloadable examples
* FFXIV example prompts improved: removed redundant MidiBard2 references and over-specified constraints
* YouTube demo videos embedded on Prompt Examples page (4 videos: full agent run, audio preview, guitar solo, harmony)
* Version bump to 1.0.1

</details>

---

## [1.0.0] - 2026-03-20

* **MidiPilot AI Assistant** - integrated chat panel with Agent Mode (13 tools), Simple Mode, FFXIV Bard Mode
* Multi-provider support (OpenAI, Gemini, OpenRouter, Ollama, etc.), token tracking, editable system prompts
* FFXIV Validation tool, GM Drum Conversion tool, API logging, reasoning display
* Rebranded to MidiEditor AI with CI/CD, GitHub Pages manual
* Based on Meowchestra/MidiEditor v4.3.1 (all upstream features included)

<details>
<summary>Full Changelog</summary>

### MidiPilot AI Assistant (New)
* **MidiPilot** - integrated AI chat panel for composing, editing, and transforming MIDI
* **Agent Mode** - multi-step autonomous AI with 13 tool functions (create tracks, insert/replace/delete events, set tempo, transpose, etc.)
* **Simple Mode** - single-step AI for quick edits with lower token usage
* **FFXIV Bard Mode** - toggle for Final Fantasy XIV performance constraints (C3-C6 range, monophonic, 8-track limit, instrument validation)
* **FFXIV Validation tool** - checks and auto-fixes MIDI files for FFXIV compliance
* **GM Drum Conversion tool** - splits GM drum tracks into separate FFXIV tonal drum tracks
* **Multi-Provider Support** - OpenAI, Google Gemini, OpenRouter, Groq, Ollama, LM Studio, or any custom OpenAI-compatible endpoint
* **Token Usage Tracking** - displays per-request and session token counts in the status bar
* **Editable System Prompts** - customize AI behavior via JSON file or built-in editor dialog
* **API Logging** - all API requests/responses logged to `midipilot_api.log` for debugging
* **Reasoning Display** - shows AI thinking/reasoning tokens in a collapsible section

### App & Infrastructure
* Rebranded from MeowMidiEditor to **MidiEditor AI**
* About dialog credits full upstream chain (Markus Schwenk → ProMidEdit → Meowchestra → MidiEditor AI)
* Update checker redirected to `happytunesai/MidiEditor_AI` releases
* GitHub Actions CI/CD: automated build on push + release workflow on tag
* GitHub Pages manual/wiki deployed automatically
* Dark-themed manual with MidiPilot documentation, screenshots, and getting started guide

### Based On
* [Meowchestra/MidiEditor](https://github.com/Meowchestra/MidiEditor) v4.3.1 - all upstream features included:
  - Strummer tool, Glue tool, Scissors tool, Delete Overlaps tool
  - Explode Chords to Tracks, Convert Pitch Bends
  - Shared Clipboard (cross-instance copy/paste)
  - Custom keybinds, drag & drop track reordering
  - Windows dark mode, customizable toolbar
  - Hardware-accelerated rendering, Qt 6.5.3
  - Vertical out/in updated to ``shift`` + ``-/=`` to match Qt vertical mouse scrolling on shift.
  - Scroll multiplier with ``ctrl`` + ``shift`` + ``mousewheel``. Default zoom now only scrolls 1 line at a time.
  - Full reset view with ``ctrl`` + ``shift`` + ``backspace`` and updated zoom reset to ``ctrl`` + ``backspace``.
* Numerous fixes such as sustain notes disappearing if the start & end times were outside the view, sustains partially outside the view visually clipping the note length when dragged back into view, dead scrolls when zoomed in too far, cancelling color selection setting color black instead of properly cancelling, opacity not applying to custom colors set after opacity adjustment, and more.

</details>

## [4.0.0] - 2025-07-22
<details>
<summary>Summary</summary>

Substantially updated MidiEditor that doesn't have as many memory leaks. Numerous changes and improvements made prior to v4.0, pre-changelog.

Some notable features:

* Support for all 3 main strip styling people may want. By keys, alternating, and by octave (c).
* Added an option to highlight c3/c6 range lines so you can more easily tell if notes are outside the range.
* You can quickly transpose notes up/down octaves by selecting them and then ``shift + up/down``.
* You can quickly update note on/off tick duration times by selecting notes and then holding ``ctrl + drag left/right edge``
* You can quickly move events to a different track by ``shift + #``
* You can lock position movement when dragging notes around while holding ``shift`` to go up/down or ``alt`` to go left/right.
* Support for different application styles if you have a specific preference.

Most noticeably should no longer see the app go to 1gb+ when making major edits such as bulk deleting and undoing over and over. Should be a bit more lightweight with less spikes overall from optimizations / qt6. Also less crashing when loading rare malformed midis / long track names.

Plus other improvements from various forks and imported changes to be discovered.

</details>
