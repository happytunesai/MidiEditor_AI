#!/usr/bin/env python3
"""Check the interface language files before they are built.

Language files come in as pull requests, so every translation is checked
against its English source in translations/midieditor_en.ts (the source
catalog, see scripts/update_translations.py):

  * the file: well-formed XML, root <TS>, its language attribute equals the
    locale in the file name, the locale has the expected form (de, pt_BR,
    zh_CN, sr_Latn_RS);
  * every message exists in the source catalog (context, source and comment),
    unless it is marked obsolete or vanished (those are not built);
  * placeholders: %1..%99, %L1.., %n and %Ln exactly as often as in the source;
    texts with plural forms carry exactly the number of forms Qt expects for
    the language;
  * rich text: the same set of HTML tags as the source, every href/src value
    exactly as in the source, no <img, <script, <style, file: or javascript:
    beyond what the source itself holds;
  * the same number of & accelerators, the same leading and trailing
    whitespace and the same number of line breaks as the source; no control
    characters; at most 4x the source's length + 60 characters;
  * no compiled .qm file and no .ts file with another name in translations/;
  * in the repository: translations/english_plurals.ts, the English singular
    and plural form of every text with a count (%n), compiled into the
    editor - every text of the source catalog with plural forms has an entry
    there with both forms filled and finished (no draft left), the forms pass
    the rules above against their source, and the file holds no other text.

One line per problem (file, context, source text), then a summary per file.

  python scripts/check_translations.py                 every language file
  python scripts/check_translations.py path/to/x.ts    only these files

Checking a file against the texts of a given release (the release page has
midieditor_en.ts, its source catalog, and this script):

  python check_translations.py --catalog midieditor_en.ts midieditor_de.ts

  --catalog FILE   the source catalog to check against. Default: the
                   repository's translations/midieditor_en.ts, or, when the
                   script does not lie in the repository, midieditor_en.ts
                   next to the script.
  --compatible     a file made for a newer or older version: texts the catalog
                   does not have are counted ("N not in this catalog") instead
                   of reported as problems. Every other rule stays a problem.

Exit codes:
  0  every file passes
  1  at least one problem in a language file (or in translations/)
  2  the check could not run: a wrong command line, the catalog or a given
     file is missing, unreadable or not a .ts file

Needs nothing beyond the Python 3 standard library.
"""

import argparse
import re
import sys
import xml.etree.ElementTree as ET
from collections import Counter
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO = SCRIPT_DIR.parent
TRANSLATIONS = REPO / "translations"
SOURCE_CATALOG_NAME = "midieditor_en.ts"
ENGLISH_PLURALS_NAME = "english_plurals.ts"

EXIT_OK = 0
EXIT_PROBLEMS = 1
EXIT_CANNOT_RUN = 2


class CatalogError(Exception):
    """The source catalog cannot be used."""

# Same pattern as CMakeLists.txt and src/AppLanguage.cpp.
LOCALE_RE = re.compile(r"^[a-z]{2,3}(_[A-Z][a-z]{3})?(_(?:[A-Z]{2}|[0-9]{3}))?$")
FILE_RE = re.compile(r"^midieditor_(.+)\.ts$")
MAX_FILE_BYTES = 32 * 1024 * 1024

# The number of plural forms Qt 6.5 writes and reads for a language (taken from
# lupdate -target-language <locale> on a text with %n). The full locale is
# looked up first, then the language alone. A language that is missing here
# must be added (with the count lupdate gives it) before its file can pass.
PLURAL_FORMS = {
    "af": 2, "ar": 6, "az": 2, "be": 3, "bg": 2, "bn": 2, "bs": 3, "ca": 2,
    "cs": 3, "cy": 5, "da": 2, "de": 2, "el": 2, "en": 2, "eo": 2, "es": 2,
    "et": 2, "eu": 2, "fa": 1, "fi": 2, "fil": 2, "fr": 2, "ga": 3, "gd": 4,
    "gl": 2, "he": 2, "hi": 2, "hr": 3, "hu": 1, "hy": 2, "id": 1, "is": 2,
    "it": 2, "ja": 1, "ka": 2, "kk": 2, "ko": 1, "lt": 3, "lv": 3, "mk": 3,
    "ms": 1, "mt": 4, "nb": 2, "nl": 2, "nn": 2, "no": 2, "pl": 3, "pt": 2,
    "ro": 3, "ru": 3, "sk": 3, "sl": 4, "sq": 2, "sr": 3, "sv": 2, "ta": 2,
    "th": 1, "tr": 1, "uk": 3, "ur": 2, "uz": 2, "vi": 1, "zh": 1,
}

