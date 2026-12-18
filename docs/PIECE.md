# La pièce : la salle informatique

## La salle et la personne servie

- **La salle :** le laboratoire AHN de Polytech Valor, qui sert aux travaux d'arts numériques.
- **La personne servie :** Manuella Akuma, qui joue un rôle dans la maintenance de cette salle.
- **L'usage, en une phrase :** chaque matin, la personne chargée de la maintenance reçoit la liste des postes en panne et les visite dans l'ordre de son choix.

## Le relevé

- **Date du relevé :** 14-12-2026
- **Par :** TSAYO DINEL
- **Instrument :** mètre ruban de 1,5 m, lectures arrondies au multiple de 5 cm le plus proche (précision d'environ 2,5 cm).
- **Méthode :** chaque cote est prise deux fois ; si les deux lectures diffèrent de plus d'un centimètre, on la reprend une troisième fois. Les cotes de la salle sont intérieures, de mur à mur, au niveau du sol.

## Le plan coté

Vu de dessus. Repère : origine au coin du mur gauche et du mur du fond, au sol ; x vers le mur droit, z vers le mur d'entrée.

```
                 mur du fond (tableau)                 
   (0,0) +-----------[  tableau  ]------------------+  
         |                                          |  
         |                                          |  fenêtre 2
   mur   |                                          ||
 gauche  |                                          |  mur droit
         |                                          ||
         |                                          |  fenêtre 1
         | mètre virtuel                            |  
         |   ==                                     |  
         +-----[ porte ]----------------------------+  
                 mur d'entrée                          
```

Chaque cote porte le nom de sa ligne dans `data/piece.txt`. Une valeur changée ici se change aussi là.

| N° | Cote | Nom dans `data/piece.txt` | Valeur (m) |
|---|---|---|---|
| 1 | Longueur intérieure (mur d'entrée, de coin à coin) | `longueur` | 4 |
| 2 | Largeur intérieure (mur gauche, de coin à coin) | `largeur` | 4 |
| 3 | Hauteur sous plafond | `hauteur` | 2.5 |
| 4 | Largeur de la porte | `porte_largeur` | 0.7 |
| 5 | Hauteur de la porte | `porte_hauteur` | 2 |
| 6 | Du coin gauche au bord gauche de la porte | `porte_depuis_coin` | 0.3 |
| 7 | Largeur d'une fenêtre | `fenetre_largeur` | 1.5 |
| 8 | Hauteur d'une fenêtre | `fenetre_hauteur` | 1.3 |
| 9 | Allège (du sol au bas de la fenêtre) | `fenetre_allege` | 0.7 |
| 10 | Du mur d'entrée au bord de la 1re fenêtre | `fenetre1_depuis_coin` | 0.2 |
| 11 | Du mur d'entrée au bord de la 2e fenêtre | `fenetre2_depuis_coin` | sans objet : la salle n'a qu'une seule fenêtre |
| 12 | Largeur du tableau | `tableau_largeur` | 2 |
| 13 | Hauteur du tableau | `tableau_hauteur` | 1 |
| 14 | Du sol au bas du tableau | `tableau_depuis_sol` | 0.7 |
| 15 | Du coin gauche au bord gauche du tableau | `tableau_depuis_coin` | 1 |

Si la salle diffère de ce modèle (une seule fenêtre, la porte sur un autre mur, des piliers), le dire ici : le code de `src/piece/` sera ajusté à la vraie salle, jamais l'inverse.

Pour les jalons suivants, il faudra aussi : les rangées de tables (nombre, longueur, profondeur, hauteur, allée entre deux rangées), les postes et leur numérotation, le passage des câbles au sol.

## Les photos

Prises par l'équipe le 15-12-2026, réduites à moins de 500 Ko chacune (les originaux vont dans la release, pas dans l'historique).

| Photo | Ce qu'elle montre |
|---|---|
| `photos/01-entree.jpg` |  la salle vue depuis la porte |
| `photos/02-fond.jpg` | le mur du fond et le tableau |
| `photos/03-fenetres.jpg` | le mur des fenêtres |
| `photos/04-metre.jpg` | le mètre ruban posé contre une cote |
| `photos/05-porte.jpg` | la porte |
| `photos/06-vue-ensemble.jpg` | vue d'ensemble de la salle |
| `photos/07-vue-du-tableau.jpg` | le tableau vu depuis la salle |
| `photos/08-cote.jpg` | une cote mesurée au mètre ruban |
| `photos/09-deux-cotes.jpg` | deux cotes mesurées |
| `photos/10-poste-gros-plan.jpg` |un poste, en gros plan |
| `photos/11-poste-2.jpg` | un autre poste |

## La vérification dans la scène

- Le mètre virtuel (1,00 m, dix segments de 10 cm) est posé au sol, à 30 cm du mur gauche, près de l'entrée.
- Capture des deux yeux à pose fixe : [À REMPLIR : lien vers la capture].
- Écart constaté entre la scène et les cotes : [À REMPLIR : cote vérifiée, valeur dans la scène, écart ; objectif 2 cm au plus].
