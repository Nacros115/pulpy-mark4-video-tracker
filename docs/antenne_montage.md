# Monter l'antenne

## Cotes

| Élément | Cote |
|---|---|
| Carte masse | 27 × 27 × 0,8 mm, FR4, cuivre des deux côtés |
| Lame d'air | 2,0 mm |
| Carte patch | 23,5 × 23,5 × 0,8 mm, FR4, cuivre côté air |
| Cuivre du patch | carré de 20,5 mm, deux coins opposés coupés à 3,4 mm |
| Alimentation | à 4,8 mm du centre, ruban de cuivre de 2 mm de large |
| Câble | coaxial 50 ohms de 0,81 mm, fiche I-PEX |

## Avec les cartes JLCPCB

1. Commande `antenne_patch_gerbers.zip` et `antenne_masse_gerbers.zip` en FR4 0,8 mm.
2. Plie un ruban de cuivre de 2 × 0,2 à 0,3 mm en L et soude-le à plat sur la pastille du patch.
3. Pose l'entretoise imprimée de 2,0 mm, puis passe le ruban dans la fente de la carte masse. Les deux repères « ALIM » sont du même côté.
4. Au dos, soude le ruban dans la fente, l'âme du coaxial sur la même pastille, et la tresse sur la pastille « TRESSE ». Coupe au ras.
5. Contrôle à l'ohmmètre : âme et tresse isolées. Colle les bords des cartes, sans colle entre le cuivre et la masse.

## Entièrement à la main

Mêmes cotes avec du FR4 cuivré de 0,8 mm, cutter et lime. Vue de face, alimentation à gauche, **coupe les coins en bas à gauche et en haut à droite**. Les coins opposés donneraient du RHCP, qui reçoit mal.

## Vérifier

Mesure le S11 avec un analyseur qui monte à 6 GHz (LiteVNA 64 par exemple). Trop haut en fréquence : agrandis le patch. Trop bas : lime les bords, 0,1 mm à la fois.

| Écart | Effet simulé |
|---|---|
| Patch de 20,3 mm | S11 à -10 dB et rapport axial à 6 dB au bas de la bande |
| Patch de 20,7 mm | rapport axial à 6,5 dB en haut de la bande |
| Lame d'air de 1,8 mm | rapport axial à 7,4 dB au bas de la bande |
| Lame d'air de 2,2 mm | rapport axial à 6,7 dB en haut de la bande |

Garde l'épaisseur d'air à 0,1 mm près, et pas de carbone ni de métal à moins de 5 mm devant ou sur les côtés. La simulation ignore le drone, le coaxial, le support imprimé et la vis M2 du moyeu, à 1,9 mm du plan de masse : mesure l'antenne une fois montée.

**Puissance :** le gain augmente la puissance rayonnée dans l'axe. Reste dans la limite légale de ton pays. N'allume jamais l'O4 Pro sans ses deux antennes.
