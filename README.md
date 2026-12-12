# TSABOU : la salle informatique et les postes en panne (VR-35)

La salle informatique rebâtie en réalité virtuelle, à l'échelle 1, aux cotes mesurées par l'équipe.
Elle sert à la personne chargée de la maintenance : chaque matin, elle reçoit la liste des postes en panne, les rejoint dans l'ordre de son choix et valide chacun en touchant son écran.
Projet ANI-IA-5089 (RIHEN Academy), décembre 2026, sur NKXR et le simulateur, sans casque.

## Construire

Windows x86_64. Il faut NKCode (qui fournit Jenga 2.12 ou plus et le compilateur) et le kit R3D 1.1.0, qui contient NKXR, NKRenderer, NKRHI et NKAudio. Le kit reste sur la machine de chacun : il n'est pas dans le dépôt (`Kits/` est ignoré par Git).

1. Télécharger le kit R3D 1.1.0, le décompresser, et poser le dossier `R3D` dans `Kits/` à la racine de ce dépôt. On doit avoir `Kits/R3D/R3D.jenga`.
2. À la racine de ce dépôt, avec le Jenga de NKCode :

```
jenga build --config Release
```

Jenga doit écrire `[kit R3D 1.1.0] charge depuis ...` au chargement. Si `jenga` répond une version inférieure à 2.12, c'est un autre Jenga qui passe en premier dans le PATH : appeler celui de NKCode par son chemin (`...\NKCode\tools\jenga.cmd`, depuis PowerShell : `cmd /c "<chemin>\jenga.cmd build --config Release"`).

Problème connu avec le kit 1.1.0 : l'étape finale de la construction peut échouer sur `xcopy ... Kits/R3D/Externes/dxc`. L'exécutable est quand même construit ; copier alors à la main à côté de l'exe :

```
Copy-Item Kits\R3D\Externes\dxc\* Build\Bin\Release-Windows\SalleInfo -Recurse -Force
Copy-Item Kits\R3D\Resources Build\Bin\Release-Windows\SalleInfo\Resources -Recurse -Force
```

## Lancer

Toujours depuis la racine du dépôt (les données sont lues dans `data/`) :

```
.\Build\Bin\Release-Windows\SalleInfo\SalleInfo.exe
```

Souris : la tête. ZQSD ou WASD : marcher. Échap : quitter.

- `data/piece.txt` : les cotes de la salle, mesurées au mètre ruban (le plan est dans `docs/PIECE.md`).
- `data/reglages.txt` : l'écart interpupillaire, la hauteur des yeux, l'échelle de rendu, la durée de la mesure.
- Le temps d'image est mesuré au démarrage et écrit dans `mesures/temps_image.txt` (voir `MESURES.md`).
- Capture reproductible des deux yeux : `SALLE_POSE_FIXE=1`, `SALLE_CAPTURE=<trame>` (images dans `mesures/`).

## Versions

| Outil | Version |
|---|---|
| Kit R3D (NKXR, NKRenderer, NKRHI, NKAudio) | 1.1.0 |
| Jenga (fourni par NKCode) | 2.12.1 |

## Vidéo

Le lien sera ajouté avec la release v1.0.

## Documents

[EQUIPE.md](EQUIPE.md) · [DECISIONS.md](DECISIONS.md) · [MESURES.md](MESURES.md) · [CREDITS.md](CREDITS.md) · [docs/PIECE.md](docs/PIECE.md)
