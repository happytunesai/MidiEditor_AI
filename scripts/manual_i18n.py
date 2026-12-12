#!/usr/bin/env python3
"""Offer the website and the manual (manual/) in other languages.

The English pages in manual/ are the only source. Their texts are split into
segments and kept in one catalog per page and language; translated pages are
generated from the English pages and the catalogs. Generated pages are never
edited by hand and never committed (see .gitignore).

  manual_i18n/<lang>/<page>.json    the texts of one page (page = file name
                                    without .html): English source and
                                    translation, in document order
  manual_i18n/<lang>/_common.json   texts that many pages share: the top
                                    navigation, the footer, the texts of the
                                    shared scripts (sidebar, lightbox, theme
                                    preview, language switcher) and the notice
                                    on every generated page

Subcommands:

  extract [lang ...]   read the English pages and write or update the
                       catalogs. A translation whose source still exists is
                       kept (also when the text moved between a page and
                       _common.json); new texts appear untranslated; texts that
                       left the pages are dropped (git keeps their history).
                       The output is deterministic: a run without changes to
                       the pages changes no file.
  check [lang ...]     check every translation against its source: one line
                       per problem (file, source, what is wrong), then the
                       coverage per language and page
  build [lang ...]     write the translated pages to <out>/<folder>/ and
                       <out>/languages.json (read by the language switcher in
                       site.js). A page is written for a language when enough
                       of its own texts are translated; every link to a page
                       a language does not have leads to the English page.
        --out DIR        the site folder (default: manual). The generated
                         pages load the English site's assets through ../, so
                         DIR must be manual/ or a copy of it.
        --threshold N    share of a page's own texts (by characters) that
                         must be translated (default 0.5)
        --all            write every page, whatever its coverage
        --pseudo         also write the pseudo language to <out>/xx/: every
                         translatable text visibly altered, every page
        --sitemap        also rewrite <out>/sitemap.xml: the English entries
                         stay; each page with language versions gets
                         xhtml:link alternates, and each language version an
                         entry of its own. For the deployment only - it
                         changes the tracked manual/sitemap.xml
  stats [lang ...]     the coverage table only (--markdown for a CI summary)
  selftest             prove on the real pages that the tool works: no
                       network, writes only into a temporary folder

Languages: de, es, fr, zh_CN (zh-cn and zh-CN are accepted too); without a
language every language is processed. The guide for translators is
manual_i18n/README.md.

Exit codes:
  0  fine
  1  problems found (check: a translation breaks a rule; selftest: a test
     failed)
  2  the command could not run (wrong command line, a catalog file that
     cannot be read for extract/build - build then writes nothing -, the
     manual folder missing)

Needs nothing beyond the Python 3 standard library.
"""

import argparse
import html
import html.entities
import json
import posixpath
import re
import shutil
import sys
import tempfile
import xml.etree.ElementTree as ET
from collections import Counter, OrderedDict, namedtuple
from pathlib import Path
from urllib.parse import unquote

SCRIPT_DIR = Path(__file__).resolve().parent
REPO = SCRIPT_DIR.parent
MANUAL = REPO / "manual"
CATALOGS = REPO / "manual_i18n"
TRANSLATIONS = REPO / "translations"

# The site's address (manual/CNAME). Used for rel="canonical", hreflang and
# og:url of the generated pages.
BASE_URL = "https://midieditor-ai.de/"

EXIT_OK = 0
EXIT_PROBLEMS = 1
EXIT_CANNOT_RUN = 2

# code:      catalog folder and command-line name (the app's locale)
# folder:    URL folder of the generated pages
# html_lang: <html lang>, hreflang
# name:      the language's own name, shown in the language switcher
# ts_locale: translations/midieditor_<ts_locale>.ts - the app's own texts,
#            used for the hints (None: no hints)
Language = namedtuple("Language", "code folder html_lang name ts_locale")

LANGUAGES = (
    Language("de", "de", "de", "Deutsch", "de"),
    Language("es", "es", "es", "Español", "es"),
    Language("fr", "fr", "fr", "Français", "fr"),
    Language("zh_CN", "zh-cn", "zh-CN", "简体中文", "zh_CN"),
)
PSEUDO = Language("xx", "xx", "en-XA", "Pseudo (xx)", None)

# Pages of manual/ that are never translated, with the reason.
EXCLUDED_PAGES = OrderedDict([
    ("changelog.html", "generated from CHANGELOG.md by scripts/build_changelog.py on every "
                       "deployment; English only (release notes)"),
    ("404.html", "GitHub Pages shows only the site's root 404.html, for every missing address - "
                 "a copy in a language folder would never be shown"),
    ("guitar-pro.html", "redirect page (meta refresh) to supported-files.html#guitar-pro, kept "
                        "for old links; no content"),
    ("introduction.html", "redirect page to docs-index.html, kept for old links; no content"),
    ("record.html", "redirect page to playback.html#recording, kept for old links; no content"),
    ("menu-edit.html", "redirect page to editor-and-components.html#edit, kept for old links"),
    ("menu-file.html", "redirect page to editor-and-components.html#file, kept for old links"),
    ("menu-midi.html", "redirect page to editor-and-components.html#midi, kept for old links"),
    ("menu-playback.html", "redirect page to playback.html, kept for old links"),
    ("menu-reference.html", "redirect page to editor-and-components.html#menu, kept for old links"),
    ("menu-view.html", "redirect page to editor-and-components.html#view, kept for old links"),
])
EXCLUDED_PREFIXES = (
    ("google", "site verification files for Google Search Console"),
)

# Scripts with texts a reader sees. Each language folder gets a copy with the
# texts translated and the links adjusted; the generated pages load the copy
# (the English site keeps loading the original).
TRANSLATED_SCRIPTS = ("navigation.js", "site.js", "lightbox.js")

# Classes whose element (with everything inside) is never translated, like
# translate="no". A page author adds class="notranslate" or translate="no".
# <code> is never translated either, unless it carries translate="yes" (see
# is_protected).
NOTRANSLATE_CLASSES = {
    "notranslate": "the general switch for page authors",
    "id-cell": "the action identifiers in the shortcut tables (shortcuts.html): names the "
               "settings file uses, not words",
}

# A text that occurs on at least this many pages goes into _common.json.
COMMON_MIN_PAGES = 3
DEFAULT_THRESHOLD = 0.5

# The notice at the top of every generated page. build gives the <a> the
# address of the English page.
NOTICE_SOURCE = "This page is an automatic translation. The <a>English page</a> is the reference."

# ---------------------------------------------------------------------------
# HTML tokenizer: a small tree with source offsets. Nothing is ever
# re-serialised; generated pages are the English bytes with spans replaced.
# ---------------------------------------------------------------------------

WS = " \t\r\n\f"
VOID = set("area base br col embed hr img input link meta param source track wbr".split())
RAW = {"script", "style"}
RCDATA = {"title", "textarea"}
INLINE = set("a abbr b bdi bdo br cite code data del dfn em i img input ins kbd label mark q s "
             "samp small span strong sub sup time u var wbr".split())
# Elements whose content is never translated (head: only <title> and some
# <meta> are read). Their own attributes still are, unless translate="no".
NO_CONTENT = set("script style pre svg math select option datalist textarea template iframe "
                 "object canvas noscript".split())
P_CLOSERS = set("address article aside blockquote details dialog div dl fieldset figcaption "
                "figure footer form h1 h2 h3 h4 h5 h6 header hgroup hr main menu nav ol p pre "
                "section table ul".split())

NAME_RE = re.compile(r"[A-Za-z][A-Za-z0-9:-]*")
# Inside tags only the HTML whitespace counts (as in a browser), never
# Python's Unicode \s: "title= "..."" is no quoted value for a browser.
HWS = r"[ \t\n\f\r]"
ATTR_RE = re.compile(r"""([^ \t\n\f\r"'<>/=]+)(?:%s*=%s*(?:"([^"]*)"|'([^']*)'|([^ \t\n\f\r"'=<>`]+)))?"""
                     % (HWS, HWS))
END_TAG_RE = re.compile(r"</([A-Za-z][A-Za-z0-9:-]*)%s*>" % HWS)
ENTITY_RE = re.compile(r"&(?:[A-Za-z][A-Za-z0-9]*|#[0-9]+|#[xX][0-9A-Fa-f]+);")
RAW_AMP_RE = re.compile(r"&(?![A-Za-z][A-Za-z0-9]*;|#[0-9]+;|#[xX][0-9A-Fa-f]+;)(?=[A-Za-z0-9#])")
NAMED_ENTITY_RE = re.compile(r"&([A-Za-z][A-Za-z0-9]*);")
TAG_STRIP_RE = re.compile(r"<[^>]*>")
# A segment holds at least one word: two letters in a row.
WORD_RE = re.compile(r"[^\W\d_]{2}")
SCHEME_RE = re.compile(r"^[A-Za-z][A-Za-z0-9+.-]*:")

Attr = namedtuple("Attr", "name value vstart vend quote")


class Node(object):
    __slots__ = ("kind", "name", "start", "end", "tag_end", "inner_end", "attrs", "children",
                 "parent", "inl", "selfclose")

    def __init__(self, kind, name, start):
        self.kind = kind          # root, el, text, raw, comment, doctype
        self.name = name
        self.start = start
        self.end = None
        self.tag_end = start      # end of the start tag
        self.inner_end = None     # start of the end tag (or where it was closed)
        self.attrs = []
        self.children = []
        self.parent = None
        self.inl = None
        self.selfclose = False    # written as <name ... /> (a browser ignores the / on a non-void element)


def parse_start_tag(text, lt):
    m = NAME_RE.match(text, lt + 1)
    if not m:
        return None
    name = m.group(0).lower()
    pos = m.end()
    n = len(text)
    if pos < n and text[pos] not in WS and text[pos] not in "/>":
        return None
    attrs = []
    while True:
        while pos < n and text[pos] in WS:
            pos += 1
        if pos >= n:
            return None
        if text[pos] == ">":
            return name, attrs, pos + 1, False
        if text.startswith("/>", pos):
            return name, attrs, pos + 2, True
        if text[pos] == "/":
            pos += 1
            continue
        am = ATTR_RE.match(text, pos)
        if not am or am.end() == pos:
            return None
        if am.group(2) is not None:
            value, vstart, quote = am.group(2), am.start(2), '"'
        elif am.group(3) is not None:
            value, vstart, quote = am.group(3), am.start(3), "'"
        elif am.group(4) is not None:
            value, vstart, quote = am.group(4), am.start(4), ""
        else:
            value, vstart, quote = None, None, None
        vend = None if vstart is None else vstart + len(value)
        attrs.append(Attr(am.group(1).lower(), value, vstart, vend, quote))
        pos = am.end()


class _Parser(object):
    def __init__(self, text):
        self.text = text
        self.root = Node("root", "#root", 0)
        self.stack = [self.root]
        self.errors = []
        self.tstart = 0

    def append(self, node):
        node.parent = self.stack[-1]
        self.stack[-1].children.append(node)

    def flush(self, upto):
        if upto > self.tstart:
            t = Node("text", "#text", self.tstart)
            t.end = upto
            self.append(t)
        self.tstart = upto

    def close_from(self, index, at, end=None):
        while len(self.stack) > index:
            node = self.stack.pop()
            explicit = len(self.stack) == index and end is not None
            node.inner_end = at
            node.end = end if explicit else at
            if not explicit:
                self.errors.append((at, "<%s> is not closed" % node.name))

    def implied_close(self, name, at):
        st = self.stack

        def find(targets, boundaries):
            for i in range(len(st) - 1, 0, -1):
                nm = st[i].name
                if nm in targets:
                    return i
                if nm in boundaries:
                    return None
            return None

        idx = None
        if name in P_CLOSERS:
            for i in range(len(st) - 1, 0, -1):
                if st[i].name == "p":
                    idx = i
                    break
                if st[i].name not in INLINE:
                    break
        elif name == "li":
            idx = find({"li"}, {"ul", "ol", "menu"})
        elif name in ("dt", "dd"):
            idx = find({"dt", "dd"}, {"dl"})
        elif name in ("td", "th"):
            idx = find({"td", "th"}, {"tr", "table"})
        elif name == "tr":
            idx = find({"tr"}, {"table", "thead", "tbody", "tfoot"})
        elif name in ("thead", "tbody", "tfoot"):
            idx = find({"thead", "tbody", "tfoot"}, {"table"})
        elif name == "option":
            idx = find({"option"}, {"select", "datalist"})
        if idx is not None:
            self.close_from(idx, at)

    def end_tag(self, name, lt, end):
        if name in VOID:
            self.errors.append((lt, "</%s> is not a valid end tag" % name))
            return
        for i in range(len(self.stack) - 1, 0, -1):
            if self.stack[i].name == name:
                self.close_from(i, lt, end)
                return
        self.errors.append((lt, "</%s> has no opening tag" % name))

    def run(self):
        text = self.text
        n = len(text)
        pos = 0
        while True:
            lt = text.find("<", pos)
            if lt < 0:
                break
            if text.startswith("<!--", lt):
                self.flush(lt)
                j = text.find("-->", lt + 4)
                end = n if j < 0 else j + 3
                if j < 0:
                    self.errors.append((lt, "a comment is not closed"))
                c = Node("comment", "#comment", lt)
                c.end = end
                self.append(c)
                pos = self.tstart = end
                continue
            if text.startswith("<!", lt) or text.startswith("<?", lt):
                self.flush(lt)
                j = text.find(">", lt)
                end = n if j < 0 else j + 1
                d = Node("doctype", "#doctype", lt)
                d.end = end
                self.append(d)
                pos = self.tstart = end
                continue
            m = END_TAG_RE.match(text, lt)
            if m:
                self.flush(lt)
                self.end_tag(m.group(1).lower(), lt, m.end())
                pos = self.tstart = m.end()
                continue
            st = parse_start_tag(text, lt)
            if st is None:
                self.errors.append((lt, "a '<' that starts no tag (write &lt;)"))
                pos = lt + 1
                continue
            name, attrs, tag_end, selfclose = st
            self.flush(lt)
            self.implied_close(name, lt)
            el = Node("el", name, lt)
            el.attrs = attrs
            el.tag_end = tag_end
            el.selfclose = selfclose
            self.append(el)
            pos = self.tstart = tag_end
            if name in VOID or selfclose:
                el.inner_end = el.end = tag_end
                continue
            self.stack.append(el)
            if name in RAW or name in RCDATA:
                cm = re.compile(r"</%s%s*>" % (name, HWS), re.I).search(text, tag_end)
                cstart = n if cm is None else cm.start()
                if cstart > tag_end:
                    r = Node("raw", "#raw", tag_end)
                    r.end = cstart
                    r.parent = el
                    el.children.append(r)
                if cm is None:
                    self.close_from(len(self.stack) - 1, n)
                    pos = self.tstart = n
                else:
                    self.close_from(len(self.stack) - 1, cm.start(), cm.end())
                    pos = self.tstart = cm.end()
        self.flush(n)
        self.close_from(1, n)
        self.root.inner_end = self.root.end = n
        return self.root, self.errors


