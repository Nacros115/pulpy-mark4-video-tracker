# Outils logiciels utilisés

| Travail | Outil |
|---|---|
| Modèle 3D, résistance, mouvements, animations, étapes de montage | 3D Builds, dans Claude (CAO Partdown, calcul de résistance intégré, moteur physique MuJoCo) |
| Simulation de l'antenne | openEMS et CSXCAD (FDTD), pilotés en Python |
| Optimisation et courbes | NumPy, SciPy (Nelder-Mead), Matplotlib |
| Schéma, carte, Gerbers | KiCad 7.0.11 |
| Routage automatique | Freerouting 1.9.0 |
| Firmware | arduino-cli 1.1.1, cœur esp32 2.0.9 d'Espressif |
| Test du calcul de visée | g++ (`firmware/test/test_visee.cpp`) |
| Référence des messages MSP | code source de Betaflight, `src/main/msp/msp.c` |

## Refaire les calculs

- Antenne : `python3 antenne/patch.py L=20.5 cut=3.4 feed=4.8 h=2.0 G=27 pin=2`. L, h et G sont en mm.
- Sens de polarisation : `python3 antenne/pol.py`.
- Visée : `g++ -O2 -o test firmware/test/test_visee.cpp && ./test`.

Le simulateur a été contrôlé sur un dipôle demi-onde : 2,19 dBi calculés pour 2,15 dBi en théorie.
