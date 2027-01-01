# Under Cover Carry

![Under Cover Carry — nightclub cover art](images/under-cover-carry.png)

Conceal an owned long gun from the weapon wheel and retrieve it from the same slot. By default you can hide one gun at a time, if it fits under your jacket, coat or zip-up hoodie.

> [!WARNING]
> During testing, a **stolen Kozlov Hind** disappeared after it was placed in a vehicle trunk. Avoid storing a stolen Hind in the trunk. The purchased version was not tested in the trunk.

[Known issues and planned features](#known-issues-and-planned-features)

**GTA VI · Story Mode · PC · 1.2.0**

**[Download · Under-Cover-Carry-1.2.0-6Mods.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.2.0/Under-Cover-Carry-1.2.0-6Mods.zip)** · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.2.0/Under-Cover-Carry-1.2.0-6Mods.sha256)

**6Mods + VISE** — Choose the matching Under-Cover-Carry-1.2.0-6Mods.zip in **My Mods → Install an archive from this PC**. Confirm that all **15 files** target **VISE plugins**. The 13 guides, README and license notices stay in `docs/` inside the ZIP. Use VISE's included ViceHook bridge. Keep one installation only. Retrieve concealed guns and back up your INI before removing a previous copy.

[6Mods package guide](docs/edit/6mods/README.md)

**Why keep the .txt files?** The mod loads menu translations from `UnderCoverCarry/Languages/UnderCoverCarry.<language>.txt`. Only `plugins/` goes into the game.

### 1.2.0 · Size limit and in-game settings

