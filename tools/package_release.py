"""Package a tested build and its guides for manual installation and 6Mods."""
from hashlib import sha256
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

from package_6mods import LANGUAGES, NAME, ROOT, build


def package():
    out = ROOT / "out"
    target = out / (NAME + ".zip")
    names = ["LICENSE", "README.md"]
    names.extend("licenses/" + f.name for f in (ROOT / "licenses").glob("*.txt"))
    names.extend("docs/" + lang + ".pdf" for lang in LANGUAGES)
    entries = {name: (ROOT / name).read_bytes() for name in names}
    entries["mods/UnderCoverCarry.asi"] = (out / "mods/UnderCoverCarry.asi").read_bytes()
    settings = ["mods/UnderCoverCarry/UnderCoverCarry.default.ini"]
    settings.extend(f"mods/UnderCoverCarry/Languages/UnderCoverCarry.{lang}.txt" for lang in LANGUAGES)
    for name in settings:
        entries[name] = (ROOT / name).read_bytes()
        if entries[name] != (out / name).read_bytes():
            raise ValueError("Rebuild before packaging: " + name)
    with ZipFile(target, "w") as archive:
        for name, data in sorted(entries.items()):
            archive.writestr(ZipInfo(name), data, compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(target) as archive:
        if archive.testzip() or archive.namelist() != sorted(entries):
            raise ValueError("Manual ZIP check failed")
    digest = sha256(target.read_bytes()).hexdigest()
    target.with_suffix(".sha256").write_text(digest + "  " + target.name + "\n", encoding="ascii")
    print(target.name, digest)
    build(target)


if __name__ == "__main__":
    package()
