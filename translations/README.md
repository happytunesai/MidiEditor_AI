# Interface languages

MidiEditor AI uses Qt's own translation system. Every text the editor shows
goes through `tr()`; the texts of one language live in one `.ts` file here.

| File | What it is |
|------|------------|
| `midieditor_en.ts` | The source catalog: every text of the editor in English. It is the reference of what exists and is never translated or compiled. |
| `midieditor_<locale>.ts` | One language, e.g. `midieditor_de.ts`, `midieditor_pt_BR.ts`, `midieditor_zh_CN.ts`. |

A `.ts` file is XML: each `<message>` holds the English `<source>` and its
`<translation>`, grouped by `<context>` (the part of the editor the text belongs
to). Edit it with Qt Linguist (part of Qt, `linguist.exe`) or any text editor
that keeps the file UTF-8.

The build compiles every language file into `translations/midieditor_<locale>.qm`
next to the program and adds Qt's own texts for that language (`qtbase_<locale>.qm`).
The language is chosen in Settings > Appearance > Language and applies at the
next start. A text without a translation is shown in English.

## Adding a language

1. Start the file (Qt's `lupdate` is found through `--lupdate`, the `QT_DIR`
   environment variable or a configured `build/` folder):

   ```
   python scripts/update_translations.py --add de
   ```

   The name is `midieditor_<locale>.ts` with a locale Qt knows: the language in
   lower case, then optionally the territory in upper case (`de`, `pt_BR`,
   `zh_CN`).

2. Translate the texts. Keep in every translation:
   - the placeholders of the source: `%1`, `%2`, `%L1`, `%n` - each one exactly
     as often as in the source;
   - the HTML tags of the source and every link exactly as it is (no new tags,
     no new or changed links, no pictures);
   - the `&` that marks a keyboard shortcut (`&File`), as often as in the source;
   - spaces and line breaks at the start and the end of the text;
   - for texts with plural forms (`%n`): one translation per plural form of the
     language.

3. Run the check and fix every line it prints:

   ```
   python scripts/check_translations.py
   ```

4. Send the `.ts` file as a pull request against `main`.

**Only `.ts` files are accepted - never `.qm` files.** The `.qm` files are
built from the checked `.ts` files; a `.qm` file sent in a pull request is
refused.

## When the editor changes

`python scripts/update_translations.py` brings every language file up to date
with the sources: new texts appear as unfinished (shown in English until they
are translated), texts that left the sources are kept as "vanished" so their
translation is not lost. `--no-obsolete` removes them.

Files are written without file names and line numbers, so a change in the code
does not touch every language file.

## What stays English

Everything the AI reads (tool descriptions, tool results, system prompts), the
log, and the manual.
