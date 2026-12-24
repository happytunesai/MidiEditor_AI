#!/usr/bin/env python3
"""Build the interface language files a release offers for download.

The release package is English only. Every other language is a release asset
the editor downloads on demand (Settings > Appearance > Languages...). For
every translations/midieditor_<locale>.ts this writes into --out:

  midieditor_<locale>.qm   lrelease of the checked .ts file
  qtbase_<locale>.qm       Qt's own texts (standard buttons, file dialogs), from
                           the Qt installation lrelease belongs to: Qt's
                           qtbase_<locale>.qm; when Qt has none for the locale,
                           its qtbase_<language>.qm under the locale's name;
                           when Qt has neither, no file

and once:

  languages.json           the manifest the editor reads (never written by hand)
  midieditor_en.ts         the source catalog the counts are made against - with
                           check_translations.py a contributor checks a file
                           against exactly the texts of this release
  check_translations.py    the language file check

Every language file is checked first (scripts/check_translations.py); a
problem stops the run before anything is written.

languages.json:

  {
    "format": 1,
    "app_version": "3.1.0",
    "languages": [
      {
        "locale": "de",
        "name": "Deutsch",
        "translated": 3515,
        "total": 3739,
        "files": [
          {"name": "midieditor_de.qm", "size": 301234, "sha256": "<64 hex digits>"},
          {"name": "qtbase_de.qm", "size": 160000, "sha256": "<64 hex digits>"}
        ]
      }
    ]
  }

  translated: the catalog's texts the language file translates (finished or
  still marked unfinished - lrelease builds both); total: the catalog's texts.

  python scripts/build_language_assets.py --out lang
  python scripts/build_language_assets.py --out lang --app-version 3.1.0 \\
      --catalog release/midieditor_en.ts --compatible

lrelease is found through --lrelease, the QT_DIR, QT_ROOT_DIR or Qt6_DIR
environment variables, the CMake cache of build/ or PATH; Qt's own .qm files
in <Qt>/translations next to it (or --qt-translations).

Exit code 0 when the assets are written, 1 otherwise.
"""

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO = SCRIPT_DIR.parent
sys.path.insert(0, str(SCRIPT_DIR))
import check_translations as ct  # noqa: E402  (lies next to this script)

FORMAT = 1
# The editor's caps (src/LanguageManifest.h): a file above them is refused
MAX_FILE_BYTES = 8 * 1024 * 1024
MAX_MANIFEST_BYTES = 256 * 1024
VERSION_RE = re.compile(r"^[0-9]+(\.[0-9]+){1,3}$")
OUTPUT_PATTERNS = [re.compile(r"^midieditor_.+\.qm$"), re.compile(r"^qtbase_.+\.qm$"),
                   re.compile(r"^languages\.json$"), re.compile(r"^midieditor_en\.ts$"),
                   re.compile(r"^check_translations\.py$")]

# A language's name in that language, as the download list shows it. The full
# locale is looked up first, then the language; a territory without its own
# entry is added in brackets. A language missing here must be added before
# its file can be offered (the plural table in check_translations.py has the
# same rule).
NATIVE_NAMES = {
    "af": "Afrikaans", "ar": "العربية", "az": "Azərbaycan",
    "be": "Беларуская",
    "bg": "Български", "bn": "বাংলা",
    "bs": "Bosanski", "ca": "Català", "cs": "Čeština", "cy": "Cymraeg", "da": "Dansk",
    "de": "Deutsch", "el": "Ελληνικά", "en": "English",
    "eo": "Esperanto", "es": "Español", "et": "Eesti", "eu": "Euskara", "fa": "فارسی",
    "fi": "Suomi", "fil": "Filipino", "fr": "Français", "ga": "Gaeilge", "gd": "Gàidhlig",
    "gl": "Galego", "he": "עברית", "hi": "हिन्दी",
    "hr": "Hrvatski", "hu": "Magyar", "hy": "Հայերեն",
    "id": "Bahasa Indonesia", "is": "Íslenska", "it": "Italiano", "ja": "日本語",
    "ka": "ქართული", "kk": "Қазақ тілі",
    "ko": "한국어", "lt": "Lietuvių", "lv": "Latviešu",
    "mk": "Македонски", "ms": "Bahasa Melayu", "mt": "Malti",
    "nb": "Norsk bokmål", "nl": "Nederlands", "nn": "Norsk nynorsk", "no": "Norsk", "pl": "Polski",
    "pt": "Português", "ro": "Română", "ru": "Русский",
    "sk": "Slovenčina", "sl": "Slovenščina", "sq": "Shqip", "sr": "Српски",
    "sv": "\u0053venska", "ta": "தமிழ்", "th": "ไทย", "tr": "Türkçe",
    "uk": "Українська", "ur": "اردو",
    "uz": "Oʻzbekcha", "vi": "Tiếng Việt", "zh": "中文",
    # variants
    "pt_BR": "Português (Brasil)", "pt_PT": "Português (Portugal)",
    "zh_CN": "简体中文", "zh_TW": "繁體中文（中國台灣）",
    "zh_HK": "繁體中文（香港）",
    "es_419": "Español (Latinoamérica)", "es_ES": "Español (España)",
    "es_MX": "Español (México)", "fr_CA": "Français (Canada)",
    "de_AT": "Deutsch (Österreich)", "de_CH": "Deutsch (Schweiz)", "en_GB": "English (UK)",
    "sr_Latn": "Srpski", "sr_Latn_RS": "Srpski (Srbija)",
}


