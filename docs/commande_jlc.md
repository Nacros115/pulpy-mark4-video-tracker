# Commander chez JLC

## JLCPCB : carte du tracker

| Réglage | Choix |
|---|---|
| Fichier | `electronique/fabrication/tracker_gerbers.zip` |
| Couches, épaisseur | 2 couches, FR4, **1,2 mm** |
| Cuivre, finition | 1 oz, ENIG |
| Assemblage | les deux faces, type « Standard » |
| BOM, CPL | `bom_jlcpcb.csv`, `cpl_jlcpcb.csv` |

Vérifie dans l'aperçu la rotation et la broche 1 de chaque composant, surtout U1, U2, U3, D1 à D4 et J1. Les références sans numéro JLCPCB sont à choisir dans leur catalogue, et toutes sont à confirmer selon le stock.

## JLCPCB : antenne

Les deux cartes en FR4 **0,8 mm**, 1 oz, ENIG.

## JLC3DP : pièces en plastique

PA12 en MJF pour `tete_servo`, `bras_moteur` et les pieds. Semelles en TPU. Le reste peut être imprimé en PETG. Les essais de résistance ont été simulés en PETG imprimé, pas en PA12.

## JLCCNC : pièces métalliques (version moteur)

- Aluminium 6061-T6 : `bras_moteur`, `embase_stator`, `cloche_rotor`, si l'atelier confirme l'accès des outils.
- Acier doux, tourné : `bague_rotor_acier`. Inox 304, tourné : `axe_inox`.
- **N'usine pas** la tête, la platine ni les berceaux en métal : ils dérégleraient l'antenne.
- Les STEP ne portent ni tolérances ni filetages : il faut un plan coté pour les ajustements de roulement et le filetage M3.
