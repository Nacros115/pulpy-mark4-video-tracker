# PULPY tracker vidéo Mark4 - fichiers de fabrication

**Prototype non testé.** Les trous du Mark4, le servo, l'alésage du stator et l'IRcamera ont des cotes supposées : mesure-les avant d'imprimer. Fais vérifier le montage par une personne compétente avant tout vol.

- Les **STL** sont en mm et déjà posés sur la bonne face : ne les tourne pas. Les bras et la tête sont calculés avec ce sens de couches.
- Les **STEP** servent à modifier ou à usiner. Ils gardent le repère d'origine, sans rotation.
- `commun/assemblage_complet.step` montre les deux versions côte à côte, avec les berceaux de rechange.
- Ne fabrique qu'une version : `servo` **ou** `moteur`, plus les pièces de `commun`.

## Impression

Buse 0,4 mm. Couche de 0,2 mm conseillée, sauf indication. Quantités pour **un** tracker.

### Version servo

| Fichier | Qté | Matière | Parois | Remplissage | Couche | Supports |
|---|---|---|---|---|---|---|
| servo/base_servo.stl | 1 | PETG | 4 | 40 % | 0,2 mm | non |
| servo/tete_servo.stl | 1 | PETG | 4 | 50 % | 0,2 mm | non |
| servo/capot_pignons.stl | 1 | PETG | 3 | 30 % | 0,2 mm | non |
| servo/volet.stl | 1 | PETG | 4 | 100 % | 0,2 mm | non |
| servo/pignon_servo.stl | 1 | PETG | 4 | 100 % | 0,12 mm | non |
| servo/pignon_tete.stl | 1 | PETG | 4 | 100 % | 0,12 mm | non |

**Engrenages à chevrons**, même denture que la pince v2 du bras PULPY : module 0,8, pression 25°, hélice 25°, pointe à mi-largeur, 0,3 mm d'amincissement par dent.

- Imprime les deux pignons avec la même buse et les mêmes réglages, avec la compensation de pied d'éléphant : une première couche trop large bloque les dents.
- Ils s'engrènent à la main d'abord, puis se glissent ensemble dans le bras. L'un après l'autre, c'est impossible.
- Mets les deux points face à face, servo à 1500 µs et antenne à l'opposé de la base.
- Jeu prévu à la tête : environ 3° au total. Un peu de graisse sur les dents.

### Version moteur

| Fichier | Qté | Matière | Parois | Remplissage | Couche | Supports |
|---|---|---|---|---|---|---|
| moteur/base_moteur.stl | 1 | PETG | 4 | 40 % | 0,2 mm | non |
| moteur/bras_moteur.stl | 1 | PETG | 4 | 50 % | 0,2 mm | non |
| moteur/capot_codeur.stl | 1 | PETG | 3 | 100 % | 0,2 mm | non |
| moteur/embase_stator.stl | 2 | PETG | 5 | 100 % | 0,12 mm | non |
| moteur/cloche_rotor.stl | 2 | PETG | 5 | 100 % | 0,12 mm | non |

À faire usiner, jamais à imprimer :

| Fichier | Qté | Matière |
|---|---|---|
| moteur/bague_rotor_acier.step | 2 | acier doux 1018 ou équivalent, tourné (il referme le flux magnétique) |
| moteur/axe_inox.step | 2 | inox 304, tourné puis fileté |

### Pièces communes

| Fichier | Qté | Matière | Parois | Remplissage | Couche | Supports |
|---|---|---|---|---|---|---|
| commun/socle.stl | 1 | PETG | 4 | 40 % | 0,2 mm | non |
| commun/semelle_tpu.stl | 1 | TPU 95A | 3 | 100 % | 0,2 mm | non |
| commun/platine.stl | 1 | PETG | 4 | 100 % | 0,2 mm | non |
| commun/pied.stl | 4 | PETG | 4 | 30 % | 0,2 mm | non |
| commun/berceau_patch.stl | 1 | PETG | 3 | 40 % | 0,2 mm | non |
| commun/entretoise_antenne.stl | 1 | PETG | 2 | 100 % | 0,1 mm | non |
| commun/berceau_o4_pro.stl | option | PETG | 4 | 60 % | 0,2 mm | non |
| commun/berceau_ircamera.stl | option | PETG | 4 | 60 % | 0,2 mm | non |
| commun/berceau_camera_analogique.stl | option | PETG | 4 | 60 % | 0,2 mm | non |

Un seul berceau à la fois. Une caméra montée sur la tête regarde vers le pilote, pas vers l'avant.

## Antenne 5,8 GHz

Deux circuits FR4 de 0,8 mm séparés par 2 mm d'air, dans `berceau_patch`.

- Plan de masse 27 x 27 mm au fond, `entretoise_antenne`, puis circuit avant 23,5 x 23,5 mm, patch côté air. Les deux `antenne_*.step` ne donnent que la forme : le dessin du cuivre est dans les fichiers de l'antenne.
- La lame d'air règle l'accord : mesure l'entretoise, 2,0 mm +/- 0,1 entre les deux circuits.
- Coins coupés du patch en bas à gauche et en haut à droite, vu de face, alimentation à gauche.
- Languette de cuivre de 2 mm de large, du patch au dos du plan de masse. Le coaxial se soude au dos, dans 1,5 mm.
- Pas de métal ni de carbone devant l'antenne. Peinture et filament noir au carbone à éviter sur `berceau_patch` et `entretoise_antenne`.

## Câbles cachés

Les fils entrent par le fond du socle, sous la semelle, puis passent dans la base, le plateau, le bras et la platine.

- La carte de commande (17 x 24,5 mm, 8 mm d'épaisseur totale) se loge dans `socle`. Sa prise USB-C affleure sur un côté.
- Coaxial de 0,8 à 1,1 mm, fils de 0,8 mm au plus : les tunnels font 2,2 à 2,6 mm de haut. Une fiche de servo n'y passe pas, il faut couper et ressouder.
- Le fil de retenue suit le même chemin et se noue dans la platine.
- Version moteur : les deux drivers ne tiennent pas dans le socle, à loger dans le châssis.

## Sous-traitance

- **Impression en PA12 (SLS ou MJF)** : convient à toutes les pièces en PETG, sauf `cloche_rotor` et `embase_stator`, non prévues dans ce procédé. Les priorités sont `tete_servo`, `bras_moteur` et `pied`, les plus chargées : le PA12 dépend moins du sens des couches. Les essais de résistance ont été calculés en PETG, pas en PA12.
- **CNC aluminium 6061-T6** : possible pour `bras_moteur`, `embase_stator` et `cloche_rotor`. Fais confirmer par l'atelier les angles intérieurs, les filetages M2 et les parois fines. L'accessibilité des outils n'a pas été contrôlée.
- **Tournage** : `bague_rotor_acier` et `axe_inox`. Un STEP ne porte ni tolérance ni filetage : joins un plan coté.
- **À garder chez toi** : la semelle TPU et les berceaux, rapides à imprimer et à ajuster.