# Language files that were translated by a machine and not yet read by a native
# speaker: the download list says so behind the name, in that language. Remove
# an entry once the file is reviewed.
MACHINE_TRANSLATED = {
    "es": "traducción automática",
    "fr": "traduction automatique",
}


def display_name(locale):
    """The name the download list shows; None when the language is not known."""
    name = native_name(locale)
    if name is not None and locale in MACHINE_TRANSLATED:
        return f"{name} ({MACHINE_TRANSLATED[locale]})"
    return name


def native_name(locale):
    """The language's own name; None when the language is not in the table."""
    if locale in NATIVE_NAMES:
        return NATIVE_NAMES[locale]
    parts = locale.split("_")
    base = NATIVE_NAMES.get(parts[0])
    if base is None:
        return None
    rest = [p for p in parts[1:] if len(p) != 4]  # a script part (Latn) adds nothing readable
    return f"{base} ({rest[-1]})" if rest else base


def qt_file_for(locale, qt_dir):
    """The file of Qt's own texts for \\a locale in \\a qt_dir: qtbase_<locale>.qm,
    else qtbase_<language>.qm; None when Qt has neither (or there is no dir)."""
    if qt_dir is None:
        return None
    exact = qt_dir / f"qtbase_{locale}.qm"
    if exact.is_file():
        return exact
    language = qt_dir / f"qtbase_{locale.split('_')[0]}.qm"
    if language.is_file():
        return language
    return None


def file_entry(path):
    data = path.read_bytes()
    return {"name": path.name, "size": len(data), "sha256": hashlib.sha256(data).hexdigest()}


def make_manifest(app_version, languages):
    """languages: [{"locale", "name", "translated", "total", "files": [Path, ...]}]"""
    entries = []
    for lang in sorted(languages, key=lambda x: x["locale"]):
        entries.append({
            "locale": lang["locale"],
            "name": lang["name"],
            "translated": lang["translated"],
            "total": lang["total"],
            "files": [file_entry(p) for p in lang["files"]],
        })
    return {"format": FORMAT, "app_version": app_version, "languages": entries}


def manifest_bytes(manifest):
    return (json.dumps(manifest, ensure_ascii=False, indent=1) + "\n").encode("utf-8")


# --- finding Qt -------------------------------------------------------------------

def exe_name(name):
    return name + ".exe" if os.name == "nt" else name


def lrelease_in_prefix(prefix):
    candidate = Path(prefix) / "bin" / exe_name("lrelease")
    return candidate if candidate.is_file() else None


def find_lrelease(explicit):
    if explicit:
        path = Path(explicit)
        if path.is_dir():
            path = path / exe_name("lrelease")
        return path if path.is_file() else None
    for var in ("QT_DIR", "QT_ROOT_DIR"):
        if os.environ.get(var):
            found = lrelease_in_prefix(os.environ[var])
            if found:
                return found
    if os.environ.get("Qt6_DIR"):  # <prefix>/lib/cmake/Qt6
        found = lrelease_in_prefix(Path(os.environ["Qt6_DIR"]).resolve().parent.parent.parent)
        if found:
            return found
    cache = REPO / "build" / "CMakeCache.txt"
    if cache.is_file():
        for line in cache.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"^(Qt6LinguistTools_DIR|Qt6_DIR|Qt6Core_DIR):[A-Z]+=(.+)$", line)
            if m:
                found = lrelease_in_prefix(Path(m.group(2)).resolve().parent.parent.parent)
                if found:
                    return found
    found = shutil.which("lrelease")
    return Path(found) if found else None


def app_version_from_cmake():
    text = (REPO / "CMakeLists.txt").read_text(encoding="utf-8", errors="replace")
    m = re.search(r'set\(MIDIEDITOR_RELEASE_VERSION_STRING\s+"([^"]+)"\)', text)
    return m.group(1) if m else None


# --- the run ------------------------------------------------------------------------

def language_files(folder):
    files = []
    for path in sorted(folder.glob("midieditor_*.ts")):
        if path.name == ct.SOURCE_CATALOG_NAME:
            continue
        m = ct.FILE_RE.match(path.name)
        if not m or not ct.LOCALE_RE.match(m.group(1)):
            raise SystemExit(f"{path.name}: the name is not midieditor_<locale>.ts")
        files.append((m.group(1), path))
    return files