def parse_html(text):
    """(root, errors) of an HTML document or fragment."""
    return _Parser(text).run()


def iter_nodes(node):
    for ch in node.children:
        yield ch
        if ch.children:
            for sub in iter_nodes(ch):
                yield sub


def iter_elements(node):
    for n in iter_nodes(node):
        if n.kind == "el":
            yield n


def attr_value(el, name):
    for a in el.attrs:
        if a.name == name:
            return a.value
    return None


def classes(el):
    return set((attr_value(el, "class") or "").split())


def find_element(root, name):
    for el in iter_elements(root):
        if el.name == name:
            return el
    return None


def is_notranslate(el):
    if (attr_value(el, "translate") or "").strip().lower() == "no":
        return True
    return bool(classes(el) & set(NOTRANSLATE_CLASSES))


def is_translate_yes(el):
    return (attr_value(el, "translate") or "").strip().lower() == "yes"


def is_protected(el):
    """An inline element whose content a translation must keep unchanged:
    <code> and everything marked notranslate. translate="yes" lifts the
    protection of <code> - for text in <code> that the program itself shows
    translated (the tags of the time display). translate="no" and the
    notranslate classes win over translate="yes" on the same element.

    A protected element protects everything inside it: a translate="yes"
    below a translate="no" or a plain <code> stays unchanged (the HTML rule
    would let the nearest attribute decide; the pages never need that, and
    every user of this function stops at the outer element)."""
    if is_notranslate(el):
        return True
    return el.name == "code" and not is_translate_yes(el)


def is_label(el):
    """An element whose text names something in the program (for the hints):
    <b>, and <code translate="yes">."""
    return el.name == "b" or (el.name == "code" and is_translate_yes(el) and not is_notranslate(el))


def inline_only(el):
    if el.inl is None:
        el.inl = (el.name in INLINE and el.name not in NO_CONTENT and
                  all(ch.kind == "text" or (ch.kind == "el" and inline_only(ch))
                      for ch in el.children))
    return el.inl


def collapse(s):
    return re.sub(r"[ \t\r\n\f]+", " ", s).strip(" ")


def visible(fragment):
    """The text a reader sees of an HTML fragment (tags removed, entities decoded)."""
    return collapse(html.unescape(TAG_STRIP_RE.sub("", fragment)))


HEX_COLOR_RE = re.compile(r"#(?:[0-9A-Fa-f]{8}|[0-9A-Fa-f]{6}|[0-9A-Fa-f]{3,4})\b")


def has_words(raw):
    return bool(WORD_RE.search(HEX_COLOR_RE.sub(" ", ENTITY_RE.sub(" ", raw))))


def apply_edits(text, edits):
    """Replace (start, end, new) spans; the spans must not overlap."""
    if not edits:
        return text
    edits = sorted(edits, key=lambda e: (e[0], e[1]))
    out = []
    pos = 0
    for start, end, new in edits:
        if start < pos:
            raise ValueError("overlapping edits at offset %d" % start)
        out.append(text[pos:start])
        out.append(new)
        pos = end
    out.append(text[pos:])
    return "".join(out)


def short(text, limit=80):
    text = text.replace("\\", "\\\\").replace("\n", "\\n").replace("\t", "\\t")
    return text if len(text) <= limit else text[: limit - 3] + "..."


# ---------------------------------------------------------------------------
# Segments of a page
# ---------------------------------------------------------------------------

TRANSLATABLE_ATTRS = ("alt", "title", "aria-label", "placeholder")
META_CONTENT = {"description", "og:title", "og:description", "twitter:title", "twitter:description"}


class Seg(object):
    __slots__ = ("kind", "key", "start", "end", "quote", "context", "labels")

    def __init__(self, kind, key, start, end, quote, context, labels):
        self.kind = kind          # text, attr, title
        self.key = key
        self.start = start
        self.end = end
        self.quote = quote        # attr: the quote character ("" = unquoted)
        self.context = context
        self.labels = labels      # texts of label elements (is_label, for the hints)


def label_text(fragment):
    return visible(fragment).strip()


def extract_segments(text, root):
    """The segments of a page in document order. See manual_i18n/README.md
    ("What a segment is")."""
    segs = []

    def words_in(nodes, with_protected=False):
        parts = []

        def collect(node):
            if node.kind == "text":
                parts.append(text[node.start:node.end])
            elif node.kind == "el" and (with_protected or not is_protected(node)):
                for ch in node.children:
                    collect(ch)
        for nd in nodes:
            collect(nd)
        return has_words(" ".join(parts))

    def attr_seg(a, context):
        if a.value is None or not has_words(a.value):
            return
        v = a.value
        lead = len(v) - len(v.lstrip(WS))
        trail = len(v) - len(v.rstrip(WS))
        segs.append(Seg("attr", collapse(v), a.vstart + lead, a.vend - trail, a.quote, context, []))

    def own_attrs(el):
        for a in el.attrs:
            if a.name in TRANSLATABLE_ATTRS:
                attr_seg(a, "attr:%s %s" % (a.name, el.name))

    def attrs_deep(el):
        if el.kind != "el" or is_notranslate(el):
            return
        own_attrs(el)
        if el.name in NO_CONTENT:
            return
        for ch in el.children:
            attrs_deep(ch)

    def head(el):
        for ch in iter_elements(el):
            if ch.name == "title" and ch.children and ch.children[0].kind == "raw":
                r = ch.children[0]
                raw = text[r.start:r.end]
                if has_words(raw):
                    lead = len(raw) - len(raw.lstrip(WS))
                    trail = len(raw) - len(raw.rstrip(WS))
                    segs.append(Seg("title", collapse(raw), r.start + lead, r.end - trail, None,
                                    "title", []))
            elif ch.name == "meta":
                kind = (attr_value(ch, "name") or attr_value(ch, "property") or "").lower()
                if kind in META_CONTENT and not is_notranslate(ch):
                    for a in ch.attrs:
                        if a.name == "content":
                            attr_seg(a, "meta:" + kind)

    def is_blank(node):
        return node.kind == "text" and not text[node.start:node.end].strip(WS)

    def inside_protected(el, top):
        """True when el or an element between el and top (both included) is
        protected - its text cannot be changed, so it is no label."""
        node = el
        while node is not None:
            if node.kind == "el" and is_protected(node):
                return True
            if node is top:
                break
            node = node.parent
        return False

    def flush(items, ctx, in_label):
        # in_label: the whole segment is the text of a label element (is_label)
        items = list(items)
        # A list of elements with nothing but spaces or separators (|, +,
        # &middot;) between them - menu links, footer links, the keys of a
        # shortcut - is not a sentence: each element is a segment of its own.
        elements = [it for it in items if it.kind == "el"]
        if len(elements) >= 2 and not any(
                it.kind == "text" and has_words(text[it.start:it.end]) for it in items):
            for el in elements:
                flush([el], ctx, in_label)
            return
        # Elements without any word at the start or the end (an icon, a <br>,
        # an image) stay outside the segment; <code> with words stays inside,
        # it is part of the sentence.
        while items:
            first = items[0]
            if is_blank(first):
                items.pop(0)
            elif first.kind == "el" and not words_in([first], True):
                attrs_deep(first)
                items.pop(0)
            else:
                break
        while items:
            last = items[-1]
            if is_blank(last):
                items.pop()
            elif last.kind == "el" and not words_in([last], True):
                attrs_deep(last)
                items.pop()
            else:
                break
        if not items:
            return
        if not words_in(items):
            for it in items:
                attrs_deep(it)
            return
        if len(items) == 1 and items[0].kind == "el" and not is_protected(items[0]):
            el = items[0]
            own_attrs(el)
            flush(el.children, ctx + ">" + el.name, in_label or is_label(el))
            return
        start = items[0].start
        end = items[-1].end
        if items[0].kind == "text":
            raw = text[items[0].start:items[0].end]
            start += len(raw) - len(raw.lstrip(WS))
        if items[-1].kind == "text":
            raw = text[items[-1].start:items[-1].end]
            end -= len(raw) - len(raw.rstrip(WS))
        key = collapse(text[start:end])
        labels = []
        if in_label:
            labels.append(label_text(key))
        for it in items:
            if it.kind != "el":
                continue
            for el in [it] + list(iter_elements(it)):
                if is_label(el) and not inside_protected(el, it):
                    lt = label_text(text[el.tag_end:el.inner_end])
                    if lt and lt not in labels:
                        labels.append(lt)
        segs.append(Seg("text", key, start, end, None, ctx, labels))

    def visit(el):
        if is_notranslate(el):
            return
        if el.name == "head":
            head(el)
            return
        own_attrs(el)
        if el.name in NO_CONTENT:
            return
        walk(el, el.name)

    def walk(container, ctx):
        run = []
        for ch in container.children:
            if ch.kind == "text" or (ch.kind == "el" and inline_only(ch)):
                run.append(ch)
            else:
                flush(run, ctx, False)
                run = []
                if ch.kind == "el":
                    visit(ch)
        flush(run, ctx, False)

    walk(root, "")
    segs.sort(key=lambda s: s.start)
    return segs


# ---------------------------------------------------------------------------
# Scripts: string literals with reader-facing texts and links
# ---------------------------------------------------------------------------

# Literals that are the value of these object properties are texts.
SCRIPT_TEXT_PROPS = {"navigation.js": ("title", "name")}
# Literals holding HTML: their text and aria-label/title/alt are texts.
SCRIPT_HTML_LITERALS = {"navigation.js"}
# Every property value of this object literal is a text (var TEXT = {...}).
SCRIPT_TEXT_BLOCKS = {"site.js": "TEXT"}
SETATTR_RE = re.compile(r"setAttribute\(\s*['\"](?:aria-label|title|alt|placeholder)['\"]\s*,\s*$")
URL_LITERAL_RE = re.compile(r"^[A-Za-z0-9_][A-Za-z0-9_./-]*\.(?:html|png|jpe?g|gif|webp|svg|ico|"
                            r"webm|mp4|mp3|wav|mid|css)(?:#[A-Za-z0-9_.:-]*)?$")
PLACEHOLDER_RE = re.compile(r"%[0-9]+")


def js_string_literals(src):
    """(start, end, quote, raw content) of every string literal, skipping
    comments and regular expression literals."""
    out = []
    i = 0
    n = len(src)
    prev = ""
    while i < n:
        c = src[i]
        if c == "/" and src.startswith("//", i):
            j = src.find("\n", i)
            i = n if j < 0 else j
            continue
        if c == "/" and src.startswith("/*", i):
            j = src.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        if c in "'\"`":
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append((i, j + 1, c, src[i + 1:j]))
            i = j + 1
            prev = "x"
            continue
        if c == "/" and (prev == "" or prev in "(,=:[!&|?{};+-*%<>~^"):
            j = i + 1
            in_class = False
            while j < n:
                ch = src[j]
                if ch == "\\":
                    j += 2
                    continue
                if ch == "\n":
                    break
                if in_class:
                    if ch == "]":
                        in_class = False
                elif ch == "[":
                    in_class = True
                elif ch == "/":
                    break
                j += 1
            i = j + 1
            prev = "x"
            continue
        if not c.isspace():
            prev = "x" if (c.isalnum() or c in "_$") else c
        i += 1
    return out


