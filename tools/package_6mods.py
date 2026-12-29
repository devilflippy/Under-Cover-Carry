"""Repackage the verified public v1.0.0 ZIP for 6Mods. No game or build tools needed."""
from hashlib import sha256
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

import manuals

NAME = "Under-Cover-Carry-1.0.0"
DIGEST = "ada6a2eb7440876d4e6daa08122342199d3f7dceed3ce6f4fbbac92064c44602"
COUNT = 15
ROOT = Path(__file__).resolve().parents[1]
EDIT = ROOT / "docs" / "edit" / "6mods"


def build(source):
    if sha256(source.read_bytes()).hexdigest() != DIGEST:
        raise ValueError("Expected the unmodified public " + NAME + ".zip")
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
    if len(payload) != COUNT:
        raise ValueError("Unexpected install count")
    instructions = dict(row.split("|", 1) for row in
                        (EDIT / "install.txt").read_text("utf-8").splitlines())
    manuals.font("Regular", "arial.ttf")
    manuals.font("Bold", "arialbd.ttf")
    with TemporaryDirectory() as work:
        for path in sorted((manuals.DOC / "edit").glob("*.txt")):
            manuals.build(path, Path(work), instructions[path.stem])
            docs["docs/" + path.stem + ".pdf"] = (Path(work) / (path.stem + ".pdf")).read_bytes()
    if len(docs) != 17:
        raise ValueError("Expected 13 guides, 3 license files and a README")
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
    target.with_suffix(".sha256").write_text(digest + "  " + target.name + "\n", encoding="ascii")
    print(target.name, len(payload), "plugin files,", len(docs), "docs,", digest)


if __name__ == "__main__":
    build(Path(sys.argv[1]))
