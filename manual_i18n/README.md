# Translating the website and the manual

This folder holds the translations of the website and the manual (the pages in
`manual/`). The English pages are the reference. Each translated page is built
from the English page plus the translations in this folder, so a translated
page always has the same layout, pictures and links as the English one.

You do not need to know HTML well, and you never edit the HTML pages
themselves. You fill in text in JSON files, run one check, and look at the
result in your browser.

Languages: German (`de`), Spanish (`es`), French (`fr`) and Simplified Chinese
(`zh_CN`). On the website they live under `/de/`, `/es/`, `/fr/` and `/zh-cn/`.

- German, Spanish and French are translated completely - by machine. Every
  page says so at its top. If you read one of these languages well,
  corrections are as welcome as new translations: change the `translation` of
  the sentence that is wrong and send it.
- Simplified Chinese has its files, and they are empty. Nothing is published
  under `/zh-cn/` until someone fills them in.

## The files

```
manual_i18n/
  README.md          this guide
  de/
    _common.json     text that appears on many pages (menu, footer, ...)
    index.json       the start page (manual/index.html)
    themes.json      manual/themes.html
    ...
  es/  fr/  zh_CN/   the same files for the other languages
```

- One file per page: `themes.json` belongs to `manual/themes.html`.
- `_common.json` holds every text that appears on three or more pages: the
  navigation menu, the footer, the language notice and so on. Translate it
  first - it makes every page look more finished at once.
- Do not create or rename files yourself. `extract` (below) creates them.

## The format

Each file is a list of segments. A segment is one piece of text from the page,
usually a sentence, a paragraph, a heading or a list item.

```json
{
  "language": "de",
  "page": "themes.html",
  "segments": [
    {
      "source": "Open <b>Edit &rarr; Settings&hellip;</b> and switch to the <b>Appearance</b> tab.",
      "translation": "Öffne <b>Bearbeiten &rarr; Einstellungen&hellip;</b> und wechsle zum Reiter <b>Darstellung</b>.",
      "context": "p",
      "hints": {
        "Edit": ["Bearbeiten"],
        "Settings": ["Einstellungen"],
        "Appearance": ["Darstellung"]
      }
    }
  ]
}
```

- `source` - the English text, exactly as it is in the page. Never change it.
  It is how the tool finds the text again.
- `translation` - your translation. Empty means "not translated yet"; the
  English text is shown instead.
- `context` - where the text is on the page: `p` (paragraph), `h2` (heading),
  `li` (list item), `title` (browser tab title), `meta:description` (the text
  search engines show), `attr:alt img` (the description of a picture for screen
  readers), `js:navigation.js` (text inside the menu script) and so on. Only
  for you to read.
