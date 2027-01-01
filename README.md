# PULPY tracker vidéo pour Mark4 7"

Tracker d'antenne vidéo 5,8 GHz embarqué sous un drone FPV Mark4 7". Il lit Betaflight en MSP et garde une antenne directive pointée vers le point d'armement.

![Versions servo et moteur](images/tracker.png)

> **Pré-test : rien n'a encore volé ni été fabriqué.** Les cotes du Mark4, du servo, du stator et de la caméra thermique sont supposées : mesure-les avant d'imprimer. Règle tout sans hélices, et fais relire le montage avant le premier vol.

## Contenu

| Dossier | Contenu |
|---|---|
| `mecanique/` | STL et STEP : `servo`, `moteur`, `commun`, avec matières et réglages d'impression |
| `electronique/` | Carte 17 × 24,5 mm, 2S à 6S : projet KiCad, schéma PDF, Gerbers, BOM et CPL |
| `antenne/` | Antenne patch LHCP : cartes, Gerbers, scripts et courbes de simulation |
| `firmware/` | Code Arduino de la version servo et test du calcul de visée |
| `docs/` | Montage de l'antenne, commande chez JLC, outils logiciels |

La version à moteurs brushless maison n'a ni firmware ni carte encodeur pour l'instant. Commence par la version servo.

## Carte électronique

![Carte, deux faces](images/carte_deux_faces.png)

2 couches, composants sur les deux faces, 1,2 mm d'épaisseur. LMR51420 (36 V max, 5 V 2 A), ESP32-C3-MINI-1U, USB-C.

| Pastille | Branchement |
|---|---|
| BAT+ / BAT- | Batterie 2S à 6S |
| RX / TX / GND (gauche) | RX / TX / GND d'un UART du FC : le croisement est déjà fait sur la carte |
| 5V, 5V | + des deux servos |
| PAN, TILT | Signaux des servos |
| GND, GND (droite) | - des deux servos |
| BOOT + GND | À relier à la mise sous tension si la carte ne se flashe plus |

Limites connues :
- L'écrêteur SMF26A limite les pointes vers 42 V, au-dessus des 36 V du régulateur. Garde un condensateur de 470 à 1000 µF, 35 V ou plus, sur l'ESC.
- Ne branche pas la batterie à l'envers : seul le fusible protège la carte.
- Pour les premiers essais, utilise une alimentation de labo réglée à 12 V et 0,3 A, et vérifie le 5 V et le 3,3 V avant de brancher les servos et le FC.

## Antenne

![Simulation](images/antenne_simulation.png)

Patch LHCP à coins tronqués, 27 × 27 mm, environ 2,5 g. Valeurs simulées de 5,725 à 5,850 GHz : gain réalisé 7,5 à 7,7 dBic, S11 de -11 à -12 dB, rapport axial sous 4 dB, ouverture d'environ 65°. Elle ne couvre pas la bande 5,170-5,250 GHz.

## Licence

Usage non commercial uniquement. Matériel, antenne et documents : CC BY-NC-SA 4.0 (`LICENSE`). Code : PolyForm Noncommercial 1.0.0 (`LICENSE-CODE.md`). **Toute vente demande l'accord écrit de Nayel KHOUATRA.** L'empreinte de l'ESP32-C3-MINI-1U vient d'Espressif, sous sa propre licence.

Copyright (c) 2027 Nayel KHOUATRA - PULPY
