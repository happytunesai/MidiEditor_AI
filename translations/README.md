# Interface languages

MidiEditor AI uses Qt's own translation system. Every text the editor shows
goes through `tr()`; the texts of one language live in one `.ts` file in this
folder. English is built into the editor. Every other language is optional for
a user: the editor downloads it on demand (Settings > Appearance >
Languages...), or a user puts the compiled file into the editor's `languages`
folder by hand. The release package itself carries English only.

## The files

| File | What it is |
|------|------------|
| `midieditor_en.ts` | The source catalog: every text of the editor in English. It is the reference of what exists - the check compares every translation against it - and is never translated or compiled. |
| `midieditor_<locale>.ts` | One language, e.g. `midieditor_de.ts`, `midieditor_pt_BR.ts`, `midieditor_zh_CN.ts`. |
| `english_plurals.ts` | The English singular and plural form of every text with a count (`%n`): the source `%n note(s)` reads `%n note` / `%n notes`. Compiled into the editor; not a language for translators (see "Texts with a count" below). |

A `.ts` file is XML: each `<message>` holds the English `<source>`, sometimes a
`<comment>` that tells two equal English texts apart, and the `<translation>`,
grouped by `<context>` (the part of the editor the text belongs to). Edit it
with Qt Linguist (`linguist.exe`, part of Qt) or any text editor that keeps the
file UTF-8.

The locale in the name is the language in lower case (two or three letters),
optionally a script (`Latn`) and a territory in upper case or a three-digit
region: `de`, `pt_BR`, `zh_CN`, `sr_Latn_RS`, `es_419`.

## Starting a language

```
python scripts/update_translations.py --add de
```

The script runs Qt's `lupdate` over `src/` and writes `translations/midieditor_de.ts`
with every text as unfinished. `lupdate` is found through `--lupdate <path>`, the
`QT_DIR` environment variable (`QT_DIR/bin/lupdate`), a configured `build/`
folder (its CMake cache) or `PATH`. The same, by hand:

```
lupdate src -locations none -source-language en -target-language de -ts translations/midieditor_de.ts
```

Without Qt, copy `midieditor_en.ts` to `midieditor_<locale>.ts` and set the
`language` attribute of `<TS>` to the locale - the check accepts that file as a
start.

`-locations none` keeps file names and line numbers out of the file, so a
change in the code does not touch every language file.

## When the editor changes

```
python scripts/update_translations.py
```

brings the source catalog and every language file up to date with the sources:
new texts appear as unfinished (shown in English until they are translated),
texts that left the sources stay as "vanished" so their translation is not
lost. `--no-obsolete` removes them. By hand, for one file:

```
lupdate src -locations none -source-language en -ts translations/midieditor_de.ts
```

## Texts with a count

A text with a number of things is one text with `%n` and a count, never two
texts chosen in code: `tr("%n note(s) selected", nullptr, count)` or
`UiText::translate("Context", "%n note(s) selected", nullptr, count)`. A
translation gives one form per plural form of its language (German two, Polish
three, Chinese one); Qt picks the form by the count. A sentence with two counts
puts each counted noun phrase into a text of its own and inserts them with
`%1` / `%2` into the sentence.

English needs its forms too: `english_plurals.ts` holds, for every text with
`%n` in the catalog, the singular and the plural (`%n note selected`,
`%n notes selected`). The build compiles it into the executable (resource
`:/i18n/english_plurals.qm`); the editor installs it below the chosen language,
so a text a language does not have falls back to correct English, and
`UiText::english()` (the AI, logs, files) reads it directly. The update script
keeps the file in step with the catalog: a new text with `%n` gets a draft made
from the source (`(s)`, `(es)`, `y(ies)` resolved), marked unfinished - check
the wording (a verb that follows the count: `%n file was` / `%n files were`)
and remove `type="unfinished"`. The check reports every text with a count that
has no finished forms there.

## The rules the check enforces

```
python scripts/check_translations.py                         every file in translations/
python scripts/check_translations.py translations/midieditor_de.ts
```

One line per problem (file, context, source text, what is wrong), then a
summary per file. Every rule, why it exists, and an example:

