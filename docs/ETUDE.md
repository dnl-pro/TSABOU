# Étude : deux modes de déplacement comparés sur une même tâche chronométrée

Projet VR-35 (équipe TSABOU), ANI-IA-5089. Ce fichier contient d'abord le protocole, écrit et commité **avant la première passation**. L'analyse (4 pages) sera ajoutée après la passation, dans ce même fichier. Rien de ce qui suit « Protocole » ne contient de résultat.

## 1. Protocole (écrit le 13 décembre 2026, avant toute passation)

### 1.1 La question

Pour une personne de la maintenance qui doit visiter cinq postes en panne dans une salle informatique, lequel de deux modes de déplacement est le plus rapide, le plus court en distance parcourue, et le plus confortable ?

Hypothèse écrite avant la mesure, pour pouvoir être contredite : la téléportation sera jugée plus confortable que la marche continue, sans être forcément plus rapide. On ne sait pas encore si c'est vrai ; c'est ce que l'étude doit vérifier.

### 1.2 Les deux modes comparés

- **Mode A : marche continue.** La personne avance au clavier (ZQSD ou WASD), la tête à la souris. Il existe déjà dans le programme.
- **Mode B : téléportation.** La personne désigne un point du sol et s'y rend d'un coup, avec un court fondu. **Il n'existe pas encore dans le programme** ; il doit être écrit et fonctionner avant la première passation. Si le mode B n'est pas prêt, la passation n'a pas lieu.

Les deux modes sont testés dans la même salle, avec la même vitesse maximale pour le mode A, dans le simulateur, sans casque.

### 1.3 La tâche chronométrée (la même pour les deux modes)

La personne reçoit la liste du jour : cinq postes signalés en panne, chacun avec son numéro. Elle les visite dans l'ordre de son choix et valide chacun en touchant son écran. Le chronomètre démarre à la porte et s'arrête à la validation du cinquième poste.

Deux listes de cinq postes sont préparées avant la première passation (liste 1 et liste 2), de difficulté comparable (distances totales proches, à vérifier avec le calcul du trajet le plus court). Une personne fait une liste par mode, pour éviter qu'elle connaisse déjà l'emplacement des postes.

### 1.4 Les personnes

- Au moins **cinq** personnes, cible six pour garder cinq si une personne arrête.
- Des personnes qui n'ont pas écrit le programme et ne l'ont jamais essayé.
- Chacune est prévenue avant de ce qu'elle va faire, sait qu'elle peut arrêter à tout moment sans se justifier, et donne son accord.
- Elles sont désignées P1, P2, ... dans le dépôt. Aucun nom, aucune donnée personnelle n'est écrit.

### 1.5 L'ordre de passage

Pour éviter qu'un mode profite de l'effet d'entraînement, l'ordre est équilibré :

| Personne | Premier essai | Second essai |
|---|---|---|
| P1, P5 | mode A, liste 1 | mode B, liste 2 |
| P2, P6 | mode B, liste 2 | mode A, liste 1 |
| P3 | mode A, liste 2 | mode B, liste 1 |
| P4 | mode B, liste 1 | mode A, liste 2 |

Avant chaque essai, deux minutes d'entraînement libre sur le mode, non chronométrées, sur une autre partie de la salle. Entre les deux essais, au moins cinq minutes de pause.

### 1.6 Ce qui est mesuré, pour chaque essai

1. le **temps** total, en secondes ;
2. la **longueur du trajet** parcouru, en mètres, comparée au trajet le plus court possible (module `src/interaction/Trajet`) : l'excès en pourcentage ;
3. le nombre d'**arrêts** demandés ou décidés par l'observateur ;
4. la **note de confort**, de 1 à 10, demandée **après** l'essai, et jamais pendant ;
5. **le moment précis** le plus désagréable, avec les mots de la personne (par exemple « quand j'ai tourné pour regarder derrière moi en marchant »).

Les résultats bruts sont écrits dans `data/etude/resultats.csv`, une ligne par essai, au fur et à mesure.

### 1.7 Précautions

- L'observateur reste à côté pendant tout l'essai et écarte les obstacles.
- Il arrête l'essai au premier signe (sueur, pâleur, silence, gestes ralentis), sans attendre que la personne le dise.
- Un essai arrêté est noté « arrêté » avec sa durée ; il n'est ni effacé ni refait.
- Les questions sont posées après l'essai.

### 1.8 Comment les résultats seront lus

Avec cinq ou six personnes, on ne fait pas de test statistique et on ne prétend pas à une preuve générale. On rapporte, pour chaque mesure : la valeur de chaque personne, la médiane de chaque mode, et le nombre de personnes pour lesquelles un mode est meilleur que l'autre. L'analyse donne aussi les limites de l'étude : petit nombre de personnes, personnes de l'entourage, simulateur sans casque, une seule salle, une seule vitesse pour le mode A.

## 2. Passation (à remplir après la passation, jalon S5)

Date, machine, version du kit et des réglages, nombre de personnes réellement passées.

## 3. Résultats

Les résultats bruts sont dans `data/etude/resultats.csv`. Les tableaux et les mesures seront ajoutés ici après la passation.

## 4. Analyse et limites

À écrire après la passation (4 pages).