def js_decode(raw):
    out = []
    i = 0
    n = len(raw)
    simple = {"n": "\n", "t": "\t", "r": "\r", "b": "\b", "f": "\f", "v": "\v", "0": "\0"}
    while i < n:
        c = raw[i]
        if c != "\\":
            out.append(c)
            i += 1
            continue
        i += 1
        if i >= n:
            break
        c = raw[i]
        if c in simple:
            out.append(simple[c])
            i += 1
        elif c == "u":
            if raw.startswith("{", i + 1):
                j = raw.index("}", i)
                out.append(chr(int(raw[i + 2:j], 16)))
                i = j + 1
            else:
                out.append(chr(int(raw[i + 1:i + 5], 16)))
                i += 5
        elif c == "x":
            out.append(chr(int(raw[i + 1:i + 3], 16)))
            i += 3
        elif c == "\n":
            i += 1
        else:
            out.append(c)
            i += 1
    s = "".join(out)
    return s.encode("utf-16", "surrogatepass").decode("utf-16")


def js_encode(s, quote):
    out = []
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == quote:
            out.append("\\" + quote)
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch in "\u2028\u2029":
            out.append("\\u%04x" % ord(ch))
        elif ord(ch) < 32:
            out.append("\\x%02x" % ord(ch))
        else:
            out.append(ch)
    return "".join(out)


class Literal(object):
    __slots__ = ("start", "end", "quote", "value", "kind", "pieces")

    def __init__(self, start, end, quote, value, kind, pieces):
        self.start = start
        self.end = end
        self.quote = quote
        self.value = value
        self.kind = kind          # text, html, url, root, lang
        self.pieces = pieces      # [(start, end, key)] in the decoded value


def text_piece(value):
    if not has_words(value):
        return None
    lead = len(value) - len(value.lstrip(WS))
    trail = len(value) - len(value.rstrip(WS))
    return (lead, len(value) - trail, collapse(value))


def html_literal_pieces(value):
    root, _ = parse_html(value)
    pieces = []
    for node in iter_nodes(root):
        if node.kind == "text":
            raw = value[node.start:node.end]
            if has_words(raw):
                lead = len(raw) - len(raw.lstrip(WS))
                trail = len(raw) - len(raw.rstrip(WS))
                pieces.append((node.start + lead, node.end - trail, collapse(raw)))
        elif node.kind == "el":
            for a in node.attrs:
                if a.name in ("aria-label", "title", "alt") and a.value and has_words(a.value):
                    pieces.append((a.vstart, a.vend, collapse(a.value)))
    pieces.sort()
    return pieces


def analyse_script(name, text, manual=MANUAL):
    literals = []
    props = SCRIPT_TEXT_PROPS.get(name, ())
    prop_re = re.compile(r"(?<![\w$.])(?:%s)\s*:\s*$" % "|".join(props)) if props else None
    block = None
    bname = SCRIPT_TEXT_BLOCKS.get(name)
    if bname:
        m = re.search(r"\bvar\s+%s\s*=\s*\{" % bname, text)
        if m:
            end = text.find("};", m.end())
            block = (m.end(), end if end >= 0 else len(text))
    for start, end, quote, raw in js_string_literals(text):
        value = js_decode(raw)
        before = text[max(0, start - 160):start]
        kind = None
        pieces = []
        if re.search(r"\bvar\s+I18N_ROOT\s*=\s*$", before):
            kind = "root"
        elif re.search(r"\bvar\s+I18N_LANG\s*=\s*$", before):
            kind = "lang"
        elif ((prop_re and prop_re.search(before)) or SETATTR_RE.search(before) or
              (block and block[0] <= start < block[1] and re.search(r"[\w$]+\s*:\s*$", before))):
            p = text_piece(value)
            if p:
                kind, pieces = "text", [p]
        elif name in SCRIPT_HTML_LITERALS and "<" in value and ">" in value:
            pieces = html_literal_pieces(value)
            if pieces:
                kind = "html"
        elif URL_LITERAL_RE.match(value) and (manual / value.split("#")[0]).is_file():
            kind = "url"
        if kind:
            literals.append(Literal(start, end, quote, value, kind, pieces))
    return literals


# ---------------------------------------------------------------------------
# The extraction of all pages and scripts
# ---------------------------------------------------------------------------

def read_text(path):
    return path.read_bytes().decode("utf-8")


def page_excluded(name):
    if name in EXCLUDED_PAGES:
        return True
    return any(name.startswith(p) for p, _ in EXCLUDED_PREFIXES)


def pages_in_scope(manual=MANUAL):
    return [p.name for p in sorted(manual.glob("*.html")) if not page_excluded(p.name)]


def stem_of(page):
    return page[:-5] if page.endswith(".html") else page


class PageInfo(object):
    def __init__(self, name, text):
        self.name = name
        self.text = text
        self.root, self.errors = parse_html(text)
        self.segs = extract_segments(text, self.root)
        self.uses_style_css = any(
            el.name == "link" and (attr_value(el, "href") or "") == "style.css"
            for el in iter_elements(self.root))


def new_keyinfo():
    return {"contexts": [], "kinds": set(), "labels": []}


def merge_keyinfo(target, info):
    for c in info["contexts"]:
        if c not in target["contexts"]:
            target["contexts"].append(c)
    target["kinds"] |= info["kinds"]
    for lab in info["labels"]:
        if lab not in target["labels"]:
            target["labels"].append(lab)


class Extraction(object):
    """Every segment of every page and script, split into _common and the
    pages' own texts."""

    def __init__(self, manual=MANUAL):
        self.manual = manual
        self.pages = OrderedDict()
        self.scripts = OrderedDict()
        self.page_keys = OrderedDict()
        counts = Counter()
        for name in pages_in_scope(manual):
            info = PageInfo(name, read_text(manual / name))
            self.pages[name] = info
            keys = OrderedDict()
            for seg in info.segs:
                ki = keys.setdefault(seg.key, new_keyinfo())
                merge_keyinfo(ki, {"contexts": [seg.context], "kinds": {seg.kind},
                                   "labels": seg.labels})
            self.page_keys[name] = keys
            counts.update(keys.keys())
        script_keys = OrderedDict()
        for name in TRANSLATED_SCRIPTS:
            path = manual / name
            if not path.is_file():
                continue
            text = read_text(path)
            lits = analyse_script(name, text, manual)
            self.scripts[name] = (text, lits)
            for lit in lits:
                for _, _, key in lit.pieces:
                    ki = script_keys.setdefault(key, new_keyinfo())
                    merge_keyinfo(ki, {"contexts": ["js:" + name], "kinds": {"js"}, "labels": []})
        common = OrderedDict()
        common[NOTICE_SOURCE] = {"contexts": ["notice at the top of every generated page"],
                                 "kinds": {"text"}, "labels": []}
        for name, keys in self.page_keys.items():
            for key, ki in keys.items():
                if counts[key] >= COMMON_MIN_PAGES:
                    merge_keyinfo(common.setdefault(key, new_keyinfo()), ki)
        for key, ki in script_keys.items():
            merge_keyinfo(common.setdefault(key, new_keyinfo()), ki)
        self.common = common
        self.own = OrderedDict()
        for name, keys in self.page_keys.items():
            self.own[name] = OrderedDict((k, ki) for k, ki in keys.items() if k not in common)
        # Everything about a key, whichever file holds it.
        self.keyinfo = {}
        for keys in list(self.page_keys.values()) + [common]:
            for key, ki in keys.items():
                merge_keyinfo(self.keyinfo.setdefault(key, new_keyinfo()), ki)

    def files(self):
        """OrderedDict catalog stem -> (page name, OrderedDict key -> keyinfo)."""
        out = OrderedDict()
        out["_common"] = ("_common", self.common)
        for name, keys in self.own.items():
            out[stem_of(name)] = (name, keys)
        return out

    def kinds(self, key):
        return self.keyinfo.get(key, {"kinds": {"text"}})["kinds"]


def vis_len(key):
    return len(visible(key))


# ---------------------------------------------------------------------------
# Hints: the app's own translations of the interface labels the manual quotes
# ---------------------------------------------------------------------------

ELLIPSIS_RE = re.compile(r"(?:\.\.\.|\u2026)+$")


def norm_manual_label(s):
    return ELLIPSIS_RE.sub("", collapse(s)).strip()


def norm_app_text(s):
    s = re.sub(r"\(&[^\s&]\)", "", s)        # CJK style accelerators: "打开(&O)"
    s = s.replace("&&", "\0")
    s = re.sub(r"&(?=\S)", "", s)
    s = s.replace("\0", "&")
    return ELLIPSIS_RE.sub("", collapse(s)).strip()


_TS_CACHE = {}


def load_app_labels(locale):
    """{normalised English label: [normalised translations]} of the finished
    texts in translations/midieditor_<locale>.ts; None when the file is
    missing or unreadable."""
    if locale in _TS_CACHE:
        return _TS_CACHE[locale]
    labels = None
    path = TRANSLATIONS / ("midieditor_%s.ts" % locale) if locale else None
    if path is not None and path.is_file():
        try:
            root = ET.parse(str(path)).getroot()
        except (ET.ParseError, OSError):
            root = None
        if root is not None:
            labels = {}
            for msg in root.iter("message"):
                if msg.get("numerus") == "yes":
                    continue
                tr = msg.find("translation")
                if tr is None or tr.get("type") in ("unfinished", "obsolete", "vanished"):
                    continue
                if len(list(tr)) or not (tr.text or "").strip():
                    continue
                src = norm_app_text(msg.findtext("source") or "")
                trn = norm_app_text(tr.text)
                if not src or not trn:
                    continue
                lst = labels.setdefault(src, [])
                if trn not in lst:
                    lst.append(trn)
    _TS_CACHE[locale] = labels
    return labels


LABEL_SPLIT_RE = re.compile(r"\s*(?:\u2192|\u203a|\u00bb|\s>\s)\s*")


def hints_for(labels, app_labels):
    """OrderedDict label -> [app translations] for the labels of a segment
    (its <b> and <code translate="yes"> texts). A menu path ("Settings -> Appearance") is looked up as a whole
    and part by part."""
    out = OrderedDict()
    if not app_labels:
        return out
    for label in labels:
        whole = norm_manual_label(label)
        candidates = [whole]
        if LABEL_SPLIT_RE.search(whole):
            candidates += [norm_manual_label(p) for p in LABEL_SPLIT_RE.split(whole)]
        for cand in candidates:
            if cand and cand in app_labels and cand not in out:
                out[cand] = sorted(app_labels[cand])
    return out


# ---------------------------------------------------------------------------
# Rules for one translation
# ---------------------------------------------------------------------------

# A scheme counts only at the start of a word: "Prompt-Profile:" is no file: link.
FORBIDDEN = (
    ("<script", re.compile(r"<script")),
    ("<style", re.compile(r"<style")),
    ("javascript:", re.compile(r"(?<![a-z0-9])javascript:")),
    ("file:", re.compile(r"(?<![a-z0-9])file:")),
    ("<!", re.compile(r"<!")),
    ("<?", re.compile(r"<\?")),
)
DASHES = ("\u2013", "\u2014", "&ndash;", "&mdash;", "&#8211;", "&#8212;", "&#x2013;", "&#x2014;")


def control_chars(text):
    return [c for c in text if (ord(c) < 32 and c not in "\n\t") or 0x7F <= ord(c) <= 0x9F]


def attr_signature(el):
    return tuple(sorted((a.name, None if a.name in TRANSLATABLE_ATTRS else a.value)
                        for a in el.attrs))


def protected_contents(text, root):
    """The contents a translation must keep: (tag, text) of every protected
    element (is_protected - <code translate="yes"> is not among them)."""
    out = Counter()
    for el in iter_elements(root):
        if is_protected(el):
            out[(el.name, collapse(text[el.tag_end:el.inner_end]))] += 1
    return out


def tag_text_outside_values(text, el):
    """The characters of el's start tag outside its quoted attribute values."""
    out = []
    pos = el.start
    for a in sorted((a for a in el.attrs if a.quote in ('"', "'")), key=lambda a: a.vstart):
        out.append(text[pos:a.vstart])
        pos = a.vend
    out.append(text[pos:el.tag_end])
    return "".join(out)