- A gun can be hidden only if it fits under what you wear. Its length, its height, its parts and the cut of the garment all count. You can change the margins or turn this off.
- An eye shows the result in the wheel, with the reason. With [Quick Mount Wheel](https://github.com/devilflippy/Quick-Mount-Wheel) 1.1.0, each part has its own eye.
- The mod no longer holds the game at 60 FPS while the wheel is open.
- The mod keeps working after you load a save. It used to stay off until the next restart.
- Settings are in English, sorted by topic, and have a page in the Kerosene menu.

### In-game settings with Kerosene

With [Kerosene](https://github.com/ACDevkit/Kerosene) loaded from the same folder as the mod, its menu shows a **Under Cover Carry** page under **Addons** with the same settings, in the mod's language. Kerosene is optional. Without it, edit the INI file. Both change the same file.

**With 6Mods**, Kerosene goes to `mods/` and this mod to `plugins/`, so Kerosene cannot see it. Also install [Under-Cover-Carry-1.2.0-6Mods-Kerosene.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.2.0/Under-Cover-Carry-1.2.0-6Mods-Kerosene.zip), a small link file for Kerosene's folder. You do not need it with the manual ZIP.

### Updating from 1.1.0 or older

Settings names are now in English. On first launch the mod rewrites your settings file with the new names and keeps your values. Your old file stays beside it as `UnderCoverCarry.before-1.2.0.ini`. The size limit then replaces the short list, unless you had turned on a weapon category: in that case you keep your list. If you had turned the list off, any long gun stays allowed.

### Manual installation

[Download · Under-Cover-Carry-1.2.0.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.2.0/Under-Cover-Carry-1.2.0.zip) · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.2.0/Under-Cover-Carry-1.2.0.sha256)

Use the mod ZIP in Releases. GitHub source archives do not include playable modules.

## Known issues and planned features

Please check these lists before opening an [issue](https://github.com/devilflippy/Under-Cover-Carry/issues): everything here is already known or planned.

### Known issues

- During testing, a **stolen Kozlov Hind** disappeared after it was placed in a vehicle trunk. Avoid storing a stolen Hind in the trunk. The purchased version was not tested in the trunk.

### Planned features

None announced at the moment.

### Bugs and ideas

**Found a bug or have an idea?** Open an [issue](https://github.com/devilflippy/Under-Cover-Carry/issues/new) on GitHub and include:
- your mod version and PC port (for example Vodka or Vodka Continued) with its version
- what you did, what happened and what you expected, with a video or screenshot if you can
- keyboard and mouse, or controller model and USB or Bluetooth
- your other gameplay or control mods
- for display or mouse problems, your resolution and Windows display scale
- `vise.log`, and `QuickMountWheel.log` if you use Quick Mount Wheel, from the same session. Remove any personal paths first.

For an idea, just describe what you would like and why.

## Manuals for the manual ZIP

For 6Mods, use the guides in the 6Mods ZIP. Its settings and translations live in `plugins/`. The rest of this page describes the manual ZIP.

[English](docs/en.pdf) · [Français](docs/fr.pdf) · [Deutsch](docs/de.pdf) · [Italiano](docs/it.pdf) · [Español (España)](docs/es.pdf)

[Español (Latinoamérica)](docs/es-mx.pdf) · [Português (Brasil)](docs/pt-br.pdf) · [Polski](docs/pl.pdf) · [Русский](docs/ru.pdf) · [日本語](docs/ja.pdf)

[한국어](docs/ko.pdf) · [简体中文](docs/zh-cn.pdf) · [繁體中文](docs/zh-tw.pdf)

## Getting started

Use an offline Story Mode profile on Windows x64. Back up your save. Retrieve concealed guns before saving and exiting, then close the game and back up your personal INI before updating. Keep only one copy installed.

The target is GTA VI 1.0.2.1 with ViceHook or the ViceHook bridge included with VISE. The game, launcher and loaders are not bundled. Under Cover Carry works independently or alongside Quick Mount Wheel.

For manual installation, copy the contents of the release `mods/` folder into `mods/` beside `vodka.exe`. Keep `UnderCoverCarry.asi` next to the entire `UnderCoverCarry/` directory. On first launch the mod uses an existing personal `UnderCoverCarry/UnderCoverCarry.ini`, imports a legacy INI if present, or creates one from `UnderCoverCarry.default.ini`. Edit the personal file with the game closed.

### Controls

1. Hold **Tab** or **LB/L1** and highlight a long gun you bought.
2. Press **B** or **D-pad down**. Press again before closing to cancel.
3. Release the wheel to confirm. A crossed-out eye marks a concealed gun. Repeat to retrieve it. A green eye means that the gun can be hidden, a red eye that a part makes it too big, and a red cross that no part would help. Highlight the gun to see why.

To rebind, set `Conceal = B` in `[Keyboard]` or `Conceal = DpadDown` in `[Controller]` to your preferred button. The previous left/right shortcuts are no longer used.

### Which guns can be hidden

`GunLimit` in `[Rules]` has three values.

- `size` (default): the gun and its parts must fit under what you wear. Small sights, lights, lasers and grips are not counted. Folding stocks count as folded. `[SizeLimit]` holds the margins, in centimeters, and a more forgiving mode.
- `list`: a fixed list of short guns. It includes the PD-90, Vatra, DW-9, VF5 (except the longer Guardia Brothers variant), VF5C, Hobo, Shortstraw, Gorse 425, Verro and Kozlov Hind. Each switch at `1` in `[GunList]` adds a whole category. For example, `AssaultRifles = 1` adds the Duke 556.
- `none`: any long gun you own.

Ownership, clothing and the one-gun limit still apply according to their own rules. Pistols and revolvers use the game's own holsters. For a modded sawn-off shotgun, add its eight-digit weapon hash under `[Weapons.Addons]`, for example `0x1234ABCD = sawnoff` with the actual hash.

### Inventory and clothing limits

- The mod compares the acquired inventory entry and the selected instance’s GUID. A pickup with no matching acquired entry is ineligible. A hidden gun is stowed. Its wheel card is maintained separately from the native carried list.
- The clothing check uses equipped inventory records at concealment time. Changing clothes cannot block retrieval. The default rule accepts recognized outerwear that opens at the front with a zip or buttons, including zip-up hoodies, short jackets and sleeveless jackets. It rejects pullovers. Clothes added by mods follow the next rule.
- Clothes added by mods, such as [Leonida Outfitters](https://github.com/SirReborn/leonida-outfitters), are recognized by the category the game gives them. With `AddedClothes = jackets` (default), added jackets and coats can hide a gun. `all` also accepts added hoodies and gilets, even those without a full zip. `listed` accepts only your own list. For the size limit, an added jacket, hoodie or gilet counts as medium length and an added coat as long.
- To accept, refuse or resize one added item, put the item's eight-digit inventory hash in [Clothing.Addons] in the INI, followed by an allowed garment type and cut, or by **none** to refuse it. This list comes first. For example, **0x1234ABCD = jacket, regular** illustrates the syntax with a fictional ID. Ask the clothing author for the actual hash. Visual-only replacements without new IDs inherit the original classification.
- Early trunk recall can trigger at another vehicle with an open trunk. Set EarlyRecall to 0 to wait until the actual inventory closes. Explicit deposits take priority. Verify the inventory before saving.
- Machine guns, rifles, sniper rifles and scopes never pass the size limit. Neither do launchers, except the Hauners H-AT (not its Story Version), which is measured like any other gun. Put a gun under `[Weapons.Exceptions]` to always accept or refuse it.
- Hidden state is session-local. Retrieve weapons before saving, changing character, reloading or removing the mod. After a save is loaded, the mod follows the new player the next time the wheel opens.
- [Quick Mount Wheel](https://github.com/devilflippy/Quick-Mount-Wheel) can use the optional hidden-weapon identifier to show calculated stats. Its workshop rules remain separate.

## Editing and rebuilding

- To reproduce the 6Mods ZIP with the same binaries, run `python tools/package_6mods.py path/to/Under-Cover-Carry-1.2.0.zip` using the verified manual release ZIP with its matching .sha256 file, Python 3.10+, ReportLab and the guide fonts. The script checks the original SHA-256 and writes the ZIP and its checksum to `out/`. Edit the translated installation paragraphs in [install.txt](docs/edit/6mods/install.txt).
- [Settings template](mods/UnderCoverCarry/UnderCoverCarry.default.ini) groups the settings by topic, with an explanation for each. The guides explain them in every language. Restart after editing the file.
- In [Languages](mods/UnderCoverCarry/Languages), edit the right side of each **English key = translation** line in **UnderCoverCarry.xx.txt**. Keep the spaces around the equals sign and save as UTF-8. Missing entries fall back to English. The same lines are used in the mod, in the Kerosene menu and in the guides. Keep each line under 1,190 bytes. Set **Language = auto** or choose a code such as **fr** or **es-mx**.
- The [editable guides](docs/edit) use one line per field. The settings tables come from the Languages files and the settings template. Run **python tools/manuals.py** with Python 3 and ReportLab to regenerate the PDFs. The script uses Windows fonts. Set GUIDE_FONTS to override the font directory.
- Use an **x64 Native Tools Command Prompt for VS 2022** with C++20 and the Windows SDK. Run **test.cmd** for offline tests, then **build.cmd**. The build writes to **out**. Regenerate the manuals and run `python tools/package_release.py` for both ZIPs and checksums. Neither command starts the game.
- To uninstall, close the game and remove only the files supplied by this mod. Leave shared folders and dependencies in place.

## Credits and license

[GPL-3.0-only](LICENSE) from 1.1.0 · DevilFlippy. Versions through 1.0.2 remain available under [MIT](licenses/devilflippy-mit.txt). Unofficial project for Story Mode. No affiliation with Rockstar Games or Take-Two.

- [VISE](https://github.com/letilav0/VISE) and [ViceHook](https://github.com/0x000NULL/vicehook) for the plugin and script interfaces. See [notices](licenses).
- [Neon Weapon Wheel](https://github.com/lima-ux/neon-weapon-wheel) by lima-ux for wheel layout research.
- [Kerosene](https://github.com/ACDevkit/Kerosene) by ACDevkit and contributors for wardrobe data. The MIT notice is included in [the catalog](src/catalogue_tenues.hpp).
- The cover illustration was created with generative AI. It is not a gameplay screenshot.
