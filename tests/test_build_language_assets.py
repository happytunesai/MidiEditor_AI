#!/usr/bin/env python3
"""Tests for scripts/build_language_assets.py (Phase 54): the manifest the
editor reads (format, sizes, SHA-256, counts), the choice of Qt's file, and a
whole run with Qt's lrelease when one is given (environment variable
MIDIEDITOR_LRELEASE, set by ctest). Registered in ctest as
BuildLanguageAssets; also runs alone: python tests/test_build_language_assets.py
"""

import contextlib
import hashlib
import importlib.util
import io
import json
import os
import tempfile
import unittest
import unittest.mock
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent.parent / "scripts" / "build_language_assets.py"
spec = importlib.util.spec_from_file_location("build_language_assets", SCRIPT)
bla = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bla)

CATALOG = """<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message><source>Open</source><translation type="unfinished"></translation></message>
    <message><source>Save</source><translation type="unfinished"></translation></message>
    <message><source>Close</source><translation type="unfinished"></translation></message>
    <message><source>Quit</source><translation type="unfinished"></translation></message>
</context>
</TS>
"""


def language_ts(locale, translations, extra=""):
    body = "".join(f"    <message><source>{s}</source><translation>{t}</translation></message>\n"
                   for s, t in translations.items())
    return (f'<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE TS>\n'
            f'<TS version="2.1" language="{locale}" sourcelanguage="en">\n'
            f"<context>\n    <name>MainWindow</name>\n{body}{extra}</context>\n</TS>\n")


class BuildLanguageAssetsTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = Path(self.tmp.name)
        self.ts_dir = self.dir / "translations"
        self.ts_dir.mkdir()
        (self.ts_dir / "midieditor_en.ts").write_text(CATALOG, encoding="utf-8")
        self.qt_dir = self.dir / "qt"
        self.qt_dir.mkdir()

    def tearDown(self):
        self.tmp.cleanup()

    def run_main(self, args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = bla.main(args)
        return code, out.getvalue()

    def test_native_names(self):
        self.assertEqual(bla.native_name("de"), "Deutsch")
        self.assertEqual(bla.native_name("zh_CN"), "简体中文")
        self.assertEqual(bla.native_name("de_LU"), "Deutsch (LU)")
        self.assertEqual(bla.native_name("sr_Latn_ME"), "Српски (ME)")
        self.assertIsNone(bla.native_name("xx"))

    def test_a_machine_translated_language_says_so(self):
        marks = {"fr": "traduction automatique"}
        with unittest.mock.patch.object(bla, "MACHINE_TRANSLATED", marks):
            self.assertEqual(bla.display_name("fr"), "Français (traduction automatique)")
            self.assertEqual(bla.display_name("fr_CA"), "Français (Canada)")  # only the file itself
            self.assertEqual(bla.display_name("de"), "Deutsch")
            self.assertIsNone(bla.display_name("xx"))
        for locale in bla.MACHINE_TRANSLATED:
            self.assertLessEqual(len(bla.display_name(locale)), 64)  # LanguageManifest::kMaxNameLength

    def test_qt_file_exact_then_language_then_none(self):
        (self.qt_dir / "qtbase_pt_BR.qm").write_bytes(b"br")
        (self.qt_dir / "qtbase_de.qm").write_bytes(b"de")
        self.assertEqual(bla.qt_file_for("pt_BR", self.qt_dir).name, "qtbase_pt_BR.qm")
        self.assertEqual(bla.qt_file_for("de_AT", self.qt_dir).name, "qtbase_de.qm")
        self.assertEqual(bla.qt_file_for("de", self.qt_dir).name, "qtbase_de.qm")
        self.assertIsNone(bla.qt_file_for("pt", self.qt_dir))
        self.assertIsNone(bla.qt_file_for("fr", None))

    def test_manifest_format(self):
        a = self.dir / "midieditor_de.qm"
        a.write_bytes(b"abc")
        manifest = bla.make_manifest("3.1.0", [
            {"locale": "fr", "name": "Français", "translated": 1, "total": 4, "files": [a]},
            {"locale": "de", "name": "Deutsch", "translated": 3, "total": 4, "files": [a]}])
        self.assertEqual(manifest["format"], 1)
        self.assertEqual(manifest["app_version"], "3.1.0")
        self.assertEqual([x["locale"] for x in manifest["languages"]], ["de", "fr"])
        self.assertEqual(manifest["languages"][0]["files"],
                         [{"name": "midieditor_de.qm", "size": 3, "sha256": hashlib.sha256(b"abc").hexdigest()}])
        data = bla.manifest_bytes(manifest)
        self.assertEqual(json.loads(data.decode("utf-8")), manifest)
        self.assertIn("Français".encode("utf-8"), data)  # UTF-8, not \\u escapes

    def test_bad_version_refused(self):
        for version in ("v3.1.0", "3.1.0-dev", "0.0.0-dev", "3", ""):
            code, out = self.run_main(["--out", str(self.dir / "out"), "--app-version", version,
                                       "--translations", str(self.ts_dir), "--no-qt-translations"])
            self.assertEqual(code, 1, version)

    def test_a_problem_stops_before_anything_is_written(self):
        (self.ts_dir / "midieditor_de.ts").write_text(
            language_ts("de", {"Open": "Öffnen %1"}), encoding="utf-8")
        out_dir = self.dir / "out"
        code, out = self.run_main(["--out", str(out_dir), "--app-version", "3.1.0",
                                   "--translations", str(self.ts_dir), "--no-qt-translations"])
        self.assertEqual(code, 1)
        self.assertIn("placeholders differ", out)
        self.assertFalse(out_dir.exists())

    def test_unknown_language_name_stops(self):
        (self.ts_dir / "midieditor_xx.ts").write_text(language_ts("xx", {"Open": "Opan"}), encoding="utf-8")
        code, out = self.run_main(["--out", str(self.dir / "out"), "--app-version", "3.1.0",
                                   "--translations", str(self.ts_dir), "--no-qt-translations"])
        self.assertEqual(code, 1)
        self.assertIn("NATIVE_NAMES", out)

    def test_out_folder_with_other_files_refused(self):
        out_dir = self.dir / "out"
        out_dir.mkdir()
        (out_dir / "MidiEditorAI-v3.1.0-win64.zip").write_bytes(b"zip")
        with self.assertRaises(SystemExit):
            bla.prepare_out(out_dir)
        self.assertTrue((out_dir / "MidiEditorAI-v3.1.0-win64.zip").exists())

    @unittest.skipUnless(os.environ.get("MIDIEDITOR_LRELEASE"), "MIDIEDITOR_LRELEASE not set")
    def test_full_run_with_lrelease(self):
        (self.ts_dir / "midieditor_de.ts").write_text(
            language_ts("de", {"Open": "Öffnen", "Save": "Speichern", "Close": "Schließen"}),
            encoding="utf-8")
        # a file of main for an older release: one text the release does not have
        (self.ts_dir / "midieditor_pt_BR.ts").write_text(
            language_ts("pt_BR", {"Open": "Abrir", "Newer text": "Texto novo"}), encoding="utf-8")
        (self.ts_dir / "midieditor_fr.ts").write_text(language_ts("fr", {"Quit": "Quitter"}), encoding="utf-8")
        (self.qt_dir / "qtbase_de.qm").write_bytes(b"qt-de")
        (self.qt_dir / "qtbase_pt_BR.qm").write_bytes(b"qt-pt-br")
        out_dir = self.dir / "out"
        common = ["--out", str(out_dir), "--app-version", "3.1.0", "--translations", str(self.ts_dir),
                  "--lrelease", os.environ["MIDIEDITOR_LRELEASE"], "--qt-translations", str(self.qt_dir)]
        code, out = self.run_main(common)
        self.assertEqual(code, 1, out)  # "Newer text" is not in the catalog
        code, out = self.run_main(common + ["--compatible"])
        self.assertEqual(code, 0, out)
        names = sorted(p.name for p in out_dir.iterdir())
        self.assertEqual(names, ["check_translations.py", "languages.json", "midieditor_de.qm",
                                 "midieditor_en.ts", "midieditor_fr.qm", "midieditor_pt_BR.qm",
                                 "qtbase_de.qm", "qtbase_pt_BR.qm"])
        manifest = json.loads((out_dir / "languages.json").read_text(encoding="utf-8"))
        self.assertEqual(manifest["app_version"], "3.1.0")
        by_locale = {x["locale"]: x for x in manifest["languages"]}
        self.assertEqual((by_locale["de"]["translated"], by_locale["de"]["total"]), (3, 4))
        self.assertEqual((by_locale["pt_BR"]["translated"], by_locale["pt_BR"]["total"]), (1, 4))
        self.assertEqual([f["name"] for f in by_locale["fr"]["files"]], ["midieditor_fr.qm"])  # Qt has no fr here
        for lang in manifest["languages"]:
            for f in lang["files"]:
                data = (out_dir / f["name"]).read_bytes()
                self.assertEqual(f["size"], len(data))
                self.assertEqual(f["sha256"], hashlib.sha256(data).hexdigest())
        self.assertEqual((out_dir / "qtbase_de.qm").read_bytes(), b"qt-de")
        # a second run into the same folder replaces its own files
        code, out = self.run_main(common + ["--compatible"])
        self.assertEqual(code, 0, out)


if __name__ == "__main__":
    unittest.main(verbosity=1)
