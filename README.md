# Under Cover Carry

## 1.0.2-rc3 · Controller test / Test manette

RC3 reads the newest state when Windows delivers two USB reports at once. Holding L1 should now keep the wheel active. Check for stable prompts, D-pad input and a single action on release.

La rc3 lit l’état le plus récent lorsque Windows regroupe deux rapports USB. Maintiens L1 pour vérifier que les commandes restent visibles et utilise une seule fois la croix directionnelle avant de relâcher L1.

**EN** · This local candidate includes the ViceHook game base fix and an independent PlayStation reader. DualSense, DualSense Edge and DualShock 4 can use shared read-only USB or Bluetooth input even if the VISE bridge does not report them. Xbox stays on the host. Under [Manette], set Symboles to auto, ps or xbox. Your existing bindings and INI still work. Quick Mount Wheel is optional. Test after "ready" appears in the host log if it provides logging. The first controller wheel action reports PlayStation HID or ViceHook once for each source.

**FR** · Cette version de test réunit le correctif de démarrage ViceHook et la lecture directe des DualSense, DualSense Edge et DualShock 4 en USB ou Bluetooth. La manette Xbox passe par le chargeur. Le paramètre Symboles de [Manette] accepte auto, ps ou xbox. Les anciens réglages restent valides. Quick Mount Wheel est facultatif. Attends le message « ready » si le chargeur tient un journal. La première ouverture à la manette indique la source, PlayStation HID ou ViceHook.

Les liens ci-dessous concernent la version publiée 1.0.1. / The links below refer to the public 1.0.1 release.

![Under Cover Carry — nightclub cover art](images/under-cover-carry.png)

Conceal an owned long gun from the weapon wheel and retrieve it from the same slot. By default, only one gun can be hidden and the character needs suitable outerwear.

Dissimule une arme longue qui t’appartient directement depuis la roue. Par défaut, tu peux en cacher une à la fois, avec une veste, un manteau ou un sweat à capuche compatible.

**GTA VI · Story Mode · PC · 1.0.1**

**[Download for 6Mods / Télécharger pour 6Mods](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.1/Under-Cover-Carry-1.0.1-6Mods.zip)** · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.1/Under-Cover-Carry-1.0.1-6Mods.sha256)

**6Mods + VISE** — Choose the ZIP above in **My Mods → Install an archive from this PC**. Confirm that all **15 files** target **VISE plugins**. The 13 guides, README and license notices stay in `docs/` inside the ZIP. Use VISE's included ViceHook bridge. Keep one installation only. Retrieve concealed guns and back up your INI before removing a previous copy.

**6Mods + VISE** — Dans **Mes mods → Installer une archive du PC**, sélectionne le ZIP ci-dessus. Vérifie que les **15 fichiers** vont dans **Plugins VISE**. Les 13 guides, le README et les licences restent dans `docs/` dans le ZIP. Utilise le pont ViceHook fourni par VISE. Garde une seule installation. Récupère les armes dissimulées et sauvegarde tes réglages avant de retirer une ancienne copie.

[6Mods package guide / Guide du paquet 6Mods](docs/edit/6mods/README.md)

**Why keep the .txt files?** The mod loads menu translations from `UnderCoverCarry.<language>.txt`. Only `plugins/` goes into the game.

**Pourquoi garder les .txt ?** Le mod lit les traductions des menus dans `UnderCoverCarry.<langue>.txt`. Seul le contenu de `plugins/` doit être installé.

### 1.0.1 · VISE HUD fix / Correctif d’affichage VISE

VISE could hide the concealment prompts and crossed-eye indicator. The plugin now identifies itself to VISE so it can draw the overlay. The defaults remain one concealed long gun and suitable outerwear. A change of outfit does not prevent retrieval.

Les commandes de dissimulation et l’œil barré pouvaient disparaître sous VISE. VISE reconnaît désormais le module et peut afficher ces indicateurs. Par défaut, une seule arme longue peut être cachée et un vêtement adapté reste obligatoire. Tu peux toujours la récupérer après avoir changé de tenue.

### Manual installation / Installation manuelle

[Download Under-Cover-Carry-1.0.1.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.1/Under-Cover-Carry-1.0.1.zip) · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.1/SHA256SUMS.txt)

Use the mod ZIP in Releases. GitHub source archives do not include playable modules.

Télécharge le ZIP du mod dans Releases. Les archives de code source ne contiennent aucun module compilé.

## Manuals for the manual ZIP / Guides de la version manuelle

For 6Mods, use the guides in the 6Mods ZIP. Its settings and translations live in `plugins/`. The rest of this page describes the manual ZIP.

Pour 6Mods, utilise les guides de son ZIP. Les réglages et traductions se trouvent dans `plugins/`. La suite de cette page concerne le ZIP manuel.

