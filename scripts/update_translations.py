#!/usr/bin/env python3
"""Update the interface language files from the sources.

Runs Qt's lupdate over src/ for

  * translations/midieditor_en.ts - the source catalog: every text the editor
    shows, in English. It is the reference of what exists (the language file
    check compares every translation against it) and is never compiled.
  * every translations/midieditor_<locale>.ts - one file per language.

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
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TRANSLATIONS = REPO / "translations"
SOURCE_CATALOG = TRANSLATIONS / "midieditor_en.ts"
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