| Rule | Why | Example of a problem |
|------|-----|----------------------|
| The name is `midieditor_<locale>.ts` with a valid locale, not `en` | The editor loads only files with exactly this name | `midieditor_de-DE.ts`, `German.ts` |
| Well-formed XML, root element `<TS>`, no `<!ENTITY` declarations, at most 32 MB | lrelease reads it; entity declarations can blow a file up when it is read | a missing `</context>` |
| The `language` attribute equals the locale in the name | lrelease takes the plural rules from it | `language="fr"` in `midieditor_de.ts` |
| Every message exists in the source catalog (same context, source and comment), unless it is marked obsolete or vanished | A text the editor does not have is never shown - usually a changed or mistyped source | `<source>Opne</source>` |
| No message appears twice | Only one of them could be used | the same source twice in one context |
| Plural texts (`numerus="yes"`) are plural in the catalog too, and the other way round | The editor looks a plural text up with a number | a `%n` text without `<numerusform>` |
| Placeholders `%1`..`%99`, `%L1`, `%n`, `%Ln`: each exactly as often as in the source | A missing one drops a value, an extra one shows up as `%2` | source `Save %1 as %L2`, translation `%1 speichern` |
| Plural texts have exactly the number of forms Qt uses for the language, all of them filled | Qt picks the form by number; an empty form shows nothing | three forms for German (it has two) |
| The same HTML tags as the source | Tags carry layout and links; a new tag changes the look or adds content | `<b>Öffnen</b>` for the plain `Open` |
| Every `href`/`src` exactly as in the source, no new link | Links must lead where the editor sends them | `href="https://example.org"` where the source has another address |
| No `<img`, `<script`, `<style`, `file:` or `javascript:` beyond what the source has | Rich text must not load pictures, files or code | `<img src=...>` in a translation |
| The same number of `&` that mark a keyboard shortcut (`&&` is a literal `&`, `&nbsp;` is not counted) | A menu entry without its shortcut cannot be reached by keyboard | source `&File`, translation `Datei` |
| The same spaces and line breaks at the start and the end, the same number of line breaks | Texts are put together with others; the layout depends on them | source ends with a space, the translation does not |
| No control characters (no `<byte>` elements), no tab the source does not have | They show up as boxes or break the layout | `Öff<byte value="x7"/>nen` |
| At most four times the source's length plus 60 characters | Longer texts break dialogs; usually a pasted wrong text | 300 characters for `Open` |
| Only `.ts` files in `translations/`, no `.qm` file, no other `.ts` name | The `.qm` files are built from the checked `.ts` files only | a `midieditor_de.qm` in the pull request |
| (repository only) every text with `%n` has two finished, filled English forms in `english_plurals.ts`, which holds no other text | English users read the forms from there | `%n note(s)` added to the code without running the update script |

A text with plural forms needs its language in the plural table of
`scripts/check_translations.py` (`PLURAL_FORMS`); a language missing there is
reported with what to add. A translation marked unfinished that has a text is
used by the editor as well and counts as translated in the download list.

Exit codes: `0` every file passes, `1` at least one problem, `2` the check could
not run (wrong command line, the catalog or a given file is missing, unreadable
or not a `.ts` file). The script needs nothing but Python 3.

## Checking a file against a release

Each release page lists, next to the editor's zip, `midieditor_en.ts` (the
texts of exactly that release) and `check_translations.py`. Download both into
one folder and run:

```
python check_translations.py midieditor_de.ts
```

The script finds `midieditor_en.ts` next to itself; `--catalog <file>` names
another catalog. A file made for a newer or an older version has texts that
release does not have: with `--compatible` they are counted ("N not in this
catalog") instead of reported, every other rule stays an error. Texts of the
release the file lacks are simply untranslated.

```
python check_translations.py --catalog midieditor_en.ts --compatible midieditor_de.ts
```

## Trying a file locally

```
scripts\build_language.bat translations\midieditor_de.ts [target folder] [lrelease]
```

checks the file, compiles it with Qt's `lrelease` into `midieditor_de.qm` and
puts it, together with Qt's own texts for the language (`qtbase_de.qm`, from
the same Qt installation, when Qt has them), into the target folder - by
default `build\bin\languages`, the folder a developer build reads. Then choose
the language in Settings > Appearance > Language and restart the editor.

