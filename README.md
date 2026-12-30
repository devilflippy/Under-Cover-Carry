# Under Cover Carry

![Under Cover Carry — nightclub cover art](images/under-cover-carry.png)

Conceal an owned long gun from the weapon wheel and retrieve it from the same slot. By default, only one gun can be hidden and the character needs suitable outerwear.

Dissimule une arme longue qui t’appartient directement depuis la roue. Par défaut, tu peux en cacher une à la fois, avec une veste, un manteau ou un sweat à capuche compatible.

[Known issues and planned features](#known-issues-and-planned-features) · [Défauts connus et nouveautés prévues](#défauts-connus-et-nouveautés-prévues)

**GTA VI · Story Mode · PC · 1.0.2**

**[Download / Télécharger · Under-Cover-Carry-1.0.2-6Mods.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.2/Under-Cover-Carry-1.0.2-6Mods.zip)** · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.2/Under-Cover-Carry-1.0.2-6Mods.sha256)

**6Mods + VISE** — Choose the matching Under-Cover-Carry-1.0.2-6Mods.zip in **My Mods → Install an archive from this PC**. Confirm that all **15 files** target **VISE plugins**. The 13 guides, README and license notices stay in `docs/` inside the ZIP. Use VISE's included ViceHook bridge. Keep one installation only. Retrieve concealed guns and back up your INI before removing a previous copy.

**6Mods + VISE** — Dans **Mes mods → Installer une archive du PC**, sélectionne Under-Cover-Carry-1.0.2-6Mods.zip. Vérifie que les **15 fichiers** vont dans **Plugins VISE**. Les 13 guides, le README et les licences restent dans `docs/` dans le ZIP. Utilise le pont ViceHook fourni par VISE. Garde une seule installation. Récupère les armes dissimulées et sauvegarde tes réglages avant de retirer une ancienne copie.

[6Mods package guide / Guide du paquet 6Mods](docs/edit/6mods/README.md)

**Why keep the .txt files?** The mod loads menu translations from `UnderCoverCarry/Languages/UnderCoverCarry.<language>.txt`. Only `plugins/` goes into the game.

**Pourquoi garder les .txt ?** Le mod lit les traductions des menus dans `UnderCoverCarry/Languages/UnderCoverCarry.<langue>.txt`. Seul le contenu de `plugins/` doit être installé.

### 1.0.2 · DualSense & installation

**EN** · This release adds PS5 DualSense support and fixes dropped L1 input when Windows batches USB reports. It also improves game detection with standalone ViceHook and the VISE bridge. The tested binaries retain the build ID `1.0.2-rc4` in diagnostic logs.

**FR** · Cette version ajoute la prise en charge de la DualSense PS5 et corrige les interruptions de L1 quand Windows regroupe plusieurs rapports USB. La détection du jeu a aussi été améliorée avec ViceHook autonome et le pont VISE. Les modules validés conservent l’identifiant `1.0.2-rc4` dans les journaux.

**FR** · Récupère les armes dissimulées avant de sauvegarder et de quitter le jeu. Sauvegarde ton UnderCoverCarry.ini avant l’installation. Garde le dossier `UnderCoverCarry/` à côté de `UnderCoverCarry.asi`. Le premier lancement crée `UnderCoverCarry/UnderCoverCarry.ini` depuis ton ancien fichier s’il est encore présent ou depuis le modèle `UnderCoverCarry.default.ini`. Les réglages personnels existants sont conservés. Les traductions sont dans `UnderCoverCarry/Languages/`. Cette version garde la lecture directe de la DualSense, le correctif des doubles rapports USB et le support Xbox via ViceHook.

**EN** · Retrieve concealed weapons before saving and exiting. Back up UnderCoverCarry.ini before installing. Keep `UnderCoverCarry/` next to `UnderCoverCarry.asi`. On first launch the mod creates `UnderCoverCarry/UnderCoverCarry.ini` from a remaining legacy file or the `UnderCoverCarry.default.ini` template. Existing personal settings take priority. Translations are in `UnderCoverCarry/Languages/`. This version retains direct DualSense support, the USB batch fix and Xbox via ViceHook.