[English](docs/en.pdf) · [Français](docs/fr.pdf) · [Deutsch](docs/de.pdf) · [Italiano](docs/it.pdf) · [Español (España)](docs/es.pdf)

[Español (Latinoamérica)](docs/es-mx.pdf) · [Português (Brasil)](docs/pt-br.pdf) · [Polski](docs/pl.pdf) · [Русский](docs/ru.pdf) · [日本語](docs/ja.pdf)

[한국어](docs/ko.pdf) · [简体中文](docs/zh-cn.pdf) · [繁體中文](docs/zh-tw.pdf)

## Getting started

Back up your save. Use an isolated offline Story Mode profile. Close the game before installing, updating or removing files. Disable any earlier combined test modules in the test profile before using these separate builds. Keep a copy of settings and presets.

The target is GTA VI 1.0.2.1 with VISE 0.7.1 and its ViceHook on Windows x64. These are development reference versions. Other builds can change the inventory or UI layout. The game, launcher, VISE and ViceHook are not bundled.

Copy the contents of the release **mods** folder into **mods** beside vodka.exe. Keep UnderCoverCarry.asi, its INI and its language files together. No wheel customization mod is required.

1. After loading, allow about 35 seconds for initialization. Hold **Tab** or **LB/L1** and highlight an owned long gun.
2. Press **Q or E** on QWERTY, **A or E** on AZERTY, or either horizontal direction on the D-pad. Press again before closing to cancel.
3. Release the wheel button. The crossed-out eye marks a hidden gun. Repeat to retrieve it.

### Inventory and clothing limits

- The mod compares the acquired inventory entry and the selected instance’s GUID. A pickup with no matching acquired entry is ineligible. A hidden gun is stowed. Its wheel card is maintained separately from the native carried list.
- The clothing check uses equipped inventory records at concealment time. Changing clothes cannot block retrieval. The default rule rejects unknown, cropped and sleeveless items.
- For added clothes, put the item's eight-digit inventory hash in [Clothing.Addons] in the INI, followed by an allowed garment type and cut. For example, **0x1234ABCD = jacket, regular** illustrates the syntax with a fictional ID. Ask the clothing author for the actual hash. Visual-only replacements without new IDs inherit the original classification.
- Early trunk recall can trigger at another vehicle with an open trunk. Set RappelAnticipeCoffre to 0 to wait until the actual inventory closes. Explicit deposits take priority. Verify the inventory before saving.
- Hidden state is session-local. Retrieve weapons before saving, changing character, reloading or removing the mod. Restart after a profile change if the original player or inventory handle is no longer valid.
- [Quick Mount Wheel](https://github.com/devilflippy/Quick-Mount-Wheel) can use the optional hidden-weapon identifier to show calculated stats. Its workshop rules remain separate.

## Editing and rebuilding

- To reproduce the 6Mods ZIP with the same binaries, run `python tools/package_6mods.py path/to/Under-Cover-Carry-1.0.1.zip` using the original release ZIP, Python 3.10+, ReportLab and the guide fonts. The script checks the original SHA-256 and writes the ZIP and its checksum to `out/`. Edit the translated installation paragraphs in [install.txt](docs/edit/6mods/install.txt).
- [Settings](mods/UnderCoverCarry.ini) are grouped by feature and include English explanations. The second page of each guide explains the switches in that language. Keep the original key names. Restart after edits.
- In [mods](mods), edit the right side of each **English key = translation** line in **UnderCoverCarry.xx.txt**. Keep the spaces around the equals sign and save as UTF-8. Missing entries fall back to English. Keep each line under 398 bytes. Set **Langue = auto** or choose a code such as **fr** or **es-mx**.
- The [editable guides](docs/edit) use one line per field. Rows below the text use **key|default|description**. Run **python tools/manuals.py** with Python 3 and ReportLab to regenerate the PDFs. The script uses Windows fonts. Set GUIDE_FONTS to override the font directory.
- Use an **x64 Native Tools Command Prompt for VS 2022** with C++20 and the Windows SDK. Run **test.cmd** for offline tests, then **build.cmd**. The build writes to **out**. Neither command starts the game.
- To uninstall, close the game and remove only the files supplied by this mod. Leave shared folders and dependencies in place.

## Credits and license

[MIT](LICENSE) · DevilFlippy. Unofficial project for Story Mode. No affiliation with Rockstar Games or Take-Two.

- [VISE](https://github.com/letilav0/VISE) and [ViceHook](https://github.com/0x000NULL/vicehook) for the plugin and script interfaces. See [notices](licenses).
- [Neon Weapon Wheel](https://github.com/lima-ux/neon-weapon-wheel) by lima-ux for wheel layout research.
- [Kerosene](https://github.com/ACDevkit/Kerosene) by ACDevkit and contributors for wardrobe data. The MIT notice is included in [the catalog](src/catalogue_tenues.hpp).
- The cover illustration was created with generative AI. It is not a gameplay screenshot.
