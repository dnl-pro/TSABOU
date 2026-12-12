# Décisions

Une décision par semaine au moins : le problème, deux options, le choix, la raison.

## S1 : où vivent les cotes de la salle

**Problème.** La salle doit reproduire les cotes mesurées à 2 cm près, et une cote peut être corrigée après une nouvelle mesure.

**Option A.** Écrire les cotes comme constantes dans le code de la scène.
**Option B.** Les lire dans un fichier de données, `data/piece.txt`, une cote par ligne.

**Choix : B.** Corriger une mesure, c'est changer une ligne, sans recompiler ; le fichier se relit à côté du plan de `docs/PIECE.md`, cote par cote ; et le programme refuse de construire la salle tant qu'une cote manque, ce qui empêche de garder par erreur une valeur provisoire.

## S1 : comment rendre les deux yeux

**Problème.** Chaque oeil a sa pose et sa projection, et les deux images doivent être rendues à chaque trame.

**Option A.** Un seul renderer, dont on change la cible et la caméra entre l'oeil gauche et l'oeil droit.
**Option B.** Un renderer 3D par oeil, chacun avec sa cible hors écran, et un compositeur 2D qui pose les deux images côte à côte.

**Choix : B.** Changer la cible d'un renderer reconstruit son graphe de rendu : le faire deux fois par trame coûterait plus que le rendu lui-même. Avec un renderer par oeil, chaque oeil garde aussi ses propres tampons d'une trame à l'autre. Le prix est la mémoire d'un second renderer ; il sera mesuré au jalon 4, avec le coût de la stéréo.

## S1 : le repère de la salle

**Problème.** Les cotes se prennent depuis des coins, et la scène doit les retrouver sans ambiguïté.

**Option A.** Origine au centre de la salle.
**Option B.** Origine à un coin réel : le coin du mur gauche et du mur du fond, au sol, vu par quelqu'un qui entre.

**Choix : B.** Chaque cote mesurée depuis un coin s'écrit telle quelle dans la scène, sans soustraction ; et l'axe -z est le regard de quelqu'un qui entre, ce qui est aussi le regard par défaut de NKXR.

## Décision : construire le programme sur la machine de Dinel (7 décembre 2026)

**Le problème.** Le dépôt se construit avec Nkentseu (NKXR, NKRenderer, NKRHI) au commit `a2d0e46` et Jenga 2.11.0 (voir le README). Sur la machine de Dinel, Nkentseu n'est pas à `C:/tools/Nkentseu`, le kit local `R3D-22oct` ne contient pas NKXR, et Jenga est en version 2.8.9. Le programme ne peut donc pas être construit, et le temps d'image de Dinel, que le jalon exige de chaque membre sur sa propre machine, ne peut pas être mesuré.

**Option 1.** Cloner Nkentseu avec ses sous-modules au commit `a2d0e46`, mettre Jenga à jour en 2.11.0, construire NKRenderer et NKXR, puis le dépôt, comme le dit le README.

**Option 2.** Écrire pour la machine de Dinel un petit simulateur à deux caméras avec NKRenderer seul (le kit local), et mesurer avec lui.

**Le choix.** L'option 1.

**La raison.** La mesure doit porter sur le programme que l'équipe livre, avec ses réglages : sinon les chiffres de Fredy et de Dinel ne se comparent pas, et `MESURES.md` perd son sens. L'option 2 mesurerait un autre programme. Le coût (téléchargement et construction longs) est accepté.

**Conséquence.** Tant que la construction n'est pas faite, la ligne de Dinel reste vide dans `MESURES.md` : elle sera remplie avec la vraie mesure, jamais avec une valeur estimée. Les cotes de la salle, que Dinel doit relever au mètre ruban, restent à faire sur place.
## Decision : construire avec le kit R3D 1.1.0 et NKCode (Jenga 2.12.1)

**Probleme.** Le formateur a publie le kit R3D 1.1.0, qui contient NKXR, NKRenderer, NKRHI et NKAudio et corrige la fenetre noire. La decision precedente (cloner Nkentseu au commit a2d0e46 dans C:/tools/Nkentseu, Jenga 2.11.0) n'est plus necessaire, et ce clone n'existe pas sur la machine de Dinel.

**Option 1.** Garder TSABOU.jenga tel quel, qui compile les sources de Nkentseu.
**Option 2.** Passer sur le kit R3D 1.1.0 : loadkit("R3D") et user3d() dans TSABOU.jenga, kit pose dans Kits/R3D, hors du depot.

**Le choix.** L'option 2.

**La raison.** Un seul kit suffit pour NKXR et le renderer, et c'est la version que le formateur corrige et soutient. Sur la machine de Dinel, jenga build compile Piece.cpp et main.cpp sans modification et produit SalleInfo.exe (Jenga 2.12.1, kit R3D 1.1.0).

**Ce qui reste.** L'etape finale de jenga build echoue sur une copie xcopy du dossier dxc du kit : la copie se fait a la main (a signaler au formateur). L'avertissement ambientIntensity de main.cpp (ligne 253) est a corriger par Fredy. Les cotes de la salle restent a mesurer sur place, et le temps d'image n'est pas encore mesure.