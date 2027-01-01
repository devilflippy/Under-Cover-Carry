"""Build the guides from docs/edit. Requires Python 3 and ReportLab.

The settings tables use the texts of the Kerosene menu: src/menu_rows.hpp, translated in mods/*/Languages, with the default
values of the settings template. Nothing to translate twice. The same script is used by both mods."""
import os
import re
from pathlib import Path
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.colors import HexColor
from reportlab.lib.pagesizes import A4

ROOT = Path(__file__).resolve().parents[1]
DOC = ROOT / "docs"
FONTS = Path(os.environ.get("GUIDE_FONTS", "C:/Windows/Fonts"))
EAST = {"ja": "YuGothM.ttc", "ko": "malgun.ttf", "zh-cn": "msyh.ttc", "zh-tw": "msjh.ttc"}
W, H = A4
TEMPLATE = next(ROOT.glob("mods/*/*.default.ini"))
MOD = TEMPLATE.parent.name
VERSION = re.search(r"(\d+\.\d+\.\d+) - settings", TEMPLATE.read_text("utf-8")).group(1)
INK, DIM, PAPER, LINE = "#161D30", "#4C586A", "#FFFFFF", "#D9DFE7"


def font(name, file):
    if name not in fm.getRegisteredFontNames():
        fm.registerFont(TTFont(name, str(FONTS / file), subfontIndex=0))
    return name


def wrap(text, face, size, width):
    """Wrap words or East Asian characters, preserving identifiers."""
    result = []
    line = ""
    for word in re.findall(r"[^\s\u3000-\u9fff\uf900-\ufaff]+|[^\s]|\s+", text):
        if line and fm.stringWidth(line+word, face, size) > width:
            if word in "、。，）！？」:" and fm.stringWidth(line+word, face, size) <= width+size:
                line += word
                continue
            result.append(line.rstrip())
            line = ""
        line = (line + word).lstrip()
    if line:
        result.append(line.rstrip())
    return result


def defaults():
    """Section -> key -> default value, in the order of the template."""
    found, section = {}, None
    for line in TEMPLATE.read_text("utf-8").splitlines():
        if line.startswith("["):
            section = found.setdefault(line[1:line.index("]")], {})
        elif "=" in line and not line.startswith(";"):
            key, value = line.split("=", 1)
            section[key.strip()] = value.strip()
    return found


def table(code):
    """The settings of the menu as (section, None) titles and (key, value, text) rows. Keys and buttons are left out."""
    words = {}
    for line in (TEMPLATE.parent / "Languages" / f"{MOD}.{code}.txt").read_text("utf-8-sig").splitlines():
        if " = " in line and not line.startswith("#"):
            key, text = line.split(" = ", 1)
            words[key] = text
    usual = defaults()
    rows, last = [], None
    source = (ROOT / "src" / "menu_rows.hpp").read_text("utf-8")
    for kind, section, key, label, description, choices in re.findall(
            r'\{Kind::(\w+), "([^"]*)", "([^"]*)", "([^"]*)", (?:"([^"]*)"|k\w+)(?:, "([^"]*)")?', source):
        if kind in ("page", "head", "back", "typed"):
            continue
        if section != last:
            rows.append((section, None))
            last = section
        text = words.get(label, label)
        if description:
            text += (":" if code in EAST else ". ") + words.get(description, description)
        if kind == "list" and choices:
            names = ", ".join(v + " = " + words.get(name, name) for v, name in (c.split("=", 1) for c in choices.split("|")))
            text += " (" + names + ")"
        rows.append((key, usual[section][key], text))
    return rows