PLACEHOLDER_RE = re.compile(r"%L?(?:n|[1-9][0-9]?)")
TAG_RE = re.compile(r"<\s*/?\s*([A-Za-z][A-Za-z0-9]*)")
LINK_RE = re.compile(r"\b(?:href|src)\s*=\s*(\"[^\"]*\"|'[^']*'|[^\s>]+)", re.IGNORECASE)
FORBIDDEN = ["<img", "<script", "<style", "file:", "javascript:"]
ENTITY_RE = re.compile(r"&(?:[A-Za-z][A-Za-z0-9]*|#[0-9]+|#[xX][0-9A-Fa-f]+);")


def plural_forms(locale):
    if locale in PLURAL_FORMS:
        return PLURAL_FORMS[locale]
    return PLURAL_FORMS.get(locale.split("_")[0])


def placeholders(text):
    return Counter(PLACEHOLDER_RE.findall(text))


def tags(text):
    return {t.lower() for t in TAG_RE.findall(text)}


def links(text):
    return [v.strip("\"'") for v in LINK_RE.findall(text)]


def accelerators(text):
    """The number of & that mark a keyboard shortcut ("&File"): not "&&" (a
    literal &), not an HTML entity ("&nbsp;"), not followed by a space."""
    text = text.replace("&&", "")
    text = ENTITY_RE.sub("", text)
    return len(re.findall(r"&(?=\S)", text))


def leading_ws(text):
    return text[: len(text) - len(text.lstrip())]


def trailing_ws(text):
    return text[len(text.rstrip()):]


def control_chars(text):
    return [c for c in text if (ord(c) < 32 and c not in "\n\t") or 0x7F <= ord(c) <= 0x9F]


def check_text(source, translation):
    """Problems of one translated text (one plural form) against its source."""
    problems = []
    if placeholders(translation) != placeholders(source):
        want = ", ".join(sorted(placeholders(source).elements())) or "none"
        got = ", ".join(sorted(placeholders(translation).elements())) or "none"
        problems.append(f"placeholders differ from the source (source: {want}; translation: {got})")
    if tags(translation) != tags(source):
        extra = sorted(tags(translation) - tags(source))
        missing = sorted(tags(source) - tags(translation))
        parts = []
        if extra:
            parts.append("new: " + ", ".join(extra))
        if missing:
            parts.append("missing: " + ", ".join(missing))
        problems.append("HTML tags differ from the source (" + "; ".join(parts) + ")")
    source_links = set(links(source))
    for link in links(translation):
        if link not in source_links:
            problems.append(f"link not in the source: {link}")
    lowered_source = source.lower()
    lowered = translation.lower()
    for token in FORBIDDEN:
        if lowered.count(token) > lowered_source.count(token):
            problems.append(f"not allowed in a translation: {token}")
    if accelerators(translation) != accelerators(source):
        problems.append(f"& accelerators: {accelerators(translation)}, the source has {accelerators(source)}")
    if leading_ws(translation) != leading_ws(source):
        problems.append("leading whitespace differs from the source")
    if trailing_ws(translation) != trailing_ws(source):
        problems.append("trailing whitespace differs from the source")
    if translation.count("\n") != source.count("\n"):
        problems.append(f"line breaks: {translation.count(chr(10))}, the source has {source.count(chr(10))}")
    if control_chars(translation):
        codes = ", ".join(f"U+{ord(c):04X}" for c in sorted(set(control_chars(translation))))
        problems.append(f"control characters: {codes}")
    if "\t" in translation and "\t" not in source:
        problems.append("tab character the source does not have")
    limit = 4 * len(source) + 60
    if len(translation) > limit:
        problems.append(f"too long: {len(translation)} characters, at most {limit}")
    return problems