def html_rules(source, tr):
    errors = []
    sroot, _ = parse_html(source)
    troot, terrors = parse_html(tr)
    for _, msg in terrors:
        if msg not in errors:
            errors.append(msg)
    # A browser reads comments, <!...> and <?...> differently from this
    # parser (<!--> and --!> end a comment), so a translation has none.
    if any(n.kind in ("comment", "doctype") for n in iter_nodes(troot)):
        errors.append("a comment or another <!...> / <?...> construct (not allowed in a translation)")
    stags = list(iter_elements(sroot))
    ttags = list(iter_elements(troot))
    for el in ttags:
        if el.selfclose and el.name not in VOID:
            errors.append("<%s/> - a browser does not close <%s> this way; write <%s>...</%s>"
                          % (el.name, el.name, el.name, el.name))
            break
    for el in ttags:
        rest = tag_text_outside_values(tr, el)
        if any(ord(c) > 0x7E or (ord(c) < 0x20 and c not in " \t\n\f\r") for c in rest):
            errors.append("a character inside the tag <%s> that is not plain ASCII (outside the quoted "
                          "attribute values only spaces and the characters of the source are allowed)"
                          % el.name)
            break
    sc = Counter(el.name for el in stags)
    tc = Counter(el.name for el in ttags)
    if sc != tc:
        parts = []
        extra = tc - sc
        missing = sc - tc
        if extra:
            parts.append("new: " + ", ".join("<%s>" % t for t in sorted(extra.elements())))
        if missing:
            parts.append("missing: " + ", ".join("<%s>" % t for t in sorted(missing.elements())))
        errors.append("HTML tags differ from the source (" + "; ".join(parts) + ")")
    else:
        for el in ttags:
            sig = attr_signature(el)
            if not any(s.name == el.name and attr_signature(s) == sig for s in stags):
                errors.append("the attributes of <%s> differ from the source (links, classes and "
                              "ids stay exactly as in the source)" % el.name)
                break
    if protected_contents(tr, troot) != protected_contents(source, sroot):
        errors.append("the content of <code> (or of a part marked translate=\"no\") differs "
                      "from the source (only <code translate=\"yes\"> may change)")
    text_parts = [tr[n.start:n.end] for n in iter_nodes(troot) if n.kind == "text"]
    joined = " ".join(text_parts)
    if RAW_AMP_RE.search(joined):
        errors.append("a raw & (write &amp;)")
    for m in NAMED_ENTITY_RE.finditer(tr):
        if m.group(1) + ";" not in html.entities.html5:
            errors.append("unknown HTML entity &%s;" % m.group(1))
            break
    return errors


def check_translation(source, tr, kinds):
    """The errors of one translation (leading/trailing whitespace already
    removed) against its source. kinds: where the text is used (text, attr,
    title, js)."""
    errors = []
    plain = bool(set(kinds) - {"text"})
    if not plain:
        errors += html_rules(source, tr)
    else:
        if tr.count("<") > source.count("<") or tr.count(">") > source.count(">"):
            errors.append("no tags allowed here (the text is used in an attribute, the title or a "
                          "script)")
        if ("attr" in kinds or "js" in kinds) and tr.count('"') > source.count('"'):
            errors.append("a double quote \" (use other quotation marks)")
        if "js" in kinds:
            if ENTITY_RE.search(tr) and not ENTITY_RE.search(source):
                errors.append("HTML entities are not decoded in this text - write the characters "
                              "themselves")
            if Counter(PLACEHOLDER_RE.findall(tr)) != Counter(PLACEHOLDER_RE.findall(source)):
                errors.append("placeholders (%1, %2) differ from the source")
        else:
            if RAW_AMP_RE.search(tr):
                errors.append("a raw & (write &amp;)")
            for m in NAMED_ENTITY_RE.finditer(tr):
                if m.group(1) + ";" not in html.entities.html5:
                    errors.append("unknown HTML entity &%s;" % m.group(1))
                    break
    low_src = source.lower()
    low = tr.lower()
    for token, pattern in FORBIDDEN:
        if len(pattern.findall(low)) > len(pattern.findall(low_src)):
            errors.append("not allowed in a translation: %s" % token)
    cc = control_chars(tr)
    if cc:
        errors.append("control characters: " + ", ".join("U+%04X" % ord(c) for c in sorted(set(cc))))
    for d in DASHES:
        if low.count(d) > low_src.count(d):
            errors.append("a long dash (%s) - the manual uses a plain hyphen -" %
                          (d if d.startswith("&") else "U+%04X" % ord(d)))
            break
    limit = 4 * len(source) + 60
    if len(tr) > limit:
        errors.append("too long: %d characters, at most %d" % (len(tr), limit))
    return errors


# ---------------------------------------------------------------------------
# Catalogs
# ---------------------------------------------------------------------------

class CatalogError(Exception):
    pass


def resolve_languages(names):
    if not names:
        return list(LANGUAGES)
    out = []
    for n in names:
        key = n.replace("-", "_").lower()
        found = [L for L in LANGUAGES if L.code.lower() == key]
        if not found:
            raise CatalogError("unknown language %r - known: %s" %
                               (n, ", ".join(L.code for L in LANGUAGES)))
        if found[0] not in out:
            out.append(found[0])
    return out


def rel(path):
    try:
        return path.relative_to(REPO).as_posix()
    except ValueError:
        return str(path)


def load_catalog(path, lang_code, page_name):
    """The segment list of a catalog file. Raises CatalogError."""
    data = path.read_bytes()
    if data.startswith(b"\xef\xbb\xbf"):
        raise CatalogError("starts with a byte order mark (save as UTF-8 without BOM)")
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError as e:
        raise CatalogError("not UTF-8: %s" % e)
    try:
        obj = json.loads(text)
    except ValueError as e:
        raise CatalogError("not valid JSON: %s" % e)
    if not isinstance(obj, dict) or not isinstance(obj.get("segments"), list):
        raise CatalogError('not a catalog (an object with a "segments" list)')
    if obj.get("language") != lang_code:
        raise CatalogError('"language" is %r, the folder is %s' % (obj.get("language"), lang_code))
    if obj.get("page") != page_name:
        raise CatalogError('"page" is %r, the file is for %s' % (obj.get("page"), page_name))
    items = []
    for i, item in enumerate(obj["segments"]):
        if (not isinstance(item, dict) or not isinstance(item.get("source"), str) or
                not isinstance(item.get("translation"), str)):
            raise CatalogError('segment %d: needs "source" and "translation" as strings' % (i + 1))
        items.append(item)
    return items


def dump_catalog(obj):
    return json.dumps(obj, ensure_ascii=False, indent=2) + "\n"


def write_if_changed(path, content):
    old = None
    if path.is_file():
        try:
            old = path.read_bytes().decode("utf-8").replace("\r\n", "\n")
        except UnicodeDecodeError:
            old = None
    if old == content:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(content.encode("utf-8"))
    return True


def extract_language(L, ex, root=CATALOGS):
    """Write or update the catalogs of one language. Returns a dict of
    counts. Raises CatalogError when an existing catalog cannot be read."""
    folder = root / L.code
    files = ex.files()
    memory_file = {}
    memory_all = {}
    existing = sorted(folder.glob("*.json")) if folder.is_dir() else []
    existing.sort(key=lambda p: (p.stem != "_common", p.name))
    for path in existing:
        page_name = files[path.stem][0] if path.stem in files else None
        try:
            data = path.read_bytes().decode("utf-8-sig")
            obj = json.loads(data)
            items = obj.get("segments", []) if isinstance(obj, dict) else []
        except (UnicodeDecodeError, ValueError) as e:
            raise CatalogError("%s: cannot be read (%s) - repair it, extract does not overwrite it"
                               % (rel(path), e))
        mem = {}
        for item in items:
            if (isinstance(item, dict) and isinstance(item.get("source"), str) and
                    isinstance(item.get("translation"), str) and item["translation"].strip(WS)):
                mem.setdefault(item["source"], item["translation"])
                memory_all.setdefault(item["source"], item["translation"])
        memory_file[path.stem] = mem
        del page_name
    app_labels = load_app_labels(L.ts_locale)
    counts = {"files_written": 0, "files_removed": 0, "hinted": 0, "kept": 0}
    for stem, (page_name, keys) in files.items():
        mem = memory_file.get(stem, {})
        segs = []
        for key, ki in keys.items():
            tr = mem.get(key) or memory_all.get(key) or ""
            if tr:
                counts["kept"] += 1
            item = OrderedDict([("source", key), ("translation", tr),
                                ("context", ", ".join(ki["contexts"]))])
            h = hints_for(ki["labels"], app_labels)
            if h:
                item["hints"] = h
                counts["hinted"] += 1
            segs.append(item)
        obj = OrderedDict([("language", L.code), ("page", page_name), ("segments", segs)])
        if write_if_changed(folder / (stem + ".json"), dump_catalog(obj)):
            counts["files_written"] += 1
    for path in existing:
        if path.stem not in files:
            path.unlink()
            counts["files_removed"] += 1
    counts["has_ts"] = app_labels is not None
    return counts


class LangResult(object):
    def __init__(self):
        self.problems = []
        self.unreadable = []           # catalog files that cannot be read (also in problems)
        self.warnings = []
        self.valid = OrderedDict()     # stem -> {source: translation}
        self.stats = OrderedDict()     # stem -> dict


def evaluate_language(L, ex, root=CATALOGS):
    """Read and check the catalogs of a language: problems, warnings, the
    valid translations per file and the coverage."""
    res = LangResult()
    files = ex.files()
    folder = root / L.code
    present = {}
    if folder.is_dir():
        for path in sorted(folder.iterdir()):
            if path.is_dir() or path.suffix != ".json":
                res.problems.append("%s: not a catalog file - only <page>.json files belong in %s"
                                    % (rel(path), rel(folder)))
                continue
            if path.stem not in files:
                res.problems.append("%s: no page %s.html in the manual (or the page is excluded) - "
                                    "run extract" % (rel(path), path.stem))
                continue
            try:
                present[path.stem] = (path, load_catalog(path, L.code, files[path.stem][0]))
            except CatalogError as e:
                res.problems.append("%s: %s" % (rel(path), e))
                res.unreadable.append("%s: %s" % (rel(path), e))
    app_labels = load_app_labels(L.ts_locale)
    for stem, (page_name, keys) in files.items():
        st = {"total": len(keys), "translated": 0, "equal": 0, "invalid": 0,
              "chars": sum(vis_len(k) for k in keys), "chars_translated": 0}
        valid = {}
        if stem in present:
            path, items = present[stem]
            seen = set()
            for item in items:
                src = item["source"]
                if src in seen:
                    res.problems.append('%s: "%s": appears twice' % (rel(path), short(src)))
                    continue
                seen.add(src)
                if src not in keys:
                    res.problems.append('%s: "%s": not on the page any more (stale) - run extract'
                                        % (rel(path), short(src)))
                    continue
                t = item["translation"].strip(WS)
                if not t:
                    continue
                errs = check_translation(src, t, ex.kinds(src))
                if errs:
                    st["invalid"] += 1
                    for e in errs:
                        res.problems.append('%s: "%s": %s' % (rel(path), short(src), e))
                    continue
                valid[src] = t
                st["translated"] += 1
                st["chars_translated"] += vis_len(src)
                if t == src:
                    st["equal"] += 1
                    continue
                low = visible(t).casefold()
                for label, trs in hints_for(keys[src]["labels"], app_labels).items():
                    if not any(x.casefold() in low for x in trs):
                        res.warnings.append(
                            '%s: "%s": the editor shows "%s" as %s in this language - the '
                            'translation uses none of it' % (rel(path), short(src, 60), label,
                                                             " / ".join('"%s"' % x for x in trs)))
        res.valid[stem] = valid
        res.stats[stem] = st
    return res


def coverage(st):
    return st["chars_translated"] / st["chars"] if st["chars"] else 0.0


def generated_pages(ex, res, threshold, all_pages):
    if all_pages:
        return set(ex.pages)
    out = set()
    common_cov = coverage(res.stats["_common"])
    for name in ex.pages:
        st = res.stats[stem_of(name)]
        cov = coverage(st) if st["chars"] else common_cov
        if cov >= threshold and (st["translated"] or not st["chars"]):
            out.add(name)
    return out


# ---------------------------------------------------------------------------
# Building pages
# ---------------------------------------------------------------------------

URL_ATTRS = ("href", "src", "poster")
CSS_URL_RE = re.compile(r"""url\(\s*(['"]?)([^'")]+)\1\s*\)""")


def site_url(folder, page):
    path = "" if page == "index.html" else page
    return BASE_URL + (folder + "/" if folder else "") + path


def rewrite_url(url, generated):
    """The address a relative URL of an English page needs inside a language
    folder, or None when it stays."""
    u = html.unescape(url.strip())
    if not u or u[0] in "#/?" or SCHEME_RE.match(u):
        return None
    path = re.split(r"[?#]", u, 1)[0]
    if not path:
        return None
    norm = posixpath.normpath(path)
    if norm.startswith(".."):
        return None
    if norm in TRANSLATED_SCRIPTS:
        return None            # the language folder has its own copy
    if norm.endswith(".html") and "/" not in norm and norm in generated:
        return None            # the page exists in this language
    return "../" + url


def rewrite_srcset(value, generated):
    parts = []
    changed = False
    for cand in value.split(","):
        bits = cand.strip().split(None, 1)
        if not bits:
            parts.append(cand)
            continue
        new = rewrite_url(bits[0], generated)
        if new is not None:
            changed = True
            bits[0] = new
        lead = cand[: len(cand) - len(cand.lstrip())]
        parts.append(lead + " ".join(bits))
    return ",".join(parts) if changed else None


def rewrite_css(css, generated):
    def repl(m):
        new = rewrite_url(m.group(2), generated)
        if new is None:
            return m.group(0)
        return m.group(0).replace(m.group(2), new, 1)
    out = CSS_URL_RE.sub(repl, css)
    return out if out != css else None


def value_edit(a, new):
    if a.quote == "":
        return (a.vstart, a.vend, '"' + new.replace('"', "&quot;") + '"')
    return (a.vstart, a.vend, new)


