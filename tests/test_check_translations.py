#!/usr/bin/env python3
"""Unit tests for scripts/check_translations.py (Phase 54): a good language
file passes, and one bad file per rule fails with a line that names the file,
the context and the source text. Registered in ctest as CheckTranslations;
also runs alone: python tests/test_check_translations.py
"""

import importlib.util
import io
import contextlib
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent.parent / "scripts" / "check_translations.py"
spec = importlib.util.spec_from_file_location("check_translations", SCRIPT)
ct = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ct)

CATALOG = """<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Open</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save %1 as %L2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&amp;File</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>See &lt;a href="https://example.org/help"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>First line
Second line </source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write to file:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Bar</source>
        <comment>measure</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
</TS>
"""

# One message per catalog entry, all correct (German)
GOOD = {
    "Open": "<source>Open</source><translation>\u00d6ffnen</translation>",
    "Save": "<source>Save %1 as %L2</source><translation>%1 als %L2 speichern</translation>",
    "File": "<source>&amp;File</source><translation>&amp;Datei</translation>",
    "Link": ("<source>See &lt;a href=\"https://example.org/help\"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;</source>"
             "<translation>Siehe &lt;a href=\"https://example.org/help\"&gt;die &lt;b&gt;Hilfe&lt;/b&gt;&lt;/a&gt;"
             "</translation>"),
    "Lines": "<source>First line\nSecond line </source><translation>Erste Zeile\nZweite Zeile </translation>",
    "FileColon": ("<source>Could not write to file:\n%1</source>"
                  "<translation>Schreiben nicht m\u00f6glich, file:\n%1</translation>"),
    "Plural": ("<source>%n note(s)</source><translation><numerusform>%n Note</numerusform>"
               "<numerusform>%n Noten</numerusform></translation>"),
    "Bar": "<source>Bar</source><comment>measure</comment><translation>Takt</translation>",
}


def ts(messages, language="de"):
    body = ""
    for key, xml in messages.items():
        numerus = ' numerus="yes"' if key == "Plural" else ""
        body += f"    <message{numerus}>{xml}</message>\n"
    return (f'<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE TS>\n'
            f'<TS version="2.1" language="{language}" sourcelanguage="en">\n'
            f"<context>\n    <name>MainWindow</name>\n{body}</context>\n</TS>\n")


def with_message(key, xml):
    messages = dict(GOOD)
    messages[key] = xml
    return messages


class CheckTranslationsTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = Path(self.tmp.name)
        catalog_path = self.dir / "midieditor_en.ts"
        catalog_path.write_text(CATALOG, encoding="utf-8")
        self.catalog = ct.load_catalog(catalog_path)

    def tearDown(self):
        self.tmp.cleanup()

    def check(self, content, name="midieditor_de.ts"):
        path = self.dir / name
        path.write_text(content, encoding="utf-8")
        return ct.check_file(path, self.catalog)

    def assertFails(self, content, expected, name="midieditor_de.ts", context="MainWindow"):
        problems, _ = self.check(content, name)
        self.assertTrue(problems, "expected a problem, got none")
        self.assertTrue(any(expected in p for p in problems), f"'{expected}' not in {problems}")
        for p in problems:
            self.assertTrue(p.startswith(name + ":"), p)
        if context:
            self.assertTrue(any(f"[{context}]" in p for p in problems), problems)

    # --- the good file -------------------------------------------------------

    def test_good_file_passes(self):
        problems, stats = self.check(ts(GOOD))
        self.assertEqual(problems, [])
        self.assertEqual(stats, {"translated": 8, "unfinished": 0, "total": 8, "filled": 8, "unknown": 0})

    def test_unfinished_and_empty_are_counted_not_failed(self):
        messages = with_message("Open", '<source>Open</source><translation type="unfinished"></translation>')
        messages["Bar"] = ('<source>Bar</source><comment>measure</comment>'
                           '<translation type="unfinished">Takt</translation>')
        problems, stats = self.check(ts(messages))
        self.assertEqual(problems, [])
        # "Bar" is marked unfinished but has a text: lrelease builds it, so it is filled
        self.assertEqual(stats, {"translated": 6, "unfinished": 2, "total": 8, "filled": 7, "unknown": 0})

    def test_obsolete_and_vanished_are_skipped(self):
        messages = dict(GOOD)
        messages["Gone"] = '<source>Gone %1 &lt;img src="x"&gt;</source><translation type="vanished">Weg</translation>'
        messages["Old"] = '<source>Old</source><translation type="obsolete">Alt &lt;script&gt;</translation>'
        problems, stats = self.check(ts(messages))
        self.assertEqual(problems, [])
        self.assertEqual(stats["total"], 8)

    # --- the file ----------------------------------------------------------------

    def test_not_well_formed(self):
        problems, _ = self.check(ts(GOOD).replace("</TS>", ""))
        self.assertEqual(len(problems), 1)
        self.assertIn("not well-formed XML", problems[0])

    def test_root_not_ts(self):
        problems, _ = self.check('<?xml version="1.0"?><QM language="de"/>')
        self.assertIn("not <TS>", problems[0])

    def test_entities_refused(self):
        content = ts(GOOD).replace("<!DOCTYPE TS>", '<!DOCTYPE TS [<!ENTITY x "xxxxxxxx">]>')
        problems, _ = self.check(content)
        self.assertIn("entities", problems[0])

    def test_language_attribute_must_match_file_name(self):
        problems, _ = self.check(ts(GOOD, language="fr"))
        self.assertTrue(any('language="fr" does not match' in p for p in problems), problems)

    def test_bad_file_names(self):
        for name in ("midieditor_DE.ts", "midieditor_de-DE.ts", "midieditor_en.ts", "translation_de.ts",
                     "midieditor_de_de.ts"):
            problems, _ = self.check(ts(GOOD), name=name)
            self.assertTrue(problems and "the name is not" in problems[0], (name, problems))

    def test_folder_refuses_qm_files_and_odd_names(self):
        (self.dir / "midieditor_de.qm").write_bytes(b"\x3c\xb8\x64\x18")
        (self.dir / "midieditor_DE.ts").write_text(ts(GOOD), encoding="utf-8")
        (self.dir / "README.md").write_text("x", encoding="utf-8")
        problems = ct.check_folder(self.dir)
        self.assertTrue(any("midieditor_de.qm" in p and "not accepted" in p for p in problems), problems)
        self.assertTrue(any("midieditor_DE.ts" in p for p in problems), problems)
        self.assertEqual(len(problems), 2)

    # --- messages ------------------------------------------------------------------

    def test_unknown_message(self):
        messages = dict(GOOD)
        messages["New"] = "<source>Not in the catalog</source><translation>Neu</translation>"
        self.assertFails(ts(messages), "not in the source catalog")

    def test_comment_is_part_of_the_key(self):
        messages = with_message("Bar", "<source>Bar</source><comment>pub</comment><translation>Kneipe</translation>")
        self.assertFails(ts(messages), "not in the source catalog")

    def test_duplicate_message(self):
        content = ts(GOOD).replace("</context>", "    <message>" + GOOD["Open"] + "</message>\n</context>")
        self.assertFails(content, "appears twice")

    def test_message_in_unknown_context(self):
        content = ts(GOOD).replace("<name>MainWindow</name>", "<name>OtherWindow</name>")
        self.assertFails(content, "not in the source catalog", context="OtherWindow")

    # --- placeholders and plural forms ---------------------------------------------------

    def test_placeholder_missing(self):
        self.assertFails(ts(with_message("Save", "<source>Save %1 as %L2</source><translation>%1 speichern"
                                                 "</translation>")), "placeholders differ")

    def test_placeholder_added(self):
        self.assertFails(ts(with_message("Open", "<source>Open</source><translation>\u00d6ffnen %1"
                                                 "</translation>")), "placeholders differ")

    def test_placeholder_l_dropped(self):
        self.assertFails(ts(with_message("Save", "<source>Save %1 as %L2</source><translation>%1 als %2 "
                                                 "speichern</translation>")), "placeholders differ")

    def test_placeholder_twice(self):
        self.assertFails(ts(with_message("Save", "<source>Save %1 as %L2</source><translation>%1 %1 als %L2"
                                                 "</translation>")), "placeholders differ")

    def test_plural_form_count(self):
        xml = ("<source>%n note(s)</source><translation><numerusform>%n Note</numerusform>"
               "<numerusform>%n Noten</numerusform><numerusform>%n Notenn</numerusform></translation>")
        self.assertFails(ts(with_message("Plural", xml)), "3 plural forms, de has 2")

    def test_plural_form_without_n(self):
        xml = ("<source>%n note(s)</source><translation><numerusform>Eine Note</numerusform>"
               "<numerusform>%n Noten</numerusform></translation>")
        self.assertFails(ts(with_message("Plural", xml)), "placeholders differ")

    def test_plural_form_partly_empty(self):
        xml = ("<source>%n note(s)</source><translation><numerusform>%n Note</numerusform>"
               "<numerusform></numerusform></translation>")
        self.assertFails(ts(with_message("Plural", xml)), "only 1 of 2 plural forms")

    def test_plural_forms_for_one_form_language(self):
        xml = "<source>%n note(s)</source><translation><numerusform>%n \u4e2a\u97f3\u7b26</numerusform></translation>"
        messages = {k: v for k, v in GOOD.items() if k == "Plural"}
        messages["Plural"] = xml
        problems, _ = self.check(ts(messages, language="zh_CN"), name="midieditor_zh_CN.ts")
        self.assertEqual(problems, [])

    def test_language_missing_from_plural_table(self):
        problems, _ = self.check(ts(GOOD, language="xx"), name="midieditor_xx.ts")
        self.assertTrue(any("plural forms for xx is not known" in p for p in problems), problems)

    def test_numerus_flag_must_match(self):
        content = ts(GOOD).replace('<message numerus="yes">', "<message>")
        self.assertFails(content, "plural forms (numerus) differ")

    # --- rich text ------------------------------------------------------------------------

    def test_new_tag(self):
        xml = ("<source>See &lt;a href=\"https://example.org/help\"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;"
               "</source><translation>Siehe &lt;a href=\"https://example.org/help\"&gt;die &lt;b&gt;&lt;i&gt;"
               "Hilfe&lt;/i&gt;&lt;/b&gt;&lt;/a&gt;</translation>")
        self.assertFails(ts(with_message("Link", xml)), "new: i")

    def test_missing_tag(self):
        xml = ("<source>See &lt;a href=\"https://example.org/help\"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;"
               "</source><translation>Siehe &lt;a href=\"https://example.org/help\"&gt;die Hilfe&lt;/a&gt;"
               "</translation>")
        self.assertFails(ts(with_message("Link", xml)), "missing: b")

    def test_tag_in_plain_text(self):
        self.assertFails(ts(with_message("Open", "<source>Open</source><translation>&lt;b&gt;\u00d6ffnen"
                                                 "&lt;/b&gt;</translation>")), "HTML tags differ")

    def test_changed_link(self):
        xml = ("<source>See &lt;a href=\"https://example.org/help\"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;"
               "</source><translation>Siehe &lt;a href=\"https://evil.example/help\"&gt;die &lt;b&gt;Hilfe"
               "&lt;/b&gt;&lt;/a&gt;</translation>")
        self.assertFails(ts(with_message("Link", xml)), "link not in the source: https://evil.example/help")

    def test_added_link_single_quotes(self):
        xml = ("<source>See &lt;a href=\"https://example.org/help\"&gt;the &lt;b&gt;help&lt;/b&gt;&lt;/a&gt;"
               "</source><translation>Siehe &lt;a href='https://example.org/help'&gt;die &lt;b&gt;Hilfe"
               "&lt;/b&gt;&lt;/a&gt; &lt;a href='https://other.example'&gt;&lt;/a&gt;</translation>")
        self.assertFails(ts(with_message("Link", xml)), "link not in the source: https://other.example")

    def test_img_script_style_refused(self):
        for bad in ("&lt;img src=x&gt;", "&lt;script&gt;x&lt;/script&gt;", "&lt;STYLE&gt;x&lt;/STYLE&gt;"):
            xml = f"<source>Open</source><translation>\u00d6ffnen {bad}</translation>"
            self.assertFails(ts(with_message("Open", xml)), "not allowed in a translation")

    def test_javascript_and_file_scheme_refused(self):
        for bad in ("javascript:alert(1)", "file:///c:/x"):
            xml = f"<source>Open</source><translation>\u00d6ffnen {bad}</translation>"
            self.assertFails(ts(with_message("Open", xml)), "not allowed in a translation")

    def test_file_colon_allowed_as_often_as_in_source(self):
        xml = ("<source>Could not write to file:\n%1</source>"
               "<translation>file: file:\n%1</translation>")
        self.assertFails(ts(with_message("FileColon", xml)), "not allowed in a translation: file:")

    # --- accelerators, whitespace, control characters, length -------------------------------

    def test_accelerator_missing(self):
        self.assertFails(ts(with_message("File", "<source>&amp;File</source><translation>Datei</translation>")),
                         "& accelerators")

    def test_accelerator_added(self):
        self.assertFails(ts(with_message("Open", "<source>Open</source><translation>&amp;\u00d6ffnen"
                                                 "</translation>")), "& accelerators")

    def test_literal_ampersands_and_entities_are_not_accelerators(self):
        self.assertEqual(ct.accelerators("Import && Sync"), 0)
        self.assertEqual(ct.accelerators("A &nbsp; B &middot; &#x1F7E2; C & D"), 0)
        self.assertEqual(ct.accelerators("&File"), 1)

    def test_leading_whitespace(self):
        self.assertFails(ts(with_message("Open", "<source>Open</source><translation> \u00d6ffnen</translation>")),
                         "leading whitespace")

    def test_trailing_whitespace(self):
        xml = "<source>First line\nSecond line </source><translation>Erste Zeile\nZweite Zeile</translation>"
        self.assertFails(ts(with_message("Lines", xml)), "trailing whitespace")

    def test_line_breaks(self):
        xml = "<source>First line\nSecond line </source><translation>Erste Zeile Zweite Zeile </translation>"
        self.assertFails(ts(with_message("Lines", xml)), "line breaks")

    def test_control_character_as_byte_element(self):
        xml = '<source>Open</source><translation>\u00d6ff<byte value="x7"/>nen</translation>'
        self.assertFails(ts(with_message("Open", xml)), "unexpected element")

    def test_control_character_c1(self):
        xml = "<source>Open</source><translation>\u00d6ff\u0085nen</translation>"
        self.assertFails(ts(with_message("Open", xml)), "control characters: U+0085")

    def test_tab_not_in_source(self):
        xml = "<source>Open</source><translation>\u00d6ff\tnen</translation>"
        self.assertFails(ts(with_message("Open", xml)), "tab character")

    def test_too_long(self):
        xml = "<source>Open</source><translation>" + "x" * 77 + "</translation>"
        self.assertFails(ts(with_message("Open", xml)), "too long: 77 characters, at most 76")
        xml = "<source>Open</source><translation>" + "x" * 76 + "</translation>"
        problems, _ = self.check(ts(with_message("Open", xml)))
        self.assertEqual(problems, [])

    # --- the command line ---------------------------------------------------------------------

    def test_main_exit_codes(self):
        good = self.dir / "midieditor_de.ts"
        good.write_text(ts(GOOD), encoding="utf-8")
        bad = self.dir / "midieditor_fr.ts"
        bad.write_text(ts(with_message("Open", "<source>Open</source><translation>Ouvrir %1</translation>"),
                          language="fr"), encoding="utf-8")
        catalog = str(self.dir / "midieditor_en.ts")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(ct.main([str(good), "--catalog", catalog]), 0)
        self.assertIn("midieditor_de.ts: 8 translated, 0 unfinished, 8 total", out.getvalue())
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(ct.main([str(good), str(bad), "--catalog", catalog]), 1)
        self.assertIn('midieditor_fr.ts: [MainWindow] "Open": placeholders differ', out.getvalue())

    def run_main(self, args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = ct.main(args)
        return code, out.getvalue()

    def test_main_cannot_run_is_exit_code_2(self):
        good = self.dir / "midieditor_de.ts"
        good.write_text(ts(GOOD), encoding="utf-8")
        catalog = str(self.dir / "midieditor_en.ts")
        code, out = self.run_main([str(good), "--catalog", str(self.dir / "missing_en.ts")])
        self.assertEqual(code, 2)
        self.assertIn("the source catalog is missing", out)
        code, out = self.run_main([str(self.dir / "midieditor_it.ts"), "--catalog", catalog])
        self.assertEqual(code, 2)
        self.assertIn("no such file", out)
        broken = self.dir / "broken_en.ts"
        broken.write_text("<TS><context>", encoding="utf-8")
        code, out = self.run_main([str(good), "--catalog", str(broken)])
        self.assertEqual(code, 2)
        self.assertIn("cannot be used", out)

    # --- --compatible: a file made for another version ----------------------------------------

    def test_compatible_counts_texts_the_catalog_does_not_have(self):
        messages = dict(GOOD)
        messages["Newer"] = "<source>A text of a newer version</source><translation>Neuer Text</translation>"
        messages["Newer2"] = "<source>Another new text %1</source><translation>Noch einer %1</translation>"
        content = ts(messages)
        problems, _ = self.check(content)
        self.assertEqual(len([p for p in problems if "not in the source catalog" in p]), 2)
        path = self.dir / "midieditor_de.ts"
        problems, stats = ct.check_file(path, self.catalog, compatible=True)
        self.assertEqual(problems, [])
        self.assertEqual(stats["unknown"], 2)
        self.assertEqual(stats["filled"], 8)

    def test_compatible_keeps_every_other_rule(self):
        messages = with_message("Save", "<source>Save %1 as %L2</source><translation>%1 speichern</translation>")
        messages["Newer"] = "<source>A text of a newer version</source><translation>Neu</translation>"
        self.check(ts(messages))
        problems, stats = ct.check_file(self.dir / "midieditor_de.ts", self.catalog, compatible=True)
        self.assertEqual(len(problems), 1)
        self.assertIn("placeholders differ", problems[0])
        self.assertEqual(stats["unknown"], 1)
        # an older file: catalog texts it lacks are simply not translated
        older = {k: v for k, v in GOOD.items() if k not in ("Lines", "Bar")}
        problems, stats = self.check(ts(older))
        self.assertEqual(problems, [])
        self.assertEqual(stats["filled"], 6)

    def test_compatible_on_the_command_line(self):
        messages = dict(GOOD)
        messages["Newer"] = "<source>A text of a newer version</source><translation>Neu</translation>"
        path = self.dir / "midieditor_de.ts"
        path.write_text(ts(messages), encoding="utf-8")
        catalog = str(self.dir / "midieditor_en.ts")
        code, out = self.run_main([str(path), "--catalog", catalog])
        self.assertEqual(code, 1)
        code, out = self.run_main([str(path), "--catalog", catalog, "--compatible"])
        self.assertEqual(code, 0, out)
        self.assertIn("1 not in this catalog", out)
        self.assertIn("all language files pass", out)

    def test_runs_outside_the_repository(self):
        # The release page offers check_translations.py and midieditor_en.ts: downloaded into one
        # folder, the script finds the catalog next to itself and needs nothing but Python.
        folder = self.dir / "download"
        folder.mkdir()
        shutil.copy(SCRIPT, folder / "check_translations.py")
        shutil.copy(self.dir / "midieditor_en.ts", folder / "midieditor_en.ts")
        work = self.dir / "work"
        work.mkdir()
        (work / "midieditor_de.ts").write_text(ts(GOOD), encoding="utf-8")
        result = subprocess.run([sys.executable, "-I", str(folder / "check_translations.py"), "midieditor_de.ts"],
                                cwd=str(work), capture_output=True, text=True, encoding="utf-8")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("midieditor_de.ts: 8 translated", result.stdout)
        # no file given outside the repository: told how to call it
        result = subprocess.run([sys.executable, "-I", str(folder / "check_translations.py")],
                                cwd=str(work), capture_output=True, text=True, encoding="utf-8")
        self.assertEqual(result.returncode, 2, result.stdout)

    # --- the English plural forms built into the editor ---------------------------

    def plurals(self, forms_xml, extra=""):
        path = self.dir / ct.ENGLISH_PLURALS_NAME
        path.write_text('<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE TS>\n'
                        '<TS version="2.1" language="en" sourcelanguage="en">\n'
                        "<context>\n    <name>MainWindow</name>\n"
                        f'    <message numerus="yes"><source>%n note(s)</source>{forms_xml}</message>\n'
                        f"{extra}</context>\n</TS>\n", encoding="utf-8")
        return ct.check_english_plurals(path, self.catalog)

    def test_english_plurals_pass(self):
        problems, entries = self.plurals("<translation><numerusform>%n note</numerusform>"
                                         "<numerusform>%n notes</numerusform></translation>")
        self.assertEqual(problems, [])
        self.assertEqual(entries, 1)

    def test_english_plurals_missing_file_or_entry(self):
        problems, _ = ct.check_english_plurals(self.dir / "absent.ts", self.catalog)
        self.assertTrue(problems and "missing" in problems[0], problems)
        path = self.dir / ct.ENGLISH_PLURALS_NAME
        path.write_text('<?xml version="1.0" encoding="utf-8"?>\n<TS version="2.1" language="en"></TS>\n',
                        encoding="utf-8")
        problems, _ = ct.check_english_plurals(path, self.catalog)
        self.assertTrue(any("%n note(s)" in p and "no English forms" in p for p in problems), problems)

    def test_english_plurals_need_both_forms_finished(self):
        problems, _ = self.plurals("<translation><numerusform>%n note</numerusform>"
                                   "<numerusform></numerusform></translation>")
        self.assertTrue(any("both English forms" in p for p in problems), problems)
        problems, _ = self.plurals('<translation type="unfinished"><numerusform>%n note</numerusform>'
                                   "<numerusform>%n notes</numerusform></translation>")
        self.assertTrue(any("draft" in p for p in problems), problems)

    def test_english_plurals_forms_follow_the_rules(self):
        problems, _ = self.plurals("<translation><numerusform>one note</numerusform>"
                                   "<numerusform>%n notes</numerusform></translation>")
        self.assertTrue(any("placeholders differ" in p for p in problems), problems)

    def test_english_plurals_hold_only_texts_with_a_count(self):
        problems, _ = self.plurals("<translation><numerusform>%n note</numerusform>"
                                   "<numerusform>%n notes</numerusform></translation>",
                                   extra="    <message><source>Open</source><translation>Open</translation>"
                                         "</message>\n"
                                         '    <message numerus="yes"><source>%n bar(s)</source><translation>'
                                         "<numerusform>%n bar</numerusform><numerusform>%n bars</numerusform>"
                                         "</translation></message>\n")
        self.assertTrue(any('"Open"' in p and "only texts with a count" in p for p in problems), problems)
        self.assertTrue(any('"%n bar(s)"' in p and "not in the source catalog" in p for p in problems), problems)

    def test_folder_accepts_the_english_plural_file(self):
        (self.dir / ct.ENGLISH_PLURALS_NAME).write_text("<TS/>", encoding="utf-8")
        self.assertEqual(ct.check_folder(self.dir), [])


if __name__ == "__main__":
    unittest.main(verbosity=1)