def build(path, output=DOC, installation=None):
    code = path.stem
    lines = path.read_text("utf-8-sig").splitlines()
    title, lang, label, settings, default, translation, extra, *parts = lines
    warning = parts.pop() if len(parts) == 9 else ""
    assert len(parts) == 8, code
    folder = "mods/"
    if installation:
        folder = "plugins/"
        translation = folder + translation.removeprefix("mods/")
        parts[1] = installation
    body = font(code, EAST[code]) if code in EAST else "Regular"
    heading = body if code in EAST else "Bold"
    dark, accent = ("#8F234F", "#FF85AE") if title.startswith("Under") else ("#00685F", "#48E5CB")
    target = output / (code + ".pdf")
    c = Canvas(str(target), pagesize=A4, invariant=1, pageCompression=1)
    c.setAuthor("DevilFlippy")
    c.setTitle(title + " | " + lang)
    c.setCreator("DevilFlippy")
    c.setSubject(label)

    def rect(x, top, w, h, color):
        c.setFillColor(HexColor(color))
        c.rect(x, H-top-h, w, h, fill=1, stroke=0)

    def put(x, baseline, s, face="Regular", size=11, color=INK, right=False):
        if not s:
            return
        missing = [v for v in s if not fm.getFont(face).face.charToGlyph.get(ord(v))]
        if missing:
            raise ValueError((code, face, missing))
        length = fm.stringWidth(s, face, size)
        if (x-length if right else x) < 30 or (x if right else x+length) > W-30:
            raise ValueError((code, s, length))
        c.setFillColor(HexColor(color))
        c.setFont(face, size)
        (c.drawRightString if right else c.drawString)(x, H-baseline, s)

    def header(n):
        rect(0, 0, W, 114, INK)
        rect(0, 0, 8, 114, accent)
        put(42, 33, "GTA VI    /    " + VERSION + ("    /    6Mods" if installation else ""), "Bold", 10, accent)
        put(W-42, 33, lang, body, 11, PAPER, True)
        put(40, 76, title, "Bold", 31, PAPER)
        put(42, 99, label if n == 1 else settings, body, 12, PAPER)
        rect(42, 793, W-84, 1, LINE)
        put(42, 815, "DevilFlippy", "Bold", 10, dark)
        slug = title.replace(" ", "-")
        url = "github.com/devilflippy/" + slug
        put(134, 815, url, "Regular", 9, DIM)
        c.linkURL("https://"+url, (134, H-822, 366, H-802), relative=0)
        put(W-42, 815, "0%d" % n, "Bold", 10, dark, True)

    header(1)
    for size in (12, 11.5, 11, 10.5, 10):
        paragraphs = [wrap(v, body, size, W-128) for v in parts[1::2]]
        leading = size*1.39
        spare = 637 - sum(map(len, paragraphs))*leading - 4*36 - 29
        if spare >= 50:
            break
    if spare < 50:
        raise ValueError(("page 1", code))
    y = 153
    for i, paragraph in enumerate(paragraphs):
        if i:
            rect(42, y-24, W-84, .75, LINE)
        put(42, y, "0%d" % (i+1), "Bold", 12, dark)
        put(84, y, parts[i*2], heading, 16, dark)
        y += 24
        for line in paragraph:
            put(84, y, line, body, size)
            y += leading
        if i == 2:
            rect(84, y-5, W-128, 24, "#EFF3F7")
            put(94, y+11, translation, "Bold", 10, dark)
            y += 29
        if i < 3:
            y += min(48, 12 + spare/3)
    assert y <= 788, (code, y)
    c.showPage()
    page = 2
    header(page)
    ini = title.replace(" ", "") + ".ini"
    put(42, 144, folder + title.replace(" ", "") + "/" + ini, "Bold", 12, dark)
    y = 165
    for line in wrap(default, body, 11, W-84):
        put(42, y, line, body, 11)
        y += 16
    y += 4
    size, leading, odd = 10, 12.5, False
    rows = table(code)
    for i, row in enumerate(rows):
        paragraph = wrap(row[2], body, size, W-298) if len(row) == 3 else []
        height = len(paragraph)*leading + 9 if paragraph else 27
        needed = height if paragraph else height + 4*leading + 9  # a title stays with its first row
        if y + needed > 781:
            c.showPage()
            page += 1
            header(page)
            y = 130
        if not paragraph:
            put(42, y+19, "[" + row[0] + "]", "Bold", 11.5, dark)
            odd = False
        else:
            rect(42, y, W-84, height, PAPER if odd else "#F0F4F7")
            odd = not odd
            pos = y + 4.5 + size
            put(50, pos, row[0], "Bold", 9.4)
            put(236, pos, row[1], "Bold", 10.5, dark, True)
            for line in paragraph:
                put(252, pos, line, body, size)
                pos += leading
        y += height
    for head, text in (("[Clothing.Addons]", extra if extra != "-" else ""), ("Kozlov Hind", warning)):
        if not text:
            continue
        paragraph = wrap(text, body, 11, W-84)
        if y + 40 + 16*len(paragraph) > 781:
            c.showPage()
            page += 1
            header(page)
            y = 120
        y += 32
        put(42, y, head, "Bold", 12, dark)
        for line in paragraph:
            y += 16
            put(42, y, line, body, 11)
    assert y <= 781, (code, y)
    c.showPage()
    c.save()


if __name__ == "__main__":
    font("Regular", "arial.ttf")
    font("Bold", "arialbd.ttf")
    for p in sorted((DOC / "edit").glob("*.txt")):
        build(p)
        print(p.stem, "OK")