def element_text(elem):
    """The text of \\a elem; None when it holds child elements (a <byte>
    element is how a .ts file writes a control character)."""
    if elem is None:
        return ""
    if len(list(elem)):
        return None
    return elem.text or ""


def message_key(context, msg):
    return (context, msg.findtext("source") or "", msg.findtext("comment") or "")


def parse_ts(path):
    """Returns (root, error)."""
    try:
        data = path.read_bytes()
    except OSError as e:
        return None, f"cannot be read: {e}"
    if len(data) > MAX_FILE_BYTES:
        return None, f"larger than {MAX_FILE_BYTES // (1024 * 1024)} MB"
    if b"<!ENTITY" in data:
        return None, "declares XML entities (not allowed)"
    try:
        root = ET.fromstring(data)
    except ET.ParseError as e:
        return None, f"not well-formed XML: {e}"
    if root.tag != "TS":
        return None, f"the root element is <{root.tag}>, not <TS>"
    return root, None


def load_catalog(path):
    """{(context, source, comment): numerus} of the source catalog. Raises
    CatalogError when the file cannot be read or is not a .ts file."""
    root, error = parse_ts(path)
    if error:
        raise CatalogError(f"{path.name}: {error}")
    catalog = {}
    for ctx in root.iter("context"):
        name = ctx.findtext("name") or ""
        for msg in ctx.iter("message"):
            catalog[message_key(name, msg)] = msg.get("numerus") == "yes"
    return catalog


def short(text, limit=100):
    text = text.replace("\\", "\\\\").replace("\n", "\\n").replace("\t", "\\t")
    return text if len(text) <= limit else text[: limit - 3] + "..."


def check_file(path, catalog, compatible=False):
    """Returns (problems, stats) for one language file. Each problem is a
    ready line: "<file>: [<context>] "<source>": <problem>".

    stats: "total" messages that are built (not obsolete or vanished), of them
    "translated" (finished) and "unfinished" (marked so, or empty); "filled":
    the messages of the catalog that carry a translation, finished or not -
    what the compiled file holds of this catalog; "unknown": messages the
    catalog does not have (with compatible=True they are counted here and not
    reported)."""
    problems = []
    stats = {"translated": 0, "unfinished": 0, "total": 0, "filled": 0, "unknown": 0}
    name = path.name

    def report(context, source, text):
        if context is None:
            problems.append(f"{name}: {text}")
        else:
            problems.append(f"{name}: [{context}] \"{short(source)}\": {text}")

    m = FILE_RE.match(name)
    locale = m.group(1) if m else ""
    if not m or not LOCALE_RE.match(locale) or locale == "en":
        report(None, None, "the name is not midieditor_<locale>.ts (e.g. midieditor_de.ts, midieditor_pt_BR.ts)")
        return problems, stats

    root, error = parse_ts(path)
    if error:
        report(None, None, error)
        return problems, stats
    language = root.get("language", "")
    if language != locale:
        report(None, None, f"language=\"{language}\" does not match the file name ({locale})")
    forms_expected = plural_forms(locale)

    seen = set()
    missing_plural_table = False
    for ctx in root.iter("context"):
        context = ctx.findtext("name") or ""
        for msg in ctx.iter("message"):
            key = message_key(context, msg)
            source = key[1]
            tr_elem = msg.find("translation")
            kind = tr_elem.get("type", "") if tr_elem is not None else ""
            if kind in ("obsolete", "vanished"):
                continue  # not built
            stats["total"] += 1
            if key in seen:
                report(context, source, "appears twice")
                continue
            seen.add(key)
            if key not in catalog:
                if compatible:
                    stats["unknown"] += 1
                else:
                    report(context, source, "not in the source catalog (mark it vanished or remove it)")
                continue
            numerus = catalog[key]
            if (msg.get("numerus") == "yes") != numerus:
                report(context, source, "plural forms (numerus) differ from the source catalog")
                continue
            if tr_elem is None:
                stats["unfinished"] += 1
                continue

            if numerus:
                forms_elems = tr_elem.findall("numerusform")
                if len(list(tr_elem)) != len(forms_elems):
                    report(context, source, "unexpected element in the translation")
                    continue
                forms = [element_text(f) for f in forms_elems]
            else:
                variants = tr_elem.findall("lengthvariant")
                if variants and len(variants) == len(list(tr_elem)):
                    forms = [element_text(v) for v in variants]
                else:
                    forms = [element_text(tr_elem)]
            if any(f is None for f in forms):
                report(context, source, "unexpected element in the translation (a control character?)")
                continue

            filled = [f for f in forms if f]
            if not filled:
                stats["unfinished"] += 1
                continue
            stats["filled"] += 1
            if kind == "unfinished":
                stats["unfinished"] += 1
            else:
                stats["translated"] += 1

            if numerus:
                if forms_expected is None:
                    missing_plural_table = True
                elif len(forms) != forms_expected:
                    report(context, source,
                           f"{len(forms)} plural forms, {locale} has {forms_expected}")
                if len(filled) != len(forms):
                    report(context, source, f"only {len(filled)} of {len(forms)} plural forms are filled")
            for form in filled:
                for problem in check_text(source, form):
                    report(context, source, problem)

    if missing_plural_table:
        report(None, None, f"the number of plural forms for {locale} is not known - add it to "
                           f"PLURAL_FORMS in scripts/check_translations.py")
    return problems, stats