def url_edits(root, text, L, page, generated, skip):
    """Edits for <html lang>, rel=canonical, og:url and every relative URL
    (attributes, srcset, url() in styles) of the elements outside skip."""
    edits = []
    for el in iter_elements(root):
        if skip and any(s <= el.start < e for s, e in skip):
            continue
        rels = (attr_value(el, "rel") or "").lower().split()
        prop = (attr_value(el, "property") or attr_value(el, "name") or "").lower()
        for a in el.attrs:
            if a.value is None:
                continue
            new = None
            if el.name == "html" and a.name == "lang":
                new = L.html_lang
            elif el.name == "link" and a.name == "href" and "canonical" in rels:
                new = site_url(L.folder, page)
            elif el.name == "meta" and a.name == "content" and prop == "og:url":
                new = site_url(L.folder, page)
            elif a.name in URL_ATTRS:
                new = rewrite_url(a.value, generated)
            elif a.name == "srcset":
                new = rewrite_srcset(a.value, generated)
            elif a.name == "style":
                new = rewrite_css(a.value, generated)
            if new is not None and new != a.value:
                edits.append(value_edit(a, new))
        if el.name == "style":
            for ch in el.children:
                if ch.kind == "raw":
                    new = rewrite_css(text[ch.start:ch.end], generated)
                    if new is not None:
                        edits.append((ch.start, ch.end, new))
    return edits


def escape_attr(value, quote):
    if quote == "'":
        return value.replace("'", "&#39;")
    return value.replace('"', "&quot;")


def notice_html(translate, page, landing, nl):
    notice = translate("_common", NOTICE_SOURCE) or NOTICE_SOURCE
    # check allows <A> and <a > as well (no attributes either way)
    link = '<a href="../%s" hreflang="en">' % page
    notice = re.sub(r"<a%s*>" % HWS, lambda m: link, notice, count=1, flags=re.I)
    cls = "i18n-notice i18n-notice-landing" if landing else "i18n-notice"
    return nl + '<div class="%s" role="note"><p>%s</p></div>' % (cls, notice)


def build_page(ex, page, L, translate, generated, alternates, force=False):
    """The generated page. translate(stem, key) -> translation or None;
    generated: the pages this language has; alternates: the real languages
    that have this page (for hreflang)."""
    info = ex.pages[page]
    text = info.text
    nl = "\r\n" if "\r\n" in text else "\n"
    stem = stem_of(page)
    edits = []
    replaced = []
    for seg in info.segs:
        tr = translate(stem, seg.key)
        if tr is None or (tr == seg.key and not force):
            continue
        if seg.kind == "text":
            froot, _ = parse_html(tr)
            out = apply_edits(tr, url_edits(froot, tr, L, page, generated, None))
            edits.append((seg.start, seg.end, out))
            replaced.append((seg.start, seg.end))
        elif seg.kind == "attr":
            if seg.quote == "":
                edits.append((seg.start, seg.end, '"' + escape_attr(tr, '"') + '"'))
            else:
                edits.append((seg.start, seg.end, escape_attr(tr, seg.quote)))
        else:
            edits.append((seg.start, seg.end, tr))
    edits.extend(url_edits(info.root, text, L, page, generated, replaced))
    head = find_element(info.root, "head")
    if head is not None:
        has_canonical = any(el.name == "link" and "canonical" in (attr_value(el, "rel") or "").lower().split()
                            for el in iter_elements(head))
        lines = []
        if not has_canonical:
            lines.append('<link rel="canonical" href="%s">' % site_url(L.folder, page))
        lines.append('<link rel="alternate" hreflang="en" href="%s">' % site_url("", page))
        for A in alternates:
            lines.append('<link rel="alternate" hreflang="%s" href="%s">' % (A.html_lang, site_url(A.folder, page)))
        lines.append('<link rel="alternate" hreflang="x-default" href="%s">' % site_url("", page))
        edits.append((head.inner_end, head.inner_end, "".join(line + nl for line in lines)))
    main = find_element(info.root, "main") or find_element(info.root, "body")
    if main is not None:
        edits.append((main.tag_end, main.tag_end,
                      notice_html(translate, page, not info.uses_style_css, nl)))
    return apply_edits(text, edits)


def build_script(ex, name, L, translate, generated):
    text, lits = ex.scripts[name]
    edits = []
    for lit in lits:
        if lit.kind == "root":
            new = "../"
        elif lit.kind == "lang":
            new = L.folder
        elif lit.kind == "url":
            new = rewrite_url(lit.value, generated)
            if new is None:
                continue
        else:
            v = lit.value
            changed = False
            for s, e, key in reversed(lit.pieces):
                tr = translate("_common", key)
                if tr is None or tr == key:
                    continue
                v = v[:s] + tr + v[e:]
                changed = True
            if not changed:
                continue
            new = v
        edits.append((lit.start, lit.end, lit.quote + js_encode(new, lit.quote) + lit.quote))
    return apply_edits(text, edits)


# Pseudo language: vowels get accents (as in the app's pseudo language,
# tests/support/PseudoLanguage.cpp) and the text is wrapped in two markers.
PSEUDO_MAP = str.maketrans("aeiouyAEIOUY", "\u00e0\u00e9\u00ee\u00f6\u00fc\u00fd"
                                           "\u00c5\u00c9\u00ce\u00d6\u00dc\u00dd")
PSEUDO_OPEN = "\u27e6"
PSEUDO_CLOSE = "\u27e7"


def pseudo_chars(raw):
    out = []
    pos = 0
    for m in ENTITY_RE.finditer(raw):
        out.append(raw[pos:m.start()].translate(PSEUDO_MAP))
        out.append(m.group(0))
        pos = m.end()
    out.append(raw[pos:].translate(PSEUDO_MAP))
    return "".join(out)


def pseudo_html(fragment):
    root, _ = parse_html(fragment)
    edits = []

    def walk(node):
        for ch in node.children:
            if ch.kind == "text":
                edits.append((ch.start, ch.end, pseudo_chars(fragment[ch.start:ch.end])))
            elif ch.kind == "el":
                for a in ch.attrs:
                    if a.name in TRANSLATABLE_ATTRS and a.value:
                        edits.append((a.vstart, a.vend, pseudo_chars(a.value)))
                if not is_protected(ch):
                    walk(ch)
    walk(root)
    return PSEUDO_OPEN + apply_edits(fragment, edits) + PSEUDO_CLOSE


def pseudo_translate(ex):
    def translate(stem, key):
        if ex.kinds(key) - {"text"}:
            return PSEUDO_OPEN + pseudo_chars(key) + PSEUDO_CLOSE
        return pseudo_html(key)
    return translate


def catalog_translate(res):
    def translate(stem, key):
        page = res.valid.get(stem, {})
        if key in page:
            return page[key]
        return res.valid.get("_common", {}).get(key)
    return translate


def clear_folder(folder):
    """Remove what build wrote into a language folder. Returns the names of
    files it did not write (left in place)."""
    if not folder.is_dir():
        return []
    left = []
    for p in sorted(folder.iterdir()):
        if p.is_file() and (p.suffix == ".html" or p.name in TRANSLATED_SCRIPTS):
            p.unlink()
        else:
            left.append(p.name)
    if not left:
        folder.rmdir()
    return left


def write_language(ex, L, translate, generated, out, alternates_of):
    folder = out / L.folder
    left = clear_folder(folder)
    if left:
        print("%s: files build did not write are left in place: %s" % (rel(folder), ", ".join(left)))
    if not generated:
        return
    folder.mkdir(parents=True, exist_ok=True)
    for page in sorted(generated):
        text = build_page(ex, page, L, translate, generated, alternates_of(page))
        (folder / page).write_bytes(text.encode("utf-8"))
    for name in ex.scripts:
        (folder / name).write_bytes(build_script(ex, name, L, translate, generated).encode("utf-8"))


def write_languages_json(out):
    langs = []
    for L in list(LANGUAGES) + [PSEUDO]:
        folder = out / L.folder
        if not folder.is_dir():
            continue
        pages = sorted(p.name for p in folder.glob("*.html"))
        if pages:
            langs.append(OrderedDict([("code", L.code), ("folder", L.folder), ("lang", L.html_lang),
                                      ("name", L.name), ("pages", pages)]))
    obj = OrderedDict([("version", 1), ("english", OrderedDict([("lang", "en"), ("name", "English")])),
                       ("languages", langs)])
    (out / "languages.json").write_bytes((json.dumps(obj, ensure_ascii=False, indent=1) + "\n").encode("utf-8"))
    return langs


def generated_folders():
    """The folders below manual/ that build writes (dedash.py skips them)."""
    return [L.folder for L in LANGUAGES] + [PSEUDO.folder]


# ---------------------------------------------------------------------------
# Sitemap: the language pages next to their English page (build --sitemap)
# ---------------------------------------------------------------------------
#
# The English pages carry no hreflang links (they are sources), so the
# alternates of the generated pages are not reciprocal on their own. The
# sitemap makes them so: every English entry that has language versions
# lists all versions as xhtml:link alternates, and every language version
# gets an entry of its own with the same alternates. manual/sitemap.xml stays
# a hand-kept list of the English addresses; only the deployment rewrites it.

SITEMAP_NS = "http://www.sitemaps.org/schemas/sitemap/0.9"
XHTML_NS = "http://www.w3.org/1999/xhtml"
# A language entry's priority: the English entry's minus this.
SITEMAP_PRIORITY_STEP = 0.1


class SitemapError(Exception):
    pass


def sitemap_page(loc):
    """The page of manual/ an English sitemap address stands for, or None
    (another site, a folder, not a page)."""
    if not loc.startswith(BASE_URL):
        return None
    path = loc[len(BASE_URL):]
    if path == "":
        return "index.html"
    if "/" in path or not path.endswith(".html"):
        return None
    return path


def sitemap_is_language_url(loc):
    """True for the address of a generated page (an earlier --sitemap run)."""
    if not loc.startswith(BASE_URL):
        return False
    path = loc[len(BASE_URL):]
    return any(path.startswith(f + "/") for f in generated_folders())


def read_sitemap(path):
    """The items of a sitemap in order: ("comment", text) and ("url", [(field,
    text), ...]) with the sitemap fields of an entry (loc, priority,
    changefreq, lastmod); xhtml:link alternates are left out (they are made
    again). Raises SitemapError."""
    try:
        data = path.read_bytes()
    except OSError as e:
        raise SitemapError("%s: cannot be read (%s)" % (rel(path), e))
    try:
        parser = ET.XMLParser(target=ET.TreeBuilder(insert_comments=True))
        root = ET.fromstring(data, parser=parser)
    except ET.ParseError as e:
        raise SitemapError("%s: not well-formed XML (%s)" % (rel(path), e))
    ns = "{%s}" % SITEMAP_NS
    if root.tag != ns + "urlset":
        raise SitemapError("%s: the root element is not a sitemap <urlset>" % rel(path))
    items = []
    for ch in root:
        if ch.tag is ET.Comment:
            items.append(("comment", ch.text or ""))
        elif ch.tag == ns + "url":
            fields = [(f.tag[len(ns):], (f.text or "").strip(WS))
                      for f in ch if isinstance(f.tag, str) and f.tag.startswith(ns)]
            if not any(name == "loc" and value for name, value in fields):
                raise SitemapError("%s: a <url> without <loc>" % rel(path))
            items.append(("url", fields))
        elif isinstance(ch.tag, str):
            raise SitemapError("%s: unexpected element %s in <urlset>" % (rel(path), ch.tag))
    return items


def lower_priority(value):
    try:
        p = float(value)
    except ValueError:
        return value
    decimals = max(1, len(value.split(".", 1)[1]) if "." in value else 1)
    return "%.*f" % (decimals, max(0.0, p - SITEMAP_PRIORITY_STEP))


def sitemap_xml(items, final_pages):
    """(the sitemap text, counts) for the items of the English sitemap and
    the pages each language has (final_pages: Language -> set of pages)."""
    esc = lambda s: html.escape(s, quote=False)
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             '<urlset xmlns="%s" xmlns:xhtml="%s">' % (SITEMAP_NS, XHTML_NS)]
    counts = {"english": 0, "with_alternates": 0, "language": 0, "dropped": 0}

    def entry(fields, alternates):
        body = "".join("<%s>%s</%s>" % (name, esc(value), name) for name, value in fields)
        if not alternates:
            return ["  <url>%s</url>" % body]
        out = ["  <url>%s" % body]
        for hreflang, href in alternates:
            out.append('    <xhtml:link rel="alternate" hreflang="%s" href="%s"/>' % (
                html.escape(hreflang), html.escape(href)))
        out.append("  </url>")
        return out

    first = True
    for kind, value in items:
        if kind == "comment":
            if not first:
                lines.append("")
            lines.append("  <!--%s-->" % value)
            first = False
            continue
        fields = value
        loc = dict(fields)["loc"]
        if sitemap_is_language_url(loc):
            counts["dropped"] += 1
            continue
        first = False
        counts["english"] += 1
        page = sitemap_page(loc)
        langs = [L for L in LANGUAGES if page is not None and page in final_pages.get(L, ())]
        if not langs:
            lines += entry(fields, [])
            continue
        counts["with_alternates"] += 1
        alternates = ([("en", site_url("", page))] +
                      [(L.html_lang, site_url(L.folder, page)) for L in langs] +
                      [("x-default", site_url("", page))])
        lines += entry(fields, alternates)
        for L in langs:
            lfields = []
            for name, v in fields:
                if name == "loc":
                    v = site_url(L.folder, page)
                elif name == "priority":
                    v = lower_priority(v)
                lfields.append((name, v))
            lines += entry(lfields, alternates)
            counts["language"] += 1
    lines.append("</urlset>")
    return "\n".join(lines) + "\n", counts