def prepare_out(out):
    out.mkdir(parents=True, exist_ok=True)
    others = [p.name for p in out.iterdir() if not any(r.match(p.name) for r in OUTPUT_PATTERNS) or p.is_dir()]
    if others:
        raise SystemExit(f"{out} holds other files ({', '.join(sorted(others))}) - give an empty folder")
    for p in out.iterdir():
        p.unlink()


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", required=True, help="the folder the assets are written to")
    parser.add_argument("--app-version", help="the editor version the assets belong to "
                                              "(default: MIDIEDITOR_RELEASE_VERSION_STRING in CMakeLists.txt)")
    parser.add_argument("--translations", default=str(REPO / "translations"),
                        help="the folder with the midieditor_<locale>.ts files (default: translations/)")
    parser.add_argument("--catalog", help="the source catalog of the release "
                                          "(default: midieditor_en.ts in the translations folder)")
    parser.add_argument("--compatible", action="store_true",
                        help="the language files may hold texts the catalog does not have "
                             "(language files of main for an older release)")
    parser.add_argument("--lrelease", help="path to lrelease (or the folder it is in)")
    parser.add_argument("--qt-translations", help="the folder with Qt's qtbase_<locale>.qm files "
                                                  "(default: <Qt>/translations next to lrelease)")
    parser.add_argument("--no-qt-translations", action="store_true",
                        help="offer no qtbase_<locale>.qm files")
    args = parser.parse_args(argv)
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="backslashreplace")

    # an explicitly empty --app-version (an empty CI variable) is an error, not the default
    app_version = args.app_version if args.app_version is not None else app_version_from_cmake()
    if not app_version or not VERSION_RE.match(app_version):
        print(f"not a release version: {app_version!r} (expected e.g. 3.1.0)")
        return 1
    translations = Path(args.translations)
    catalog_path = Path(args.catalog) if args.catalog else translations / ct.SOURCE_CATALOG_NAME
    try:
        catalog = ct.load_catalog(catalog_path)
    except (ct.CatalogError, OSError) as e:
        print(f"the source catalog cannot be used: {e}")
        return 1
    files = language_files(translations)

    # 1. the check - nothing is written before every file passes
    problems = []
    checked = []
    for locale, path in files:
        file_problems, stats = ct.check_file(path, catalog, compatible=args.compatible)
        problems += file_problems
        name = display_name(locale)
        if name is None:
            problems.append(f"{path.name}: the name of {locale} is not known - add it to NATIVE_NAMES "
                            f"in scripts/build_language_assets.py")
        checked.append((locale, path, stats, name))
    if problems:
        for line in problems:
            print(line)
        print(f"{len(problems)} problem(s) - no asset written")
        return 1

    # 2. Qt
    lrelease = find_lrelease(args.lrelease)
    if files and lrelease is None:
        print("lrelease not found: pass --lrelease <path>, set QT_DIR, or configure build/ with CMake first")
        return 1
    qt_dir = None
    if not args.no_qt_translations and files:
        qt_dir = Path(args.qt_translations) if args.qt_translations else lrelease.resolve().parent.parent / "translations"
        if not qt_dir.is_dir() or not any(qt_dir.glob("qtbase_*.qm")):
            print(f"Qt's own translations (qtbase_*.qm) are not in {qt_dir} - pass --qt-translations <folder> "
                  f"or --no-qt-translations")
            return 1

    # 3. the files
    out = Path(args.out)
    prepare_out(out)
    languages = []
    for locale, path, stats, name in checked:
        qm = out / f"midieditor_{locale}.qm"
        result = subprocess.run([str(lrelease), "-silent", str(path), "-qm", str(qm)])
        if result.returncode != 0 or not qm.is_file():
            print(f"{path.name}: lrelease failed (exit code {result.returncode})")
            return 1
        lang_files = [qm]
        qt_source = qt_file_for(locale, qt_dir)
        if qt_source is not None:
            target = out / f"qtbase_{locale}.qm"
            shutil.copyfile(qt_source, target)
            lang_files.append(target)
        for f in lang_files:
            if f.stat().st_size > MAX_FILE_BYTES:
                print(f"{f.name}: {f.stat().st_size} bytes - more than the editor accepts ({MAX_FILE_BYTES})")
                return 1
        languages.append({"locale": locale, "name": name, "translated": stats["filled"],
                          "total": len(catalog), "files": lang_files})
        qt_note = f", Qt's texts from {qt_source.name}" if qt_source is not None else ", no Qt texts"
        print(f"{locale} ({name}): {stats['filled']} of {len(catalog)} texts{qt_note}")

    shutil.copyfile(catalog_path, out / ct.SOURCE_CATALOG_NAME)
    shutil.copyfile(SCRIPT_DIR / "check_translations.py", out / "check_translations.py")
    data = manifest_bytes(make_manifest(app_version, languages))
    if len(data) > MAX_MANIFEST_BYTES:
        print(f"languages.json would be {len(data)} bytes - more than the editor accepts ({MAX_MANIFEST_BYTES})")
        return 1
    (out / "languages.json").write_bytes(data)
    print(f"{len(languages)} language(s) for {app_version} in {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
