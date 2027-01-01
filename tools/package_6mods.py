"""Repackage the verified 1.2.0 ZIP for 6Mods. No game or build tools needed."""
from hashlib import sha256
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

import manuals

NAME = "Under-Cover-Carry-1.2.0"
LANGUAGES = "de en es es-mx fr it ja ko pl pt-br ru zh-cn zh-tw".split()
ROOT = Path(__file__).resolve().parents[1]
EDIT = ROOT / "docs" / "edit" / "6mods"


def check_layout(payload, docs):
    allowed = {"UnderCoverCarry.asi", "UnderCoverCarry/UnderCoverCarry.default.ini"}
    allowed.update(f"UnderCoverCarry/Languages/UnderCoverCarry.{lang}.txt" for lang in LANGUAGES)
    expected = {"plugins/" + name for name in allowed}
    guides = {"docs/README.md", "docs/LICENSE", "docs/licenses/vicehook.txt", "docs/licenses/vise.txt"}
    guides.update("docs/licenses/" + file + ".txt" for file in
                  ("devilflippy-mit", "kerosene", "neon-weapon-wheel"))
    guides.update(f"docs/{lang}.pdf" for lang in LANGUAGES)
    if set(payload) != expected or set(docs) != guides:
        raise ValueError(f"Unexpected or missing paths: {sorted((expected ^ payload.keys()) | (guides ^ docs.keys()))}")
    if set(payload.values()).intersection(docs.values()):
        raise ValueError("A document was also included among the installed files")


def build(source):
    digest = sha256(source.read_bytes()).hexdigest()
    if source.name != NAME + ".zip" or source.with_suffix(".sha256").read_text("ascii").split() != [digest, source.name]:
        raise ValueError("Expected the unmodified " + NAME + ".zip")
    payload = {}
    docs = {"docs/README.md": (EDIT / "README.md").read_bytes()}
    with ZipFile(source) as original:
        for name in original.namelist():
            if name.startswith(("mods/", "plugins/")):
                dest = "plugins/" + name.split("/", 1)[1]
                if dest in payload:
                    raise ValueError("Duplicate " + dest)
                payload[dest] = original.read(name)
            elif name == "LICENSE" or name.startswith("licenses/"):
                docs["docs/" + name] = original.read(name)
    instructions = dict(row.split("|", 1) for row in
                        (EDIT / "install.txt").read_text("utf-8").splitlines())
    manuals.font("Regular", "arial.ttf")
    manuals.font("Bold", "arialbd.ttf")
    with TemporaryDirectory() as work:
        for path in sorted((manuals.DOC / "edit").glob("*.txt")):
            manuals.build(path, Path(work), instructions[path.stem])
            docs["docs/" + path.stem + ".pdf"] = (Path(work) / (path.stem + ".pdf")).read_bytes()
    check_layout(payload, docs)
    target = ROOT / "out" / (NAME + "-6Mods.zip")
    target.parent.mkdir(exist_ok=True)
    entries = {**payload, **docs}
    with ZipFile(target, "w") as archive:
        for name, data in sorted(entries.items()):
            archive.writestr(ZipInfo(name), data, compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(target) as archive:
        if archive.testzip() or archive.namelist() != sorted(entries):
            raise ValueError("Archive check failed")
        for name, data in entries.items():
            if archive.read(name) != data:
                raise ValueError(name)
    digest = sha256(target.read_bytes()).hexdigest()
    target.with_suffix(".sha256").write_text(digest + "  " + target.name + "\n", encoding="ascii", newline="\n")
    print(target.name, len(payload), "plugin files,", len(docs), "docs,", digest)


if __name__ == "__main__":
    build(Path(sys.argv[1]))