**This needs Qt's `lrelease`** (part of every Qt installation, e.g.
`C:\Qt\6.5.3\msvc2019_64\bin\lrelease.exe`; the script finds it through the
third argument, `QT_DIR`, the CMake cache of `build\` or `PATH`). Without Qt,
open a pull request with the `.ts` file instead and let CI check and build it.

By hand, with any Qt 6 `lrelease`:

```
lrelease translations/midieditor_de.ts -qm midieditor_de.qm
```

and put `midieditor_de.qm` (and, if wanted, Qt's `qtbase_de.qm` from Qt's
`translations` folder, under the name `qtbase_de.qm`) into the `languages`
folder of an installed editor: next to `MidiEditorAI.exe` on Windows (portable
mode too), in the editor's application data folder on macOS and Linux. The
Languages dialog lists such a file as "installed by hand".

A developer build (CMake) compiles every `translations/midieditor_<locale>.ts`
into `build/bin/languages` on its own.

## How a language reaches users

1. A pull request against `main` with the `.ts` file only - no code, no `.qm`.
2. CI runs the check on every pull request and push; a problem stops the build.
3. A release build compiles every language (`scripts/build_language_assets.py`)
   and attaches to the release: `midieditor_<locale>.qm`, Qt's texts as
   `qtbase_<locale>.qm` (Qt's file for the locale, else for the language, else
   none), the manifest `languages.json` (each language's own name, how many
   texts it translates, the files with size and SHA-256), `midieditor_en.ts` and
   `check_translations.py`.
4. In the editor, Settings > Appearance > Languages... lists the languages of
   the release that matches the editor's version and downloads the chosen one
   (checked against size and SHA-256).

A language that arrives after a release does not wait for the next one: the
workflow "Languages for a release" (`.github/workflows/languages.yml`, started
by hand with the release tag) rebuilds the language files of that release from
the `.ts` files on `main`, checked against that release's own catalog with
`--compatible`, and replaces them on the release. The editor's zip is never
touched.

## What stays English

Everything the AI reads (tool descriptions, tool results, system prompts, the
manual it looks things up in) and the log. One exception: a new Song Plan tab
is titled in the interface language, and tools report that title.

The website and the manual on it are translated apart from the editor, with
their own files and rules: see [manual_i18n/README.md](../manual_i18n/README.md).

## For developers

The rule of the display bridge: the mechanics know English and codes only. A
text is translated in the last step before the screen, and a shown text never
travels back into logic, a file, a setting, the wire or a prompt. A missing or
a wrong translation can then only change what is displayed.

The tools, each with its rules in the header comment:

- `src/UiText.h` - a message with two renderings: `english()` for the AI,
  files, logs, the wire and logic, `display()` for widgets. Made with
  `UiText::translate("Context", "Template %1").arg(value)` (lupdate puts the
  template into the catalog) or `UiText::verbatim(text)` for a text without a
  template. There is no conversion to `QString`: every use site chooses.
  Errors carry a `UiErrorKind` (timeout, empty answer, truncated, tool call cut
  off, malformed tool call, network, HTTP status with the number, quota,
  refused attachment, plan error, cancelled, other); code decides on the kind,
  never on the wording.
- `src/ai/AiError.h` - a failure of the AI client family: the sentence (a
  `UiText` with its kind), the HTTP status it reports and, kept apart, the
  provider's own words it quotes. The retry, replay, attachment and plan-error
  decisions read these codes (`AiErrors::retryKind()`); the provider's words
  are the only text they may still match.
- `src/midi/GmNames.h` - the General MIDI instrument, controller and drum
  names: `MidiFile::instrumentName()` and friends for display,
  `MidiFile::instrumentNameEnglish()` and friends for file content (track
  names), the AI and name matching.
- Lists and combo boxes keep their identifier in item data (`Qt::UserRole`)
  and are read with `currentData()` / `findData()`, never with
  `currentText()` / `findText()`.

The guard: every test executable can run with a pseudo language installed in
which every translatable text is altered ("Open" becomes "⟦Öpén⟧"), so logic
that still depends on a shown text fails a test (`tests/support/PseudoLanguage.h`).
Run the whole suite in that mode from a Visual Studio developer prompt (cmd),
after a normal run:

```bat
set MIDIEDITOR_TEST_PSEUDO_LANGUAGE=1&& ctest --test-dir build -j4 --output-on-failure
```

Test executables that still depend on a shown text are listed with the reason
and the finding in `tests/pseudo_language_exclusions.txt`; they run without the
pseudo language and say so. The list must be empty before a language ships.
