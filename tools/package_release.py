"""Package a tested build and its guides for manual installation and 6Mods."""
from hashlib import sha256
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

from package_6mods import LANGUAGES, NAME, ROOT, build


def write(target, entries):
    with ZipFile(target, "w") as archive:
        for name, data in sorted(entries.items()):
            archive.writestr(ZipInfo(name), data, compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(target) as archive:
        if archive.testzip() or archive.namelist() != sorted(entries):
            raise ValueError("Archive check failed: " + target.name)
    digest = sha256(target.read_bytes()).hexdigest()
    target.with_suffix(".sha256").write_text(digest + "  " + target.name + "\n", encoding="ascii", newline="\n")
    print(target.name, digest)


def link_readme():
    return """# Under Cover Carry: link for Kerosene, 6Mods only

FR : ce fichier va dans mods, à côté de Kerosene.asi. Il affiche les réglages de Under Cover Carry dans le menu Addons de Kerosene. Installe aussi Under Cover Carry avec son ZIP 6Mods. Inutile avec le ZIP manuel.

EN: this file goes to mods, next to Kerosene.asi. It shows the settings of Under Cover Carry in the Addons menu of Kerosene. Also install Under Cover Carry with its 6Mods ZIP. Not needed with the manual ZIP.
"""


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
    write(target, entries)
    build(target)
    link = "UnderCoverCarryKerosene.asi"
    write(out / (NAME + "-6Mods-Kerosene.zip"), {
        "mods/" + link: (out / "6mods" / link).read_bytes(),
        "docs/LICENSE": entries["LICENSE"], "docs/licenses/kerosene.txt": entries["licenses/kerosene.txt"],
        "docs/README.md": link_readme().encode("utf-8")})


if __name__ == "__main__":
    package()