def write_sitemap(out, final_pages, items=None):
    """Rewrite <out>/sitemap.xml: the English entries as they are, plus the
    alternates and an entry for every language page. Returns the counts.
    Raises SitemapError."""
    path = out / "sitemap.xml"
    if items is None:
        items = read_sitemap(path)
    text, counts = sitemap_xml(items, final_pages)
    path.write_bytes(text.encode("utf-8"))
    return counts


# ---------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------

def cmd_extract(args):
    ex = Extraction()
    langs = resolve_languages(args.languages)
    files = ex.files()
    print("Pages in scope: %d (excluded: %s)" % (len(ex.pages), ", ".join(
        [p for p in EXCLUDED_PAGES if (MANUAL / p).is_file()] +
        [p.name for p in sorted(MANUAL.glob("*.html")) if any(p.name.startswith(x) for x, _ in EXCLUDED_PREFIXES)])))
    print()
    print("%-30s %9s %11s" % ("catalog", "segments", "characters"))
    total_n = total_c = 0
    for stem, (page_name, keys) in files.items():
        n = len(keys)
        c = sum(vis_len(k) for k in keys)
        total_n += n
        total_c += c
        print("%-30s %9d %11d" % (stem + ".json", n, c))
    print("%-30s %9d %11d" % ("total", total_n, total_c))
    all_keys = sum(len(k) for k in ex.page_keys.values())
    print("(segments per page before moving shared texts to _common.json: %d)" % all_keys)
    print()
    for L in langs:
        try:
            counts = extract_language(L, ex)
        except CatalogError as e:
            print(e)
            return EXIT_CANNOT_RUN
        hint_note = "%d segments with hints" % counts["hinted"]
        if not counts["has_ts"]:
            hint_note = "no hints (translations/midieditor_%s.ts missing)" % L.ts_locale
        print("%s: %d file(s) written, %d removed, %d translation(s) kept, %s" % (
            L.code, counts["files_written"], counts["files_removed"], counts["kept"], hint_note))
    return EXIT_OK


def summary_lines(L, ex, res, threshold):
    lines = []
    files = ex.files()
    tot = {"total": 0, "translated": 0, "equal": 0, "chars": 0, "chars_translated": 0}
    for stem, st in res.stats.items():
        for k in tot:
            tot[k] += st[k]
        if st["translated"]:
            lines.append("%s %s: %d of %d segments, %.1f%% of %d characters%s" % (
                L.code, files[stem][0], st["translated"], st["total"], 100 * coverage(st), st["chars"],
                (" (%d equal to the source)" % st["equal"]) if st["equal"] else ""))
    gen = generated_pages(ex, res, threshold, False)
    lines.append("%s: %d of %d segments translated, %.1f%% of %d characters, %d equal to the source; "
                 "%d of %d pages reach the %d%% threshold" % (
                     L.code, tot["translated"], tot["total"], 100 * coverage(tot), tot["chars"],
                     tot["equal"], len(gen), len(ex.pages), round(threshold * 100)))
    return lines


def cmd_check(args):
    ex = Extraction()
    langs = resolve_languages(args.languages)
    problems = []
    warnings = []
    summaries = []
    if CATALOGS.is_dir():
        known = {L.code for L in LANGUAGES}
        for p in sorted(CATALOGS.iterdir()):
            if p.is_dir() and p.name not in known:
                problems.append("%s: not a known language - add it to LANGUAGES in "
                                "scripts/manual_i18n.py" % rel(p))
    for L in langs:
        res = evaluate_language(L, ex)
        problems += res.problems
        warnings += res.warnings
        summaries += summary_lines(L, ex, res, DEFAULT_THRESHOLD)
    for line in problems:
        print(line)
    for line in warnings:
        print("warning: " + line)
    for line in summaries:
        print(line)
    if warnings:
        print("%d warning(s) (hints the translation does not use - not an error)" % len(warnings))
    print("%d problem(s)" % len(problems) if problems else "all translations pass")
    return EXIT_PROBLEMS if problems else EXIT_OK


def cmd_build(args):
    out = Path(args.out).resolve()
    if not out.is_dir():
        print("%s: no such folder" % args.out)
        return EXIT_CANNOT_RUN
    if out != MANUAL.resolve():
        print("note: the generated pages load the English site's assets through ../ - %s must be "
              "manual/ or a copy of it" % args.out)
    sitemap_items = None
    if args.sitemap:
        # Read it before anything is written: a broken sitemap stops the build.
        try:
            sitemap_items = read_sitemap(out / "sitemap.xml")
        except SitemapError as e:
            print(e)
            return EXIT_CANNOT_RUN
    ex = Extraction()
    langs = resolve_languages(args.languages)
    built = OrderedDict()
    skipped = 0
    unreadable = []
    for L in langs:
        res = evaluate_language(L, ex)
        unreadable += res.unreadable
        skipped += sum(st["invalid"] for st in res.stats.values())
        built[L] = (catalog_translate(res), generated_pages(ex, res, args.threshold, args.all))
    if unreadable:
        # Nothing is written: pages built without these files would silently
        # show English text.
        for line in unreadable:
            print(line)
        print("%d catalog file(s) cannot be read - nothing was built (repair them, then run check)"
              % len(unreadable))
        return EXIT_CANNOT_RUN
    final_pages = {}
    for L in LANGUAGES:
        if L in built:
            final_pages[L] = built[L][1]
        else:
            folder = out / L.folder
            final_pages[L] = set(p.name for p in folder.glob("*.html")) if folder.is_dir() else set()

    def alternates_of(page):
        return [A for A in LANGUAGES if page in final_pages[A]]

    for L, (translate, generated) in built.items():
        write_language(ex, L, translate, generated, out, alternates_of)
        print("%s: %d of %d pages written to %s/" % (L.code, len(generated), len(ex.pages),
                                                     rel(out / L.folder)))
    if args.pseudo:
        write_language(ex, PSEUDO, pseudo_translate(ex), set(ex.pages), out, alternates_of)
        print("%s: %d pages written to %s/ (pseudo language)" % (PSEUDO.code, len(ex.pages),
                                                                 rel(out / PSEUDO.folder)))
    langs_json = write_languages_json(out)
    print("%s: %d language(s) with pages" % (rel(out / "languages.json"), len(langs_json)))
    if args.sitemap:
        # The real languages only (no pseudo language), with the same page
        # sets as the hreflang links of the generated pages.
        counts = write_sitemap(out, final_pages, sitemap_items)
        print("%s: %d English entries (%d with language versions), %d language entries" % (
            rel(out / "sitemap.xml"), counts["english"], counts["with_alternates"], counts["language"]))
        if out == MANUAL.resolve():
            print("note: --sitemap rewrote the tracked manual/sitemap.xml - it is meant for the "
                  "deployment; restore the file before you commit (git checkout manual/sitemap.xml)")
    if skipped:
        print("%d translation(s) break a rule and were left out (run check)" % skipped)
    return EXIT_OK


def cmd_stats(args):
    ex = Extraction()
    langs = resolve_languages(args.languages)
    results = OrderedDict((L, evaluate_language(L, ex)) for L in langs)
    files = ex.files()
    md = args.markdown
    thr = args.threshold

    def cell(st):
        return "%.0f%%" % (100 * coverage(st)) if st["chars"] else "-"

    totals = {}
    gens = {}
    for L, res in results.items():
        tot = {"total": 0, "translated": 0, "chars": 0, "chars_translated": 0}
        for st in res.stats.values():
            for k in tot:
                tot[k] += st[k]
        totals[L] = tot
        gens[L] = generated_pages(ex, res, thr, False)
    head = ["page"] + [L.code for L in langs]
    rows = []
    for stem, (page_name, keys) in files.items():
        rows.append([page_name] + [cell(results[L].stats[stem]) for L in langs])
    total_row = ["total (characters)"] + ["%.1f%% (%d/%d segments)" % (100 * coverage(totals[L]),
                                          totals[L]["translated"], totals[L]["total"]) for L in langs]
    gen_row = ["pages generated (>= %d%%)" % round(thr * 100)] + ["%d of %d" % (len(gens[L]), len(ex.pages))
                                                                  for L in langs]
    if md:
        print("| | " + " | ".join(L.code for L in langs) + " |")
        print("|---|" + "---|" * len(langs))
        print("| " + " | ".join(total_row) + " |")
        print("| " + " | ".join(gen_row) + " |")
        print()
        print("<details><summary>Coverage per page (share of the page's own texts, by characters)</summary>")
        print()
        print("| " + " | ".join(head) + " |")
        print("|---|" + "---|" * len(langs))
        for r in rows:
            print("| " + " | ".join(r) + " |")
        print()
        print("</details>")
    else:
        print("Coverage: share of each page's own texts that is translated, by characters")
        widths = [max(len(r[i]) for r in rows + [head, total_row, gen_row]) for i in range(len(head))]
        for r in [head] + rows + [total_row, gen_row]:
            print("  ".join(c.ljust(widths[i]) for i, c in enumerate(r)).rstrip())
    return EXIT_OK


# ---------------------------------------------------------------------------
# Self-test
# ---------------------------------------------------------------------------

def _flat_tokens(text, root, drop_inserted):
    toks = []

    def add_text(kind, s):
        if kind == "text" and toks and toks[-1][0] == "text":
            toks[-1] = ("text", toks[-1][1] + s)
        else:
            toks.append((kind, s))

    def walk(node):
        for ch in node.children:
            if ch.kind == "el":
                rels = (attr_value(ch, "rel") or "").lower().split()
                if ch.name == "link" and ("canonical" in rels or
                                          ("alternate" in rels and attr_value(ch, "hreflang"))):
                    continue
                if drop_inserted and "i18n-notice" in classes(ch):
                    continue
                toks.append(("start", ch.name, tuple((a.name, a.value) for a in ch.attrs)))
                walk(ch)
                if ch.name not in VOID:
                    toks.append(("end", ch.name))
            else:
                add_text(ch.kind, text[ch.start:ch.end])
    walk(root)
    return toks


def _compare_identity(page, src_text, gen_text):
    """Problems where the generated page differs from the English page other
    than by the deliberate rewrites."""
    a = _flat_tokens(src_text, parse_html(src_text)[0], False)
    b = _flat_tokens(gen_text, parse_html(gen_text)[0], True)
    if len(a) != len(b):
        return ["%s: %d tokens, the English page has %d" % (page, len(b), len(a))]
    for ta, tb in zip(a, b):
        if ta == tb:
            continue
        if ta[0] == "text" and tb[0] == "text" and not ta[1].strip(WS) and not tb[1].strip(WS):
            if ta[1].replace("\r", "").replace("\n", "") == tb[1].replace("\r", "").replace("\n", ""):
                continue
        if ta[0] == "start" and tb[0] == "start" and ta[1] == tb[1] and \
                [x[0] for x in ta[2]] == [x[0] for x in tb[2]]:
            ok = True
            attrs_a = dict(ta[2])
            for (name, va), (_, vb) in zip(ta[2], tb[2]):
                if va == vb:
                    continue
                prop = (attrs_a.get("property") or attrs_a.get("name") or "").lower()
                if ta[1] == "html" and name == "lang":
                    continue
                if ta[1] == "meta" and name == "content" and prop == "og:url":
                    continue
                if name in URL_ATTRS and vb == "../" + va:
                    continue
                ok = False
            if ok:
                continue
        return ["%s: differs from the English page at %r -> %r" % (page, ta[:2], tb[:2])]
    return []


def _resolve(folder, url, generated, manual):
    """True when a relative URL of a page in <folder>/ reaches a file."""
    u = html.unescape(url.strip())
    if not u or u[0] in "#/?" or SCHEME_RE.match(u):
        return True
    path = unquote(re.split(r"[?#]", u, 1)[0])
    if not path:
        return True
    full = posixpath.normpath(posixpath.join(folder, path)) if folder else posixpath.normpath(path)
    if full.startswith(".."):
        return False
    if folder and full.startswith(folder + "/"):
        rest = full[len(folder) + 1:]
        return rest in generated or rest in TRANSLATED_SCRIPTS
    return (manual / full).exists()


def _page_urls(text):
    root, _ = parse_html(text)
    urls = []
    for el in iter_elements(root):
        for a in el.attrs:
            if a.value is None:
                continue
            if a.name in URL_ATTRS:
                urls.append(a.value)
            elif a.name == "srcset":
                urls += [c.strip().split()[0] for c in a.value.split(",") if c.strip()]
            elif a.name == "style":
                urls += [m.group(2) for m in CSS_URL_RE.finditer(a.value)]
        if el.name == "style":
            for ch in el.children:
                if ch.kind == "raw":
                    urls += [m.group(2) for m in CSS_URL_RE.finditer(text[ch.start:ch.end])]
    return urls