def check_folder(folder):
    """Files in translations/ that must not be there."""
    problems = []
    for path in sorted(folder.iterdir()):
        if path.suffix.lower() == ".qm":
            problems.append(f"{path.name}: compiled translation files are not accepted - send the .ts file")
        elif path.suffix.lower() == ".ts" and path.name not in (SOURCE_CATALOG_NAME, ENGLISH_PLURALS_NAME):
            m = FILE_RE.match(path.name)
            if not m or not LOCALE_RE.match(m.group(1)):
                problems.append(f"{path.name}: the name is not midieditor_<locale>.ts")
    return problems


def check_english_plurals(path, catalog):
    """Problems of the English plural file against the source catalog (see the
    module docstring). Returns (problems, number of entries checked)."""
    problems = []
    name = path.name

    def report(context, source, text):
        if context is None:
            problems.append(f"{name}: {text}")
        else:
            problems.append(f"{name}: [{context}] \"{short(source)}\": {text}")

    wanted = {key for key, numerus in catalog.items() if numerus}
    if not path.is_file():
        if wanted:
            report(None, None, f"missing - {len(wanted)} text(s) with a count need their English forms "
                               f"(run scripts/update_translations.py)")
        return problems, 0
    root, error = parse_ts(path)
    if error:
        report(None, None, error)
        return problems, 0
    if root.get("language", "") != "en":
        report(None, None, f"language=\"{root.get('language', '')}\" - the file is English (en)")

    seen = set()
    for ctx in root.iter("context"):
        context = ctx.findtext("name") or ""
        for msg in ctx.iter("message"):
            key = message_key(context, msg)
            source = key[1]
            tr_elem = msg.find("translation")
            kind = tr_elem.get("type", "") if tr_elem is not None else ""
            if kind in ("obsolete", "vanished"):
                continue
            if key in seen:
                report(context, source, "appears twice")
                continue
            seen.add(key)
            if key not in catalog:
                report(context, source, "not in the source catalog (run scripts/update_translations.py)")
                continue
            if key not in wanted or msg.get("numerus") != "yes":
                report(context, source, "has no plural forms in the source catalog - only texts with a count "
                                        "belong here")
                continue
            forms_elems = tr_elem.findall("numerusform") if tr_elem is not None else []
            forms = [element_text(f) for f in forms_elems]
            if tr_elem is None or len(list(tr_elem)) != len(forms_elems) or any(f is None for f in forms):
                report(context, source, "unexpected element in the translation")
                continue
            if len(forms) != PLURAL_FORMS["en"] or not all(forms):
                report(context, source, "needs both English forms, singular and plural")
                continue
            if kind == "unfinished":
                report(context, source, "the forms are a draft - check them and remove type=\"unfinished\"")
            for form in forms:
                for problem in check_text(source, form):
                    report(context, source, problem)
    for key in sorted(wanted - seen):
        report(key[0], key[1], "has a count but no English forms in this file "
                               "(run scripts/update_translations.py)")
    return problems, len(seen)


