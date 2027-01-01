# PULPY tracker vidéo - firmware version servo

La carte PULPY (ESP32-C3), ou un module ESP32-S3, interroge Betaflight en MSP et garde l'antenne pointée vers le point d'armement (Home).
Le tracker doit pendre sous le drone. **Retire les hélices pour tous les réglages.**

## Câblage

| ESP32 (GPIO) | Vers |
|---|---|
| GPIO4 (TX) | RX d'un UART libre du FC |
| GPIO5 (RX) | TX du même UART |
| GPIO6 | signal servo pan |
| GPIO7 | signal servo tilt |
| GPIO10 | LED d'état (présente sur la carte PULPY) |
| 5V, GND | carte PULPY : régulateur intégré, alimenter par BAT+ et BAT- (2S à 6S). Module seul : BEC 5 V séparé, GND commun |

Sur la carte PULPY, relie RX à RX et TX à TX : les pastilles portent le nom de la broche du FC.

## Betaflight

1. Onglet Ports : active MSP à 115200 sur cet UART.
2. GPS actif, et boussole conseillée : sans elle, le cap n'est fiable qu'après un vol en avant.
3. Le point visé est celui enregistré à l'armement. Attends un bon fix avant d'armer et ne t'éloigne pas de ce point.

## Flasher

Arduino IDE, cœur esp32 d'Espressif, carte « ESP32C3 Dev Module » (carte PULPY) ou « ESP32S3 Dev Module », « USB CDC On Boot : Enabled ».
Compilé pour C3 et S3 avec le cœur 2.0.9 ; la variante 3.x est prévue mais n'a pas été compilée.

LED : fixe = suivi, clignotement lent = pas de GPS, rapide = pas de réponse du FC.
L'USB seul n'alimente pas les servos : branche aussi la batterie pour calibrer.

## Calibrer (moniteur série 115200)

Fais d'abord les étapes 1 et 2 sans le palonnier ni le pignon : au démarrage, les servos vont au centre.

1. `p 1500`, `t 1500` : les deux servos au milieu. Monte la tête droit devant et l'antenne vers le bas.
2. Affine avec `p` et `t` par petits pas, puis enregistre avec `pc` et `tc`.
3. `auto`, puis `sim 90 100 100` avec le nez au nord : l'antenne doit viser à droite, 45° vers le bas.
   Mauvais côté : `pi` (pan) ou `ti` (tilt).
4. Angle trop court ou trop long : ajuste `k` (11.1 us/deg par défaut).
5. L'avant du tracker regarde l'arrière du drone : `y 180`.
6. Avec le même `sim`, penche le drone à la main : l'antenne doit garder sa direction.
7. `auto`, puis `s` pour lire l'état.

## Comportement

- Course : pan ±90°, tilt -10° à 190°. Quand le pilote passe le travers, la tête se retourne : brève perte de visée.
- À moins de 8 m du départ et de 16 m de haut, le cap GPS est trop imprécis : la pose est gardée.
- GPS ou FC perdu : pose gardée 10 s, puis antenne vers le bas.