- `hints` - only present when the text names something that also appears in
  the program, for example a menu or a button. It shows how the program itself
  calls it in your language (taken from `translations/midieditor_<lang>.ts`).
  Use the same words, so readers find the things the manual talks about. See
  [Hints](#hints).

Save the files as UTF-8 without a byte order mark. Write the characters of
your language directly (`ü`, `é`, `中`), there is no need for `&uuml;` and
the like.

## The workflow

You need Python 3 (nothing else). Run the commands in the repository folder.

1. **Update the files**: `python scripts/manual_i18n.py extract`
   - Adds new segments when an English page changed, removes segments that are
     gone, and refreshes `context` and `hints`.
   - Keeps every translation you already made. When an English sentence was
     changed, its old translation is not lost if the same sentence is still on
     another page; otherwise the segment comes back empty (the new English text
     needs a new translation anyway).
   - Run it before you start, and again after pulling new English pages.
   - Only for one language: `python scripts/manual_i18n.py extract de`.
2. **Translate**: fill in `translation` fields in any editor. A JSON-aware
   editor (VS Code, for example) helps you to keep the quotes and commas right.
3. **Check**: `python scripts/manual_i18n.py check` (or `check de`).
   - Lists every problem with file, segment and reason. In a build on your
     computer a segment with a problem is shown in English until it is
     fixed; the rest still works. The website is stricter: one problem stops
     the whole deployment (see [The check rules](#the-check-rules)), so fix
     every problem before you send your work.
   - Warnings (for example a [hint](#hints) that was not used) do not stop
     anything. Look at them, and ignore them when your wording is right.
4. **Build**: `python scripts/manual_i18n.py build` (or `build de`).
   - Writes the translated pages into `manual/de/`, `manual/es/` and so on,
     plus `manual/languages.json` for the language switcher.
   - These folders are generated: they are not stored in git, and the
     website build makes them again on every deploy. Never edit them.
5. **Look at it**: `python -m http.server -d manual 8000`, then open
   <http://localhost:8000/de/index.html> in your browser.
   - Use the web server, not a double click on the file: the language switcher
     at the right end of the menu only works when the pages come from a server.
   - Stop the server with Ctrl+C.
6. **Progress**: `python scripts/manual_i18n.py stats` shows per language and
   page how much is translated and which pages are built.

When you send your work, send only the files in `manual_i18n/<lang>/`.

## Which pages are built

A translated page is only published when enough of it is translated: by
default half of the page's own text (the text that is not in `_common.json`),
counted in characters. A page that is not built yet is simply not offered in
the switcher; its links lead to the English page.

- See the result of every page early: `build --all` builds all pages, however
  little is translated.
- Another limit: `build --threshold 0.8` (80 percent).

On the website the default (half) applies.

## The check rules

Every rule exists so that a translation cannot break the page. `check` says
which rule a translation breaks and why. In a build on your computer such a
translation is not used (the English text is shown). On the website one
broken rule stops the whole deployment: no page is updated, the English pages
included, and the site stays as it was until the catalog is fixed.

| Rule | Why | Example |
|------|-----|---------|
| The same HTML tags as the source, as many of each | Bold text, links and key caps must stay | `<b>Edit</b>` must stay `<b>...</b>`, not `<strong>` or plain text |
| Tags opened and closed properly | A missing `</b>` makes the rest of the page bold | `<b>Datei</b>`, not `<b>Datei` or `<b/>Datei` |
| Inside a tag, outside the quoted values, only plain ASCII | Browsers do not read other spaces or invisible characters there the way the check does | A no-break space (U+00A0) is fine in the text and inside `title="..."`, never between `title=` and its quote |
| No comments, no `<!...>` and no `<?...>` | Browsers end a comment at places the check would not | |
| Attributes unchanged | Links, classes and ids belong to the layout | `<a href="setup.html">` stays as it is; only the link text is translated |
| `<code>` and parts marked `translate="no"` unchanged (only `<code translate="yes">` may change) | They are file names, settings, commands - the program spells them in English | `<code>MidiEditor.exe</code>` stays as it is |
| No tags at all in `title`, `meta:...`, `attr:...` and `js:...` segments | These texts are shown as plain text; a tag would appear literally | `Themes | MidiEditor AI`, not `<b>Themes</b>` |
| No `"` in `attr:...` and `js:...` segments | It would end the text early | use `„...“`, `« ... »`, `“...”` or `'...'` |
| No HTML entities in `js:...` segments | Script text is not decoded; `&amp;` would show literally | write `&` there, and `ü`, not `&uuml;` |
| Placeholders `%1`, `%2` kept in `js:...` segments | The script puts a name or number there | `'%1 Theme Preview'` becomes `'Vorschau des Themes %1'` |
| `&` written as `&amp;` (outside `js:...`) | A raw `&` can be read as the start of an entity | `Drag &amp; Drop` |
| Only known entity names | An unknown `&xyz;` shows literally | `&rarr;` is fine, `&rarrow;` is not |
| No `<script`, `<style`, `javascript:` or `file:` that the source does not have | Safety | |
| No control characters | Invisible characters break pages and searches | |
| No long dash (en dash U+2013, em dash U+2014, `&ndash;`, `&mdash;`) that the source does not have | The manual uses a plain hyphen `-` everywhere | `Werkzeug - Auswahl`, not `Werkzeug &ndash; Auswahl` |
| At most four times as long as the source (plus 60 characters) | Catches text pasted into the wrong segment | |
| No segment twice, no segment that is no longer on the page | Run `extract` after the English pages changed | |
| UTF-8 without byte order mark, valid JSON, `language` and `page` matching the file | Otherwise the file cannot be read at all | |

You may change the order of the words and tags inside a segment as your
language needs it, as long as each tag keeps its partner and its attributes.

## Hints

Many manual pages name menus, buttons and settings of the program, for
example "**Edit → Settings…**". The program has its own translations (in
`translations/`). When a bold text in the manual is the name of something in
the program, the segment gets a `hints` entry with the program's wording:

```json
"hints": { "Edit": ["Bearbeiten"], "Settings": ["Einstellungen"] }
```

- Use these words, so readers find the menu the page talks about.
- Several entries in a list mean that the program uses more than one wording;
  pick the one that fits.
- Hints come from finished program translations only. `check` warns when a
  translation uses none of the words of a hint. It is a warning only: ignore it
  when the hint does not fit (the same English word can mean different things).
- If a hint is wrong because the program translation is wrong, that is worth
  reporting: the fix belongs into `translations/`, not here.

## What is not translated

- The **changelog** (`changelog.html`): it is generated from `CHANGELOG.md` and
  stays English. Links to it lead to the English page.
- **Screenshots and videos**: the translated pages show the English pictures.
  Their descriptions (`alt` text) are translated.
- **Code and examples**: `<code>` and `<pre>` blocks (for example command
  lines and the prompt examples written in boxes). Key caps (`<kbd>`) are
  translatable, so `<kbd>Ctrl</kbd>` may become `<kbd>Strg</kbd>` where the
  keyboards say so.
  One exception: `<code translate="yes">` is translated like normal text. The
  page uses it for short words that the program itself shows translated, for
  example the tags of the time display (`LEN` is `LÄNG` in the German
  program). Keep the tag and its `translate="yes"`, change only the text
  inside. The [hint](#hints) shows the program's word.
- **Parts of the page made by scripts**: the animated chat demo on the start
  page and the MidiPilot page, and the copy buttons of the prompt examples.
  They stay English for now. (The date of the latest release on the download
  page is written by a script too; the browser formats it in the page's
  language.)
- **Redirect pages** and the error page (`404.html`).
- Anything marked `translate="no"` or with the class `notranslate` (names of
  colours, ids and similar).

## What a segment is

You can skip this section unless a segment looks odd.

- A segment is a run of text with its inline formatting (bold, italic, links,
  key caps, code) inside one block: a paragraph, a heading, a list item, a
  table cell, a button and so on.
- When a block contains only several separate elements without text between
  them (menu entries, footer links, a row of keys), each element is its own
  segment.
- Leading and trailing pieces without letters (icons, separators) stay out of
  the segment, so they cannot be lost.
- A segment needs at least one word. Numbers, single letters, colour codes and
  code alone are not segments (except `<code translate="yes">`, see
  [What is not translated](#what-is-not-translated)).
- When the whole segment is inside one element (for example the whole item is
  bold), the tool leaves that element out, so you translate only the text.
- Whitespace and line breaks inside the source do not matter; the tool writes
  `source` on one line.
- The browser tab title, the description for search engines and social
  media, and the attributes `alt`, `title`, `aria-label` and `placeholder` are
  separate segments.
- Text in the scripts `navigation.js` (the menu), `site.js` and `lightbox.js`
  is extracted too; those segments have a `js:` context.
- Not extracted: `<script>`, `<style>`, `<pre>`, `<svg>`, form fields such as
  drop-down lists, and everything under `translate="no"` or the classes
  `notranslate` and `id-cell`.

## For page authors

- Mark text that must never be translated (names, ids, technical values) with
  `translate="no"` or the class `notranslate`. `<code>` and `<pre>` are already
  left alone.
- Use `<code translate="yes">` for text in `<code>` that the program itself
  shows translated, for example the tags of the time display:
  `<code translate="yes">LEN</code>`. Translators can then change it, and the
  catalog shows them the program's word as a hint. Do not use it for file
  names, commands, settings or example values; they stay plain `<code>`.
  `translate="yes"` has no effect inside an element that is not translated
  (`translate="no"`, `notranslate`, or another `<code>`), and on the same
  element `translate="no"` or `notranslate` wins.
- After you changed English pages, the translations of the changed sentences
  are no longer used: those sentences show in English on the translated pages
  until a translator updates them. Nothing breaks. `stats` shows how much of
  each page is still translated, and a page that falls under the limit is no
  longer built (its switcher entry disappears until it is updated).
- Keep the plain hyphen `-` in the English pages; `scripts/dedash.py` does not
  touch the generated language folders.
- Text that a page's own inline script writes is not translated. Put such text
  into the HTML (a hidden element or a `data-` attribute) when it should be.

## Adding a language

1. Add an entry to `LANGUAGES` near the top of `scripts/manual_i18n.py`:
   the code (as used in `translations/`, for example `pt_BR`), the folder on
   the website (lower case with a hyphen, `pt-br`), the `lang` value for the
   pages (`pt-BR`), the name as shown in the switcher, in its own language
   (`Português (Brasil)`), and the locale of the program translation for the
   hints (`pt_BR`, or `None` if there is none).
2. Add the folder to `.gitignore` next to the others (`/manual/pt-br/`).
3. Run `python scripts/manual_i18n.py extract pt_BR` to create the files.

`scripts/dedash.py` and the website build pick up the new language by
themselves.

## The commands

```
python scripts/manual_i18n.py extract [lang ...]
python scripts/manual_i18n.py check   [lang ...]
python scripts/manual_i18n.py build   [lang ...] [--all] [--threshold 0.5] [--out DIR]
python scripts/manual_i18n.py build --pseudo
python scripts/manual_i18n.py build --sitemap      (deployment only)
python scripts/manual_i18n.py stats   [lang ...] [--markdown]
python scripts/manual_i18n.py selftest
```

- `build --pseudo` builds a fake language `xx` in `manual/xx/` in which every
  translatable text is marked `⟦...⟧` with changed vowels. Text on that page
  without the marks is text the tool does not reach. It is a tool for page
  authors, not for translators.
- `selftest` checks the tool itself; it changes nothing.
- `build --sitemap` also writes the translated pages into `sitemap.xml`, so
  search engines find every language version of a page. The website build
  uses it on every deploy. Do not use it on your computer: it rewrites
  `manual/sitemap.xml`, which is stored in git and lists only the English
  pages.
- Exit codes: 0 everything fine, 1 problems found, 2 the tool could not run
  (for example a catalog file that cannot be read - `build` then writes
  nothing).

The website build runs `extract`, `check` and `build` on every deploy. If
`check` finds a problem, the deploy stops and the problem is listed in the
summary of the GitHub Actions run, so a broken translation is never published.
The whole deploy stops, not only the language pages: the previous version of
the site stays online until the catalog is fixed.