def _check_links(ex, L, pages, generated, english_broken):
    failures = []
    for page, text in pages.items():
        for url in _page_urls(text):
            if _resolve(L.folder, url, generated, ex.manual):
                continue
            base = url[3:] if url.startswith("../") else url
            if base in english_broken.get(page, set()):
                continue
            failures.append("%s/%s: link %r reaches no file" % (L.folder, page, url))
    return failures


def _rule_tests():
    T = {"text"}
    cases = [
        ("Open the <b>File</b> menu.", "Öffne das Menü <b>Datei</b>.", T, False),
        ("Open the <b>File</b> menu.", "Öffne das Menü <i>Datei</i>.", T, True),
        ('See <a href="a.html">this</a>.', 'Siehe <a href="b.html">hier</a>.', T, True),
        ('See <a href="a.html" title="Go">this</a>.', 'Siehe <a href="a.html" title="Los">hier</a>.', T, False),
        ("Run <code>x --y</code> now.", "Führe <code>x --z</code> aus.", T, True),
        ("Run <code>x --y</code> now.", "Führe <code>x --y</code> aus.", T, False),
        # translate="yes" lifts the protection of <code>, a plain <code> next to it keeps it
        ('The <code translate="yes">LEN</code> tag, see <code>a.mid</code>.',
         'Die Marke <code translate="yes">LÄNG</code>, siehe <code>a.mid</code>.', T, False),
        ('The <code translate="yes">LEN</code> tag, see <code>a.mid</code>.',
         'Die Marke <code translate="yes">LÄNG</code>, siehe <code>b.mid</code>.', T, True),
        ('The <code translate="yes">LEN</code> tag.', "Die Marke <code>LÄNG</code>.", T, True),
        ('The <code translate="yes" class="notranslate">LEN</code> tag.',
         'Die Marke <code translate="yes" class="notranslate">LÄNG</code>.', T, True),
        ('The <span translate="no"><code translate="yes">LEN</code></span> tag.',
         'Die Marke <span translate="no"><code translate="yes">LÄNG</code></span>.', T, True),
        ("A - B", "A \u2014 B", T, True),
        ("A - B", "A &mdash; B", T, True),
        ("Some text", "Ein Te<xt", T, True),
        ("Some text", "Ein <b>Text", T, True),
        ("Some text", "Ein Text &copy x", T, True),
        ("Some text", "Ein Text &foo; x", T, True),
        ("Some text", "Ein Text &amp; mehr", T, False),
        ("Some text", "x" * 200, T, True),
        ("Some text", "Ein Text<script>x</script>", T, True),
        ("Some text", "Ein Te\x07xt", T, True),
        ("Some text", "javascript:alert(1)", T, True),
        ("Picture of a song", 'Bild "eines" Liedes', {"attr"}, True),
        ("Picture of a song", "Bild eines Liedes", {"attr"}, False),
        ("%1 Theme Preview", "Vorschau des Designs", {"js"}, True),
        ("%1 Theme Preview", "Vorschau des Designs %1", {"js"}, False),
        ("Setup & Install", "Einrichten &amp; Installieren", {"js"}, True),
        (NOTICE_SOURCE, "Automatisch übersetzt. Die <a>englische Seite</a> gilt.", T, False),
        (NOTICE_SOURCE, 'Automatisch. Die <a href="x.html">englische Seite</a> gilt.', T, True),
    ]
    failures = []
    for source, tr, kinds, want_error in cases + _bypass_cases():
        errs = check_translation(source, tr, kinds)
        if bool(errs) != want_error:
            failures.append("rule test: %r -> %r: %s" % (
                source, tr, ("expected an error, got none" if want_error else "unexpected: " + "; ".join(errs))))
    # The notice link is found however check lets the <a> be written.
    for tr in ("Die <a>englische Seite</a> gilt.", "Die <A>englische Seite</A> gilt.",
               "Die <a >englische Seite</a> gilt."):
        if check_translation(NOTICE_SOURCE, tr, T):
            failures.append("rule test: notice %r is rejected" % tr)
        elif 'href="../x.html"' not in notice_html(lambda s, k: tr, "x.html", False, "\n"):
            failures.append("the notice %r gets no link to the English page" % tr)
    return failures


def _bypass_cases():
    """Translations that try to get markup past check (each must be
    rejected) and the forms the catalogs need (each must pass). Every one of
    the rejected ones passed the rules before they were tightened."""
    T = {"text"}
    NB = " "
    plain = "Some text"
    bold = "Open the <b>File</b> menu."
    link = 'See <a href="a.html">this</a>.'
    titled = 'See <a href="a.html" title="Go">this</a>.'
    img = 'Click <img src="i.png" alt="icon"> now.'
    img_slash = 'Click <img src="i.png" alt="icon" /> now.'
    bad = [
        # comments a browser ends early, and the other <!...> / <?...> forms
        (plain, "Ein Text <!--><img src=x onerror=alert(1)>-->"),
        (plain, "Ein Text <!---><img src=x onerror=alert(1)>-->"),
        (plain, "Ein Text <!-- --!><img src=x onerror=alert(1)><!-- -->"),
        (plain, "Ein Text <!--><svg onload=alert(1)>-->"),
        (plain, "Ein <!--><base href=//evil.example/>-->"),
        (plain, "Ein <!--><meta http-equiv=refresh content='0;url=//evil.example'>-->"),
        (plain, "Ein <!-- harmlos --> Text"),
        (plain, "Ein <![CDATA[ x ]]> Text"),
        (plain, "Ein <!DOCTYPE html> Text"),
        (plain, "Ein <?xml x?> Text"),
        (bold, "Öffne das Menü <b>Datei</b>. <!--><img src=x onerror=alert(1)>-->"),
        ("Picture of a song", "Bild <!--> eines Liedes", {"attr"}),
        # Unicode spaces where a browser sees none: attributes hidden in a "quoted" value
        ('See <abbr title="Musical Instrument">MIDI</abbr> here.',
         'Siehe <abbr title=' + NB + '"x onmouseover=alert(1) y">MIDI</abbr> hier.'),
        (titled, 'Siehe <a href="a.html" title=' + NB + '"x onfocus=alert(1) autofocus y">hier</a>.'),
        (titled, 'Siehe <a href="a.html" title= "x onfocus=alert(1) autofocus y">hier</a>.'),
        (titled, 'Siehe <a href="a.html" title' + NB + '=' + NB + '"x onfocus=alert(1) y">hier</a>.'),
        (titled, 'Siehe <a href="a.html" title=　"x onfocus=alert(1) y">hier</a>.'),
        (img, 'Klick <img src="i.png" alt=' + NB + '"x onerror=alert(1) y"> jetzt.'),
        (titled, 'Siehe <a href="a.html" title=Los' + NB + 'x>hier</a>.'),
        # bidi, zero-width, NUL and other invisible characters inside a tag
        (titled, 'Siehe <a href="a.html"‮ title="Los">hier</a>.'),
        (titled, 'Siehe <a​href="a.html" title="Los">hier</a>.'),
        (titled, 'Siehe <a href="a.html" ﻿title="Los">hier</a>.'),
        (titled, 'Siehe <a href="a.html"\x00 title="Los">hier</a>.'),
        (titled, 'Siehe <a href="a.html"\x0b title="Los">hier</a>.'),
        # elements a browser leaves open
        (bold, "Öffne das Menü <b/>Datei."),
        (link, 'Siehe <a href="a.html"/>hier.'),
        (titled, 'Siehe <a href="a.html" title="Los"/>hier</a>.'),
        (bold, "Öffne das Menü <b>Datei</b" + NB + ">."),
        (bold, "Öffne das Menü <b>Datei</b >."),
        (bold, "Öffne das Menü <b>Datei</b x>."),
        # links: the target stays exactly as in the source
        (link, 'Siehe <a href="&#106;avascript:alert(1)">hier</a>.'),
        (link, 'Siehe <a href="A.html">hier</a>.'),
        (link, 'Siehe <a href="a.html ">hier</a>.'),
        (link, 'Siehe <a href=" a.html">hier</a>.'),
        (link, 'Siehe <a href="a&#46;html">hier</a>.'),
        (link, 'Siehe <a href=a.html onclick=x>hier</a>.'),
        (link, 'Siehe <a href="a.html" href="b.html">hier</a>.'),
        (link, 'Siehe <a href="a.html" HREF="b.html">hier</a>.'),
        (link, 'Siehe <a href="a.html" &amp;>hier</a>.'),
        (img, 'Klick <img src="i.png" alt="icon" srcset="//evil.example/x.png 2x"> jetzt.'),
        # tags split or hidden
        (img, "Klick <img&#32;src=x onerror=alert(1)> jetzt."),
        (plain, "Ein <SCRIPT>alert(1)</SCRIPT>"),
        (plain, "Ein <svg onload=alert(1)></svg>"),
        (plain, "Ein Text <img src=x onerror=alert(1)>"),
    ]
    good = [
        ("Open the menu: <b>File</b>.", "Ouvrez le menu" + NB + ": <b>Fichier</b>."),
        ("Open the menu: <b>File</b>.", "Ouvrez le menu&nbsp;: <b>Fichier</b>."),
        ("%1 Theme Preview", "Langue" + NB + ": %1", {"js"}),
        (titled, 'Voir <a href="a.html" title="Aller' + NB + ': ici">ici</a>.'),
        (titled, "Siehe <a title='Los' href=\"a.html\">hier</a>."),
        (titled, 'Siehe <a href="a.html" title="a>b">hier</a>.'),
        (titled, 'Siehe <a\nhref="a.html"\ttitle="Los">hier</a>.'),
        ('The <code translate="yes">LEN</code> tag.', 'Die Marke <code translate="yes">LÄNG</code>.'),
        ("One<br>two", "Eins<br>zwei"),
        ("One<br>two", "Eins<br/>zwei"),
        (img_slash, 'Klick <img src="i.png" alt="Symbol" /> jetzt.'),
        (img_slash, 'Klick <img src="i.png" alt="Symbol"> jetzt.'),
        (bold, "Öffne das Menü <b>Datei</b >."),
    ]
    out = []
    for item in bad:
        out.append((item[0], item[1], item[2] if len(item) > 2 else T, True))
    for item in good:
        out.append((item[0], item[1], item[2] if len(item) > 2 else T, False))
    return out


def _translate_yes_tests(ex, pseudo):
    """<code translate="yes">: extraction, labels, pseudo build."""
    f = []
    frag = ('<table><tr><td><code translate="yes">LEN</code></td><td><code>01:32</code></td>'
            '<td><code translate="yes" class="notranslate">BAR</code></td><td><b>Tempo</b></td></tr></table>\n'
            '<p>The <code translate="yes">POS</code> tag, see <code>a.mid</code>.</p>\n'
            '<p translate="no">Keep <code translate="yes">REM</code> here.</p>\n')
    sentence = 'The <code translate="yes">POS</code> tag, see <code>a.mid</code>.'
    root, _ = parse_html(frag)
    got = [(s.key, s.labels) for s in extract_segments(frag, root)]
    want = [("LEN", ["LEN"]), ("Tempo", ["Tempo"]), (sentence, ["POS"])]
    if got != want:
        f.append("segments of the test fragment: %r, expected %r" % (got, want))
    cell = pseudo("selftest", "LEN")
    if cell != PSEUDO_OPEN + pseudo_chars("LEN") + PSEUDO_CLOSE or cell == PSEUDO_OPEN + "LEN" + PSEUDO_CLOSE:
        f.append("the pseudo build does not alter the cell LEN: %r" % cell)
    out = pseudo("selftest", sentence)
    if '<code translate="yes">%s</code>' % pseudo_chars("POS") not in out or "<code>a.mid</code>" not in out:
        f.append("the pseudo build of %r: %r (expected POS altered, a.mid unchanged)" % (sentence, out))
    page = "cursor-time-display.html"
    if page in ex.pages and '<code translate="yes">LEN</code>' in ex.pages[page].text:
        built = build_page(ex, page, PSEUDO, pseudo, set(ex.pages), [])
        marked = '<code translate="yes">%s</code>' % (PSEUDO_OPEN + pseudo_chars("LEN") + PSEUDO_CLOSE)
        if marked not in built:
            f.append("%s: the pseudo page does not contain %r" % (page, marked))
    return f