def in_repository():
    """True when the script lies in scripts/ of the repository (and not, say,
    downloaded from a release page into a folder of its own)."""
    return (TRANSLATIONS / SOURCE_CATALOG_NAME).is_file() or (REPO / "CMakeLists.txt").is_file()


def default_catalog():
    if in_repository():
        return TRANSLATIONS / SOURCE_CATALOG_NAME
    return SCRIPT_DIR / SOURCE_CATALOG_NAME


def summary_line(path, stats, catalog_size, compatible):
    line = (f"{path.name}: {stats['translated']} translated, {stats['unfinished']} unfinished, "
            f"{stats['total']} total ({catalog_size} in the source catalog)")
    if compatible:
        line += f", {stats['unknown']} not in this catalog"
    return line


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("files", nargs="*",
                        help="language files to check (default: all in the repository's translations/)")
    parser.add_argument("--catalog",
                        help="the source catalog (default: translations/midieditor_en.ts in the repository, "
                             "else midieditor_en.ts next to this script)")
    parser.add_argument("--compatible", action="store_true",
                        help="count texts the catalog does not have instead of reporting them "
                             "(a file made for another version)")
    args = parser.parse_args(argv)
    # Source texts and translations in any script, also on a console that is not UTF-8
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="backslashreplace")

    catalog_path = Path(args.catalog) if args.catalog else default_catalog()
    if not catalog_path.is_file():
        hint = ("run scripts/update_translations.py" if in_repository() and not args.catalog
                else "download midieditor_en.ts from the release page and pass it with --catalog")
        print(f"{catalog_path}: the source catalog is missing - {hint}")
        return EXIT_CANNOT_RUN
    try:
        catalog = load_catalog(catalog_path)
    except CatalogError as e:
        print(f"the source catalog cannot be used: {e}")
        return EXIT_CANNOT_RUN

    problems = []
    if args.files:
        files = [Path(f) for f in args.files]
        for path in files:
            if not path.is_file():
                print(f"{path}: no such file")
                return EXIT_CANNOT_RUN
    elif TRANSLATIONS.is_dir() and in_repository():
        files = [p for p in sorted(TRANSLATIONS.glob("*.ts")) if p.name != SOURCE_CATALOG_NAME]
        problems += check_folder(TRANSLATIONS)
        files = [p for p in files if FILE_RE.match(p.name) and LOCALE_RE.match(FILE_RE.match(p.name).group(1))]
    else:
        print("no language file given - e.g. python check_translations.py --catalog midieditor_en.ts "
              "midieditor_de.ts")
        return EXIT_CANNOT_RUN

    summaries = []
    for path in files:
        file_problems, stats = check_file(path, catalog, compatible=args.compatible)
        problems += file_problems
        summaries.append(summary_line(path, stats, len(catalog), args.compatible))

    # The English plural forms the editor is built with: checked in the
    # repository against its own catalog (not for a file from a release page).
    if not args.files and not args.catalog and in_repository():
        plural_problems, entries = check_english_plurals(TRANSLATIONS / ENGLISH_PLURALS_NAME, catalog)
        problems += plural_problems
        wanted = sum(1 for numerus in catalog.values() if numerus)
        summaries.append(f"{ENGLISH_PLURALS_NAME}: {entries} text(s) with English plural forms "
                         f"({wanted} with a count in the source catalog)")

    for line in problems:
        print(line)
    for line in summaries:
        print(line)
    if not files:
        print(f"no language files - {len(catalog)} texts in the source catalog")
    print(f"{len(problems)} problem(s)" if problems else "all language files pass")
    return EXIT_PROBLEMS if problems else EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
