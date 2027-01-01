# Under Cover Carry 1.2.0 · 6Mods

## Français

**Attention au coffre.** Lors d’un essai, un **Kozlov Hind volé** a disparu après son dépôt dans le coffre d’un véhicule. Évite d’y déposer un Hind volé. La version achetée n’a pas été testée au coffre.

Dans la roue, utilise **B** ou **bas de la croix directionnelle**. Une arme ne se cache que si elle tient sous ta tenue. Pour revenir à la liste d’armes courtes, mets `GunLimit = list` dans `[Rules]`. Pour accepter toutes les armes longues, mets `GunLimit = none`.

Récupère les armes dissimulées avant de sauvegarder et de quitter le jeu. Jeu fermé, copie ton UnderCoverCarry.ini hors du dossier de jeu avant la mise à jour. Pour les anciennes versions, cherche-le à côté du .asi. Conserve aussi tes traductions personnalisées.

1. Vérifie que le profil 6Mods pointe vers le bon dossier VISE. Utilise son pont ViceHook.
2. Si 6Mods propose une mise à jour de la même fiche, utilise cette option. Pour un ZIP local, importe Under-Cover-Carry-1.2.0-6Mods.zip depuis Mes mods. Si 6Mods le traite comme un autre mod en conflit, retire seulement l’ancienne entrée après sauvegarde. Garde une seule copie active.
3. Vérifie que les 15 fichiers ciblent les plugins VISE, avec leurs sous-dossiers. UnderCoverCarry.asi reste dans plugins. Conserve le sous-dossier Languages de UnderCoverCarry. Ne remplace aucun chargeur.

Au premier lancement, le mod crée `plugins/UnderCoverCarry/UnderCoverCarry.ini` depuis l’ancien fichier s’il existe encore ou depuis `UnderCoverCarry.default.ini`. Un fichier personnel déjà présent dans le nouveau dossier est prioritaire. S’il vient d’une ancienne version, ses réglages passent aux nouveaux noms anglais et l’ancien fichier reste à côté, sous le nom `UnderCoverCarry.before-1.2.0.ini`. Modifie le fichier personnel, le modèle est remplacé lors des mises à jour. Si nécessaire, restaure tes fichiers personnels dans `plugins/UnderCoverCarry/` avec le jeu fermé. Le mod ne supprime aucun ancien fichier.

Avec Kerosene, installe aussi Under-Cover-Carry-1.2.0-6Mods-Kerosene.zip. Ce petit fichier va dans `mods`, à côté de Kerosene.asi, et affiche les réglages du mod dans le menu Addons de Kerosene.

Pour les commandes, consulte docs/fr.pdf dans le ZIP.

## English

During testing, a **stolen Kozlov Hind** disappeared after it was placed in a vehicle trunk. Avoid storing a stolen Hind in the trunk. The purchased version was not tested in the trunk.

Use **B** or **D-pad down** in the wheel. A gun can be hidden only if it fits under your outfit. To go back to the list of short guns, set `GunLimit = list` under `[Rules]`. To allow any long gun, set `GunLimit = none`.

Retrieve concealed weapons before saving and exiting. Close the game and back up UnderCoverCarry.ini outside the game folder before updating. In older versions it sits next to the .asi. Keep your custom translations too.

1. Check that the selected 6Mods profile targets the right VISE folder. Use the included VISE ViceHook bridge.
2. If 6Mods offers an update for the same listing, use it. For a local ZIP, import Under-Cover-Carry-1.2.0-6Mods.zip under My Mods. If 6Mods treats it as a different, conflicting mod, back up your files before removing only the old entry. Keep one active copy.
3. Verify that all 15 files target VISE plugins with subfolders intact. Keep UnderCoverCarry.asi in plugins and the Languages folder under UnderCoverCarry. Do not replace the loader.

On first launch the mod creates `plugins/UnderCoverCarry/UnderCoverCarry.ini` from a remaining legacy INI or from `UnderCoverCarry.default.ini`. An existing personal INI in the new location always wins. If it comes from an older version, its settings move to the new English names and the old file stays beside it as `UnderCoverCarry.before-1.2.0.ini`. Edit the personal file. Updates replace the template. If needed, restore your personal files to `plugins/UnderCoverCarry/` while the game is closed. The mod never deletes legacy files.

With Kerosene, also install Under-Cover-Carry-1.2.0-6Mods-Kerosene.zip. This small file goes to `mods`, next to Kerosene.asi, and shows the settings of the mod in the Addons menu of Kerosene.

See docs/en.pdf inside the ZIP for controls.
