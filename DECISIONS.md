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
## S3 : comment écrire le panneau dans l'espace

**Problème.** Le panneau de la liste du jour doit être lisible dans la salle, accroché au mur, et pas collé à l'écran comme une interface de jeu de bureau.

**Option A.** Dessiner le texte dans une texture hors écran, puis poser cette texture sur un rectangle 3D.
**Option B.** Poser le support du panneau en 3D, et écrire le texte par le compositeur, à l'endroit où chaque ligne se projette dans chaque oeil (avec la pose et le champ de vision de cet oeil, décalage de déplacement compris), à une taille qui suit la distance.

**Choix : B.** Une texture de texte par panneau demande une cible hors écran de plus et un renderer 2D de plus, pour un texte qui change une fois par jour. La projection tient en une vingtaine de lignes, le texte reste net à toute distance (il est tracé à la résolution de l'oeil, comme une couche quad), et il reste ancré au panneau quand la tête bouge. Limite assumée : le texte ne passe pas derrière un objet qui masquerait le panneau ; dans une salle sans obstacle entre l'entrée et le mur du fond, cela n'arrive pas.

## S3 : quel son placer

**Problème.** La pièce doit avoir un son placé, et nous n'avons pas encore enregistré la vraie salle.

**Option A.** Attendre l'enregistrement du ronronnement réel des postes (extension prévue).
**Option B.** Synthétiser un ronronnement grave (110 Hz) avec NKAudio, et le placer en 3D au pied du panneau.

**Choix : B, puis A.** Le son synthétisé permet de vérifier dès cette semaine toute la chaîne (source placée, oreille mise à jour avec la tête et le déplacement, atténuation avec la distance). Le jour où l'enregistrement existe, il remplace l'échantillon sans rien changer d'autre. Sans périphérique audio, le programme continue sans son et le journalise.

## S4 : comment un poste change d'écran

**Problème.** Un poste en panne a l'écran noir ; une fois validé par la personne servie, il doit montrer qu'il est réparé. Il faut décider ce qui change à l'image, et d'où viennent les postes.

**Option A.** Remplacer l'écran par un autre objet (un deuxième pavé, une image d'écran allumé) quand le poste est réparé.
**Option B.** Garder le même pavé plat pour l'écran et ne changer que sa teinte : noir avec un témoin rouge en panne, vert clair une fois réparé.

**Choix : B.** Deux états suffisent à ce que la personne doit voir (un écran éteint à visiter, un écran allumé une fois fait) ; un seul pavé par poste garde le nombre d'objets à dessiner égal au nombre de postes, ce qui compte pour le temps d'image mesuré au jalon 4. Une vraie image d'écran allumé pourra remplacer la teinte plus tard, sans changer l'état ni le fichier de postes.

**D'où viennent les postes.** De `data/postes.txt`, une ligne par poste : le numéro écrit sur le poste, et la position du centre de son écran, relevées au mètre ruban. Le programme refuse un fichier sans poste, comme il refuse un `data/piece.txt` auquel il manque une cote : le fichier est vide tant que le relevé n'est pas fait, et aucune position n'est inventée.

**Conséquence.** `src/interaction/Poste` est écrit mais pas encore branché dans `src/main.cpp` : il le sera quand les postes seront relevés.
