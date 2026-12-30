"""Build local 6Mods test archives after build.cmd. Never install anything."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
mod = "UnderCoverCarry"
wheel = mod == "QuickMountWheel"
langs = "de en es es-mx fr it ja ko pl pt-br ru zh-cn zh-tw".split()
assets = [f"{mod}/{mod}.default.ini", *(f"{mod}/Languages/{mod}.{lang}.txt" for lang in langs)]
if wheel:
    assets += [f"{mod}/Data/{mod}.txt", *(f"{mod}/Icons/jeu-{n:02}.png" for n in range(2, 14))]
base = {a: (root / "mods" / a).read_bytes() for a in assets}
base[mod + ".asi"] = (root / "out" / "mods" / (mod + ".asi")).read_bytes()
for host, folder in [("VISE", "plugins"), ("ViceHook", "mods")]:
    payload = {folder + "/" + key: data for key, data in base.items()}
    if wheel and host == "VISE":
        circle = "plugins/QuickMountWheelCircle.asi"
        payload[circle] = (root / "out" / circle).read_bytes()
    target = root / "out" / f"{root.name}-TEST-HUD-{host}-6Mods.zip"
    with ZipFile(target, "w", ZIP_DEFLATED) as z:
        for key, data in payload.items():
            z.writestr(key, data)
        z.write(root / "LICENSE", "docs/LICENSE")
        for notice in sorted((root / "licenses").glob("*.txt")):
            z.write(notice, "docs/licenses/" + notice.name)
        z.writestr("docs/README.md", f"""# {mod} TEST — {host}
FR — Installe une seule variante. Vérifie la destination {folder}/ dans 6Mods.
Le chargeur doit déjà être présent. Conserve une copie de tes réglages.
Le correctif du cercle de Quick Mount Wheel nécessite VISE.
EN — Install only one variant. Check the {folder}/ destination in 6Mods.
The loader must already be present. Back up your settings.
Quick Mount Wheel's circle adjustment requires VISE.
""")
    with ZipFile(target) as z:
        assert z.testzip() is None
        assert {k: z.read(k) for k in z.namelist() if not k.startswith("docs/")} == payload
    print(target.name, len(payload))