def _sitemap_tests(ex, tmp):
    """build --sitemap on a copy of manual/sitemap.xml, with language folders
    written into tmp."""
    f = []
    src = ex.manual / "sitemap.xml"
    if not src.is_file():
        return ["%s is missing" % rel(src)]
    site = tmp / "sitemap_site"
    site.mkdir()
    shutil.copyfile(str(src), str(site / "sitemap.xml"))
    english = [dict(fields) for kind, fields in read_sitemap(src)
               if kind == "url" and not sitemap_is_language_url(dict(fields)["loc"])]
    # Different page sets, so that the test means something however much is
    # translated: the first language what its catalogs give, the second every
    # other page, the others nothing.
    final_pages = {}
    translators = {}
    for i, L in enumerate(LANGUAGES):
        translators[L] = lambda s, k: None
        if i == 0:
            res = evaluate_language(L, ex)
            translators[L] = catalog_translate(res)
            final_pages[L] = generated_pages(ex, res, DEFAULT_THRESHOLD, False)
        elif i == 1:
            final_pages[L] = set(sorted(ex.pages)[1::2])
        else:
            final_pages[L] = set()
    for L in LANGUAGES:
        write_language(ex, L, translators[L], final_pages[L], site,
                       lambda page: [A for A in LANGUAGES if page in final_pages[A]])
    write_sitemap(site, final_pages)
    first = (site / "sitemap.xml").read_bytes()
    if first.startswith(b"\xef\xbb\xbf"):
        f.append("sitemap.xml starts with a byte order mark")
    if b"\r" in first:
        f.append("sitemap.xml has CR line endings")
    try:
        root = ET.fromstring(first)
    except ET.ParseError as e:
        return f + ["sitemap.xml is not well-formed: %s" % e]
    ns = "{%s}" % SITEMAP_NS
    entries = OrderedDict()
    for url in root.findall(ns + "url"):
        loc = url.findtext(ns + "loc")
        if loc in entries:
            f.append("%s: two entries" % loc)
        entries[loc] = {"priority": url.findtext(ns + "priority"), "changefreq": url.findtext(ns + "changefreq"),
                        "alts": dict((ln.get("hreflang"), ln.get("href"))
                                     for ln in url.findall("{%s}link" % XHTML_NS) if ln.get("rel") == "alternate")}
    got = [(loc, e["priority"], e["changefreq"]) for loc, e in entries.items() if not sitemap_is_language_url(loc)]
    want = [(d["loc"], d.get("priority"), d.get("changefreq")) for d in english]
    if got != want:
        f.append("the English entries changed (%d entries, %d before)" % (len(got), len(want)))
    if not any(e["alts"] for e in entries.values()):
        f.append("no entry has alternates")
    for loc, e in entries.items():
        alts = e["alts"]
        if not alts:
            if sitemap_is_language_url(loc):
                f.append("%s: a language entry without alternates" % loc)
            continue
        if loc not in alts.values():
            f.append("%s: does not list itself as an alternate" % loc)
        if alts.get("x-default") is None or alts.get("x-default") != alts.get("en"):
            f.append("%s: x-default is not the English page" % loc)
        for href in alts.values():
            other = entries.get(href)
            if other is None:
                f.append("%s lists %s, which has no entry" % (loc, href))
            elif other["alts"] != alts:
                f.append("%s lists %s, but their alternates differ (not reciprocal)" % (loc, href))
    # The pages the English entries stand for, worked out here without
    # sitemap_page (the root address is index.html).
    english_pages = set()
    for d in english:
        path = d["loc"][len(BASE_URL):] if d["loc"].startswith(BASE_URL) else "/"
        if "/" not in path:
            english_pages.add(path or "index.html")
    for L in LANGUAGES:
        prefix = BASE_URL + L.folder + "/"
        listed = set()
        for loc, e in entries.items():
            if not loc.startswith(prefix):
                continue
            page = loc[len(prefix):] or "index.html"
            listed.add(page)
            if not (site / L.folder / page).is_file():
                f.append("%s: no such page in %s/" % (loc, L.folder))
            if e["alts"].get(L.html_lang) != loc:
                f.append("%s: its hreflang %s alternate is %r" % (loc, L.html_lang, e["alts"].get(L.html_lang)))
        folder = site / L.folder
        have = set(p.name for p in folder.glob("*.html")) if folder.is_dir() else set()
        if listed != have & english_pages:
            f.append("%s: language entries for %d pages, the folder has %d of the sitemap's pages" % (
                L.code, len(listed), len(have & english_pages)))
    write_sitemap(site, final_pages)
    if (site / "sitemap.xml").read_bytes() != first:
        f.append("a second --sitemap run changed sitemap.xml")
    return f


def cmd_selftest(args):
    failures = []
    notes = []
    ex = Extraction()
    print("pages in scope: %d, scripts: %s" % (len(ex.pages), ", ".join(ex.scripts)))

    # 0. The check rules
    f = _rule_tests()
    failures += f
    print("[%s] check rules fire on broken translations and pass good ones" % ("FAIL" if f else "pass"))

    # 1. Identity: untranslated pages are the English page plus the deliberate
    #    rewrites; and the segment splice round-trips.
    QA = Language("qa", "qa", "qa", "QA", None)
    all_pages = set(ex.pages)
    half = set(sorted(ex.pages)[::2])
    f = []
    for page, info in ex.pages.items():
        for gen_set in (all_pages, half | {page}):
            out = build_page(ex, page, QA, lambda s, k: None, gen_set, [])
            f += _compare_identity(page, info.text, out)
        forced = build_page(ex, page, QA, lambda s, k: k, all_pages, [], force=True)
        froot, _ = parse_html(forced)
        notice = [el for el in iter_elements(froot) if "i18n-notice" in classes(el)]
        nspan = (notice[0].start, notice[0].end) if notice else (0, 0)
        got = [s.key for s in extract_segments(forced, froot) if not (nspan[0] <= s.start < nspan[1])]
        want = []
        for s in info.segs:
            if s.kind == "text":
                r, _ = parse_html(s.key)
                want.append(apply_edits(s.key, url_edits(r, s.key, QA, page, all_pages, None)))
            else:
                want.append(s.key)
        if got != want:
            diff = next((i for i, (x, y) in enumerate(zip(got, want)) if x != y), min(len(got), len(want)))
            f.append("%s: segments do not round-trip (%d vs %d, first difference at #%d: %r)" % (
                page, len(got), len(want), diff, (got + [None])[diff] if diff < len(got) else None))
    failures += f
    print("[%s] identity catalogs reproduce every English page except the deliberate rewrites; "
          "segments round-trip" % ("FAIL" if f else "pass"))
    for line in f[:20]:
        print("    " + line)

    tmp = Path(tempfile.mkdtemp(prefix="manual_i18n_selftest_"))
    try:
        # 2. extract is idempotent and keeps translations
        f = []
        cat = tmp / "catalogs"
        if CATALOGS.is_dir():
            shutil.copytree(str(CATALOGS), str(cat))
        else:
            cat.mkdir()
        L = LANGUAGES[0]
        extract_language(L, ex, cat)
        first = {p.name: p.read_bytes() for p in (cat / L.code).glob("*.json")}
        extract_language(L, ex, cat)
        second = {p.name: p.read_bytes() for p in (cat / L.code).glob("*.json")}
        if first != second:
            f.append("a second extract changed %s" % ", ".join(sorted(
                n for n in set(first) | set(second) if first.get(n) != second.get(n))))
        page0 = next(iter(ex.own))
        key0 = next(iter(ex.own[page0]))
        path0 = cat / L.code / (stem_of(page0) + ".json")
        obj = json.loads(path0.read_text(encoding="utf-8"))
        for item in obj["segments"]:
            if item["source"] == key0:
                item["translation"] = "SELFTEST " + key0
        obj["segments"].append({"source": "SELFTEST stale text", "translation": "x", "context": "p"})
        path0.write_bytes(dump_catalog(obj).encode("utf-8"))
        extract_language(L, ex, cat)
        obj = json.loads(path0.read_text(encoding="utf-8"))
        if not any(i["source"] == key0 and i["translation"] == "SELFTEST " + key0 for i in obj["segments"]):
            f.append("extract dropped an existing translation")
        if any(i["source"] == "SELFTEST stale text" for i in obj["segments"]):
            f.append("extract kept a text that is not on the page")
        res = evaluate_language(L, ex, cat)
        if res.problems:
            f.append("check after extract: %s" % res.problems[0])
        # A catalog that cannot be read is reported as unreadable (build
        # stops on it instead of building English pages).
        path0.write_bytes(b'{"language": "' + L.code.encode("ascii") + b'", "segments": [')
        res = evaluate_language(L, ex, cat)
        if not res.unreadable or not res.problems:
            f.append("a catalog that is not valid JSON is not reported as unreadable")
        failures += f
        print("[%s] extract is idempotent, keeps translations and drops stale texts; an unreadable catalog "
              "is reported" % ("FAIL" if f else "pass"))
        for line in f:
            print("    " + line)

        # 3. links in generated pages and script copies
        english_broken = {}
        for page, info in ex.pages.items():
            english_broken[page] = set(u for u in _page_urls(info.text) if not _resolve("", u, set(), ex.manual))
            for u in sorted(english_broken[page]):
                notes.append("the English page %s links %r, which reaches no file" % (page, u))
        f = []
        pseudo = pseudo_translate(ex)
        for lang, gen_set, translate in ((PSEUDO, all_pages, pseudo), (QA, half, lambda s, k: None)):
            pages = OrderedDict((p, build_page(ex, p, lang, translate, gen_set, [])) for p in sorted(gen_set))
            f += _check_links(ex, lang, pages, gen_set, english_broken)
            for name in ex.scripts:
                copy = build_script(ex, name, lang, translate, gen_set)
                for start, end, q, raw in js_string_literals(copy):
                    v = js_decode(raw)
                    target = v[3:] if v.startswith("../") else v
                    if v.startswith("../") or (URL_LITERAL_RE.match(v) and (ex.manual / v.split("#")[0]).is_file()):
                        if not _resolve(lang.folder, v, gen_set, ex.manual):
                            f.append("%s/%s: %r reaches no file" % (lang.folder, name, v))
                    del target
        failures += f
        print("[%s] every relative link of the generated pages and scripts reaches a file (a page of the "
              "language or the English site)" % ("FAIL" if f else "pass"))
        for line in f[:20]:
            print("    " + line)

        # 4. pseudo: no segment unaltered
        f = []
        for page, info in ex.pages.items():
            out = build_page(ex, page, PSEUDO, pseudo, all_pages, [])
            root, _ = parse_html(out)
            segs = extract_segments(out, root)
            plain = [s for s in segs if PSEUDO_OPEN not in s.key]
            if plain:
                f.append("%s: %d segment(s) not altered, e.g. %r" % (page, len(plain), plain[0].key[:80]))
            if len(segs) != len(info.segs) + 1:
                f.append("%s: %d segments in the pseudo page, %d (+1 notice) expected" % (
                    page, len(segs), len(info.segs)))
        for name in ex.scripts:
            copy = build_script(ex, name, PSEUDO, pseudo, all_pages)
            for lit in analyse_script(name, copy):
                for _, _, key in lit.pieces:
                    if PSEUDO_OPEN not in key:
                        f.append("%s: text %r not altered" % (name, key))
        failures += f
        print("[%s] the pseudo build alters every segment extract lists (pages and scripts)" % ("FAIL" if f else "pass"))
        for line in f[:20]:
            print("    " + line)

        # 5. <code translate="yes"> is translated like ordinary inline text
        f = _translate_yes_tests(ex, pseudo)
        failures += f
        print('[%s] <code translate="yes"> is extracted, labelled for the hints and altered by the pseudo '
              "build; plain <code> and translate=\"no\" stay protected" % ("FAIL" if f else "pass"))
        for line in f[:20]:
            print("    " + line)

        # 6. build --sitemap
        f = _sitemap_tests(ex, tmp)
        failures += f
        print("[%s] build --sitemap keeps every English entry, adds reciprocal alternates and entries only "
              "for pages a language folder has, and gives the same file on a second run" % ("FAIL" if f else "pass"))
        for line in f[:20]:
            print("    " + line)
    finally:
        shutil.rmtree(str(tmp), ignore_errors=True)

    for n in notes:
        print("note: " + n)
    print("selftest: %s" % ("FAILED (%d)" % len(failures) if failures else "all tests pass"))
    return EXIT_PROBLEMS if failures else EXIT_OK


def main(argv=None):
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="backslashreplace")
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command")
    p = sub.add_parser("extract", help="write or update the catalogs from the English pages")
    p.add_argument("languages", nargs="*")
    p = sub.add_parser("check", help="check every translation against its source")
    p.add_argument("languages", nargs="*")
    p = sub.add_parser("build", help="write the translated pages")
    p.add_argument("languages", nargs="*")
    p.add_argument("--out", default=str(MANUAL))
    p.add_argument("--threshold", type=float, default=DEFAULT_THRESHOLD)
    p.add_argument("--all", action="store_true")
    p.add_argument("--pseudo", action="store_true")
    p.add_argument("--sitemap", action="store_true")
    p = sub.add_parser("stats", help="the coverage table")
    p.add_argument("languages", nargs="*")
    p.add_argument("--markdown", action="store_true")
    p.add_argument("--threshold", type=float, default=DEFAULT_THRESHOLD)
    sub.add_parser("selftest", help="test the tool on the real pages")
    args = parser.parse_args(argv)
    if not args.command:
        parser.print_help()
        return EXIT_CANNOT_RUN
    if not MANUAL.is_dir():
        print("%s: the manual folder is missing" % MANUAL)
        return EXIT_CANNOT_RUN
    commands = {"extract": cmd_extract, "check": cmd_check, "build": cmd_build,
                "stats": cmd_stats, "selftest": cmd_selftest}
    try:
        return commands[args.command](args)
    except CatalogError as e:
        print(e)
        return EXIT_CANNOT_RUN


if __name__ == "__main__":
    sys.exit(main())
