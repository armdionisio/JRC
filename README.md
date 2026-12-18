# JRC — Jeu de rapidité collaboratif

Module joueur d'un jeu de rapidité, réalisé en équipe de trois (P. Dias, K. Thiaw et D. Hebo) en BUT3 GEII à l'IUT de Bordeaux.

La carte comporte quatre boutons, quatre LED RGB, une LED d'état et un buzzer. Elle est pilotée par un ATmega328P et reliée au PC en USB.

📄 [Présentation complète du projet, avec le dossier de conception](https://armdionisio.github.io/Portfolio/project5.html)

## Organisation

| Dossier | Contenu |
|---|---|
| `firmware/code_final/` | Programme principal de la carte (Arduino) |
| `pc/jrc.py` | Script Python qui envoie les trames à la carte |
| `tests/` | Essais des LED, des boutons et de la consommation |
| `archive/` | Versions précédentes du firmware |

## Utilisation

1. Ouvrir `firmware/code_final/code_final.ino` dans l'IDE Arduino et le téléverser.
2. Lancer le script côté PC :

```bash
pip install -r pc/requirements.txt
python pc/jrc.py /dev/ttyACM0   # Windows : COM3
```

## Trames (115200 bauds, fin de trame CR LF)

| Trame | Action |
|---|---|
| `R` | Réinitialisation |
| `A` + bouton (1-4) + couleur du bouton + couleur des autres | Jeu A : appuyer sur le bon bouton en 2 s maximum |
| `B` + couleur du bouton + couleur des autres | Jeu B : enchaîner les appuis pendant 15 s |
| `V` + identifiant (0-4) | Lecture des informations (n° de série, temps, appuis) |

Couleurs : 0 éteint, 1 rouge, 2 vert, 3 jaune, 4 bleu, 5 magenta, 6 cyan, 7 blanc.

## État du code

`code_final.ino` est encore en cours d'intégration :

- `DemarrerChronometre`, `LireChronometre`, `LireNumeroSerie`, `AcquerirBoutonJeu` et `EnvoyerTrame` sont déclarées ou appelées, mais pas définies dans ce fichier. Des versions existent dans `archive/version_complete/`.
- Le firmware attend `I` pour les informations, alors que le script PC envoie `V`.
- `LED_4_BLEU` et `BP_1` utilisent la même broche (`A1`). `tests/test_conso/` utilise `A0` pour la LED.