### 1.0.1 · VISE HUD fix / Correctif d’affichage VISE

VISE could hide the concealment prompts and crossed-eye indicator. The plugin now identifies itself to VISE so it can draw the overlay. The defaults remain one concealed long gun and suitable outerwear. A change of outfit does not prevent retrieval.

Les commandes de dissimulation et l’œil barré pouvaient disparaître sous VISE. VISE reconnaît désormais le module et peut afficher ces indicateurs. Par défaut, une seule arme longue peut être cachée et un vêtement adapté reste obligatoire. Tu peux toujours la récupérer après avoir changé de tenue.

### Manual installation / Installation manuelle

[Download / Télécharger · Under-Cover-Carry-1.0.2.zip](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.2/Under-Cover-Carry-1.0.2.zip) · [SHA-256](https://github.com/devilflippy/Under-Cover-Carry/releases/download/v1.0.2/SHA256SUMS.txt)

Use the mod ZIP in Releases. GitHub source archives do not include playable modules.

Télécharge le ZIP du mod dans Releases. Les archives de code source ne contiennent aucun module compilé.

## Known issues and planned features

Please check these lists before opening an [issue](https://github.com/devilflippy/Under-Cover-Carry/issues): everything here is already known or planned.

### Known issues

- None at the moment.

### Planned features

No release date yet.

- **Short weapons only** *(in testing)*: an option that limits concealment to compact weapons, such as submachine guns and sawed-off shotguns.
- **Realistic fit** *(planned)*: a weapon can be concealed only if it would really fit under what you are wearing. Its size, its attachments and the cut of the garment will all count, so a weapon may fit under a long coat but stick out of a short jacket. You will be able to turn this off.

### Bugs and ideas

**Found a bug or have an idea?** Open an [issue](https://github.com/devilflippy/Under-Cover-Carry/issues/new) on GitHub and include:
- your mod version and PC port (for example Vodka or Vodka Continued) with its version
- what you did, what happened and what you expected, with a video or screenshot if you can
- keyboard and mouse, or controller model and USB or Bluetooth
- your other gameplay or control mods
- for display or mouse problems, your resolution and Windows display scale
- `vise.log`, and `QuickMountWheel.log` if you use Quick Mount Wheel, from the same session. Remove any personal paths first.

For an idea, just describe what you would like and why.

## Défauts connus et nouveautés prévues

Vérifie ces listes avant d’ouvrir un [ticket (issue)](https://github.com/devilflippy/Under-Cover-Carry/issues) : tout ce qui est ici est déjà connu ou prévu.

### Défauts connus

- Aucun pour le moment.

### Nouveautés prévues

Pas encore de date de sortie.

- **Armes courtes seulement** *(en test)* : une option qui limite la dissimulation aux armes compactes, comme les pistolets-mitrailleurs et les fusils à canon scié.
- **Taille réaliste** *(prévu)* : une arme ne pourra être cachée que si elle tient vraiment sous ce que tu portes. Sa taille, ses accessoires et la coupe du vêtement compteront : une arme peut tenir sous un long manteau et dépasser d’une veste courte. Tu pourras désactiver cette règle.

### Bugs et idées

**Un bug ou une idée ?** Ouvre un [ticket (issue)](https://github.com/devilflippy/Under-Cover-Carry/issues/new) sur GitHub et indique :
- la version du mod, ton portage PC (par exemple Vodka ou Vodka Continued) et sa version
- ce que tu as fait, ce qui s’est passé et ce que tu attendais, avec une vidéo ou une capture si possible
- clavier et souris, ou modèle de manette et USB ou Bluetooth
- tes autres mods de jeu ou de commandes
- pour un problème d’affichage ou de souris, ta résolution et la mise à l’échelle de Windows
- `vise.log`, et `QuickMountWheel.log` si tu utilises Quick Mount Wheel, de la même partie. Retire d’abord les chemins personnels.

Pour une idée, décris simplement ce que tu aimerais et pourquoi.

## Manuals for the manual ZIP / Guides de la version manuelle

For 6Mods, use the guides in the 6Mods ZIP. Its settings and translations live in `plugins/`. The rest of this page describes the manual ZIP.

Pour 6Mods, utilise les guides de son ZIP. Les réglages et traductions se trouvent dans `plugins/`. La suite de cette page concerne le ZIP manuel.

[English](docs/en.pdf) · [Français](docs/fr.pdf) · [Deutsch](docs/de.pdf) · [Italiano](docs/it.pdf) · [Español (España)](docs/es.pdf)

[Español (Latinoamérica)](docs/es-mx.pdf) · [Português (Brasil)](docs/pt-br.pdf) · [Polski](docs/pl.pdf) · [Русский](docs/ru.pdf) · [日本語](docs/ja.pdf)

[한국어](docs/ko.pdf) · [简体中文](docs/zh-cn.pdf) · [繁體中文](docs/zh-tw.pdf)

## Getting started

Back up your save. Use an isolated offline Story Mode profile. Close the game before installing, updating or removing files. Disable any earlier combined test modules in the test profile before using these separate builds. Keep a copy of settings and presets.

The target is GTA VI 1.0.2.1 with VISE 0.7.1 and its ViceHook on Windows x64. These are development reference versions. Other builds can change the inventory or UI layout. The game, launcher, VISE and ViceHook are not bundled.

Copy the contents of the release **mods** folder into **mods** beside vodka.exe. Keep UnderCoverCarry.asi and the entire UnderCoverCarry directory together. No wheel customization mod is required.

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

- To reproduce the 6Mods ZIP with the same binaries, run `python tools/package_6mods.py path/to/Under-Cover-Carry-1.0.2.zip` using the verified manual release ZIP, Python 3.10+, ReportLab and the guide fonts. The script checks the original SHA-256 and writes the ZIP and its checksum to `out/`. Edit the translated installation paragraphs in [install.txt](docs/edit/6mods/install.txt).
- [Settings template](mods/UnderCoverCarry/UnderCoverCarry.default.ini) groups options by feature and includes English explanations. The second page of each guide explains the switches in that language. Keep the original key names. Restart after edits.
- In [Languages](mods/UnderCoverCarry/Languages), edit the right side of each **English key = translation** line in **UnderCoverCarry.xx.txt**. Keep the spaces around the equals sign and save as UTF-8. Missing entries fall back to English. Keep each line under 398 bytes. Set **Langue = auto** or choose a code such as **fr** or **es-mx**.
- The [editable guides](docs/edit) use one line per field. Rows below the text use **key|default|description**. Run **python tools/manuals.py** with Python 3 and ReportLab to regenerate the PDFs. The script uses Windows fonts. Set GUIDE_FONTS to override the font directory.
- Use an **x64 Native Tools Command Prompt for VS 2022** with C++20 and the Windows SDK. Run **test.cmd** for offline tests, then **build.cmd**. The build writes to **out**. Neither command starts the game.
- To uninstall, close the game and remove only the files supplied by this mod. Leave shared folders and dependencies in place.

## Credits and license

[MIT](LICENSE) · DevilFlippy. Unofficial project for Story Mode. No affiliation with Rockstar Games or Take-Two.

- [VISE](https://github.com/letilav0/VISE) and [ViceHook](https://github.com/0x000NULL/vicehook) for the plugin and script interfaces. See [notices](licenses).
- [Neon Weapon Wheel](https://github.com/lima-ux/neon-weapon-wheel) by lima-ux for wheel layout research.
- [Kerosene](https://github.com/ACDevkit/Kerosene) by ACDevkit and contributors for wardrobe data. The MIT notice is included in [the catalog](src/catalogue_tenues.hpp).
- The cover illustration was created with generative AI. It is not a gameplay screenshot.
