"""Build the three-page guides from docs/edit. Requires Python 3 and ReportLab."""
import os
import re
from pathlib import Path
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.colors import HexColor
from reportlab.lib.pagesizes import A4

DOC = Path(__file__).resolve().parents[1] / "docs"
FONTS = Path(os.environ.get("GUIDE_FONTS", "C:/Windows/Fonts"))
EAST = {"ja": "YuGothM.ttc", "ko": "malgun.ttf", "zh-cn": "msyh.ttc", "zh-tw": "msjh.ttc"}
W, H = A4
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
            if word in "、。，）！？」" and fm.stringWidth(line+word, face, size) <= width+size:
                line += word
                continue
            result.append(line.rstrip())
            line = ""
        line = (line + word).lstrip()
    if line:
        result.append(line.rstrip())
    return result


def build(path, output=DOC, installation=None):
    code = path.stem
    lines = path.read_text("utf-8-sig").splitlines()
    title, lang, label, settings, default, translation, extra, *rest = lines
    parts, rows = rest[:8], rest[8:18]
    intro, warning, *categories = rest[18:]
    assert len(categories) == 9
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
        put(42, 33, "GTA VI    /    1.1.0" + ("    /    6Mods" if installation else ""), "Bold", 10, accent)
        put(W-42, 33, lang, body, 11, PAPER, True)
        put(40, 76, title, "Bold", 31, PAPER)
        put(42, 99, label if n == 1 else settings, body, 12, PAPER)
        rect(42, 793, W-84, 1, LINE)
        put(42, 815, "DevilFlippy", "Bold", 10, dark)
        slug = title.replace(" ", "-")
        url = "github.com/devilflippy/" + slug
        put(134, 815, url, "Regular", 9, DIM)
        c.linkURL("https://"+url, (134, H-822, 366, H-802), relative=0)
        put(W-42, 815, "0%d  /  03" % n, "Bold", 10, dark, True)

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
    header(2)
    ini = title.replace(" ", "") + ".ini"
    put(42, 144, folder + title.replace(" ", "") + "/" + ini, "Bold", 12, dark)
    y = 165
    for line in wrap(default, body, 11, W-84):
        put(42, y, line, body, 11)
        y += 16
    y += 9
    for size in (10.8, 10.5, 10, 9.5):
        table = [(key, value, wrap(desc, body, size, W-268)) for key,value,desc in
                 (row.split("|", 2) for row in rows)]
        leading = size*1.25
        space = (778-y-sum(len(r[2]) for r in table)*leading-(126 if extra != "-" else 0))/len(table)
        if space >= 6:
            break
    if space < 6:
        raise ValueError(("page 2",code))
    space = min(space, 25)
    for i, (key, value, paragraph) in enumerate(table):
        height = len(paragraph)*leading+space
        rect(42, y, W-84, height, "#F0F4F7" if i%2 == 0 else PAPER)
        pos = y+space/2+size
        put(50, pos, key, "Bold", 9.4)
        put(206, pos, value, "Bold", 11, dark, True)
        for line in paragraph:
            put(222, pos, line, body, size)
            pos += leading
        y += height
    if extra != "-":
        y += 34
        put(42, y, "[Clothing.Addons]", "Bold", 12, dark)
        for line in wrap(extra, body, 11, W-84):
            y += 16
            put(42, y, line, body, 11)
    assert y <= 781, (code, y)
    c.showPage()
    header(3)
    put(42, 151, "[Weapons.Categories]", "Bold", 17, dark)
    y = 179
    for line in wrap(intro, body, 11, W-84):
        put(42, y, line, body, 11)
        y += 16
    y += 14
    for idx, row in enumerate(categories):
        key, name = row.split("|")
        rect(42, y, W-84, 31, "#F0F4F7" if idx % 2 == 0 else PAPER)
        put(53, y+20, key+" = 0", "Bold", 10)
        put(238, y+20, name, body, 11)
        y += 31
    y += 37
    put(42, y, "Kozlov Hind", "Bold", 15, dark)
    y += 23
    for line in wrap(warning, body, 11.5, W-84):
        put(42, y, line, body, 11.5)
        y += 17
    assert y <= 784, (code, y)
    c.showPage()
    c.save()


if __name__ == "__main__":
    font("Regular", "arial.ttf")
    font("Bold", "arialbd.ttf")
    for p in sorted((DOC / "edit").glob("*.txt")):
        build(p)
        print(p.stem, "OK")
