#!/usr/bin/env python3
"""Update the interface language files from the sources.

Runs Qt's lupdate over src/ for

  * translations/midieditor_en.ts - the source catalog: every text the editor
    shows, in English. It is the reference of what exists (the language file
    check compares every translation against it) and is never compiled.
  * every translations/midieditor_<locale>.ts - one file per language.
  * translations/english_plurals.ts - the English singular and plural form of
    every text with a count (%n), e.g. "%n note(s)" -> "%n note" / "%n notes".
    It holds only those texts (lupdate -pluralonly) and is kept in step with
    the source catalog here: a new text with %n gets an entry whose two forms
    are a draft made from the source ("(s)", "(es)", "y(ies)" resolved),
    marked unfinished - check the wording and remove type="unfinished" (the
    check script reports every draft); a text that left the sources leaves the
    file. The build compiles the file into the executable (CMakeLists.txt).

Texts are written without file names and line numbers (-locations none), so a
change in the code does not touch every language file. Texts that left the
sources stay in the language files as "vanished" until --no-obsolete is given;
the source catalog is always written without them.

lupdate is found, in this order, through --lupdate, the QT_DIR environment
variable (QT_DIR/bin/lupdate), the CMake cache of build/ (Qt6_DIR) and PATH.

  python scripts/update_translations.py               update every file
  python scripts/update_translations.py --add de      also start German
  python scripts/update_translations.py --no-obsolete drop vanished texts
"""

import argparse
import os
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TRANSLATIONS = REPO / "translations"
SOURCE_CATALOG = TRANSLATIONS / "midieditor_en.ts"
ENGLISH_PLURALS = TRANSLATIONS / "english_plurals.ts"
# "(s)" / "(es)" behind a word, "y(ies)": the source's way of writing a plural.
PLURAL_MARK_RE = re.compile(r"y\(ies\)|\((?:s|es)\)")
# Same pattern as the build (CMakeLists.txt), the loader (src/AppLanguage.cpp)
# and the check (scripts/check_translations.py): language, optional script,
# optional territory - "de", "pt_BR", "zh_CN", "sr_Latn_RS".
LOCALE_RE = re.compile(r"^[a-z]{2,3}(_[A-Z][a-z]{3})?(_(?:[A-Z]{2}|[0-9]{3}))?$")
FILE_RE = re.compile(r"^midieditor_(.+)\.ts$")


def exe_name(name):
    return name + ".exe" if os.name == "nt" else name


def lupdate_from_cmake_cache(build_dir):
    cache = build_dir / "CMakeCache.txt"
    if not cache.is_file():
        return None
    for line in cache.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^(Qt6_DIR|Qt6LinguistTools_DIR|Qt6Core_DIR):[A-Z]+=(.+)$", line)
        if not m:
            continue
        # <prefix>/lib/cmake/Qt6 -> <prefix>/bin
        prefix = Path(m.group(2)).resolve().parent.parent.parent
        candidate = prefix / "bin" / exe_name("lupdate")
        if candidate.is_file():
            return candidate
    return None


def find_lupdate(explicit):
    if explicit:
        path = Path(explicit)
        if path.is_dir():
            path = path / exe_name("lupdate")
        if not path.is_file():
            sys.exit(f"lupdate not found at {path}")
        return path
    qt_dir = os.environ.get("QT_DIR")
    if qt_dir:
        candidate = Path(qt_dir) / "bin" / exe_name("lupdate")
        if candidate.is_file():
            return candidate
    candidate = lupdate_from_cmake_cache(REPO / "build")
    if candidate:
        return candidate
    found = shutil.which("lupdate")
    if found:
        return Path(found)
    sys.exit("lupdate not found: pass --lupdate <path>, set QT_DIR, or configure build/ with CMake first")


def language_files():
    files = []
    for path in sorted(TRANSLATIONS.glob("midieditor_*.ts")):
        if path == SOURCE_CATALOG:
            continue
        m = FILE_RE.match(path.name)
        if not m or not LOCALE_RE.match(m.group(1)):
            print(f"skipped {path.name}: the name is not midieditor_<locale>.ts", file=sys.stderr)
            continue
        files.append((m.group(1), path))
    return files


def run_lupdate(lupdate, ts_files, extra):
    cmd = [str(lupdate), str(REPO / "src"), "-locations", "none", "-source-language", "en"]
    cmd += extra
    cmd += ["-ts"] + [str(p) for p in ts_files]
    print(" ".join(cmd))
    result = subprocess.run(cmd, cwd=str(REPO))
    if result.returncode != 0:
        sys.exit(f"lupdate failed with exit code {result.returncode}")


def draft_forms(source):
    """The English singular and plural form a draft starts from."""
    def one(m):
        return "y" if m.group(0).startswith("y") else ""

    def many(m):
        token = m.group(0)
        if token.startswith("y"):
            return "ies"
        return token[1:-1]

    return PLURAL_MARK_RE.sub(one, source), PLURAL_MARK_RE.sub(many, source)


def fill_english_plural_drafts(path):
    """Gives every entry of the English plural file whose forms are empty a
    draft (marked unfinished). Returns the sources of the new drafts."""
    tree = ET.parse(path)
    drafts = []
    for msg in tree.getroot().iter("message"):
        if msg.get("numerus") != "yes":
            continue
        tr = msg.find("translation")
        if tr is None:
            tr = ET.SubElement(msg, "translation")
        if tr.get("type") in ("obsolete", "vanished"):
            continue
        forms = tr.findall("numerusform")
        if forms and all((f.text or "").strip() for f in forms):
            continue
        source = msg.findtext("source") or ""
        for f in list(tr):
            tr.remove(f)
        tr.text = None
        for form in draft_forms(source):
            elem = ET.SubElement(tr, "numerusform")
            elem.text = form
        tr.set("type", "unfinished")
        drafts.append(source)
    if drafts:
        tree.write(path, encoding="utf-8", xml_declaration=True)
    return drafts


def update_english_plurals(lupdate):
    """lupdate -pluralonly keeps the English plural file in step with the
    sources (new texts with %n in, texts that left the code out); new entries
    get a draft, and a second run gives the file lupdate's own layout."""
    if not ENGLISH_PLURALS.exists():
        ENGLISH_PLURALS.write_text(
            '<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE TS>\n'
            '<TS version="2.1" language="en" sourcelanguage="en">\n</TS>\n', encoding="utf-8")
    extra = ["-target-language", "en", "-pluralonly", "-no-obsolete"]
    run_lupdate(lupdate, [ENGLISH_PLURALS], extra)
    drafts = fill_english_plural_drafts(ENGLISH_PLURALS)
    if drafts:
        run_lupdate(lupdate, [ENGLISH_PLURALS], extra)
        print(f"{ENGLISH_PLURALS.name}: {len(drafts)} new text(s) with a count got draft forms - check "
              f"each one and remove type=\"unfinished\":")
        for source in drafts:
            print(f"  {source}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--lupdate", help="path to lupdate (or the folder it is in)")
    parser.add_argument("--no-obsolete", action="store_true",
                        help="drop texts that are no longer in the sources from the language files")
    parser.add_argument("--add", metavar="LOCALE", action="append", default=[],
                        help="start a language file for LOCALE (e.g. de, pt_BR, zh_CN)")
    args = parser.parse_args()

    TRANSLATIONS.mkdir(exist_ok=True)
    lupdate = find_lupdate(args.lupdate)

    # The source catalog: always complete and without texts that left the code.
    run_lupdate(lupdate, [SOURCE_CATALOG], ["-target-language", "en", "-no-obsolete"])
    # Its texts with a count, with their English singular and plural.
    update_english_plurals(lupdate)

    for locale in args.add:
        if not LOCALE_RE.match(locale) or locale == "en":
            sys.exit(f"not a language this script can start: {locale!r} (expected e.g. de, pt_BR, zh_CN)")
        path = TRANSLATIONS / f"midieditor_{locale}.ts"
        if path.exists():
            print(f"{path.name} exists already - updating it")
            continue
        run_lupdate(lupdate, [path], ["-target-language", locale])

    files = [path for _, path in language_files()]
    if files:
        run_lupdate(lupdate, files, ["-no-obsolete"] if args.no_obsolete else [])
    else:
        print("no language files yet - only the source catalog was updated")
    return 0


if __name__ == "__main__":
    sys.exit(main())
