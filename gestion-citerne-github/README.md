# Gestion automatique d'une citerne

Projet BTS CIEL – Simulation Mokxi avec ESP32-S3-DevKitC-1.

## Objectif

Surveiller le niveau d'eau d'une citerne et commander automatiquement deux pompes. Un écran LCD affiche le niveau et l'état des pompes. Une alarme signale le niveau critique ou une incohérence des détecteurs.

## Montage

![Montage Mokxi – niveau 0](photos/montage-mokxi.webp)

Matériel : ESP32-S3, 3 interrupteurs, 2 relais, 2 pompes, 1 LED rouge avec résistance, 1 buzzer et 1 LCD 2004 I²C.

| Composant | Broche |
|---|---|
| N1 | GPIO 2 |
| N2 | GPIO 41 |
| N3 | GPIO 40 |
| Relais P1 | GPIO 1 |
| Relais P2 | GPIO 42 |
| Alarme commune | GPIO 5 (à confirmer) |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

LCD : 20 colonnes, 4 lignes, adresse 0x27. Les entrées sont en INPUT_PULLUP (contact fermé = LOW). Le code suppose des relais actifs à HIGH.

## Fonctionnement attendu

| N1 N2 N3 | Niveau | P1 | P2 | Alarme |
|---|---|---|---|---|
| 000 | 0 | OFF | OFF | OFF |
| 100 | 1 | ON | OFF | OFF |
| 110 | 2 | ON | ON | OFF |
| 111 | Critique | ON | ON | Intermittente (200 ms) |
| 001, 010, 011, 101 | Erreur | ON | ON | Intermittente (600 ms) |

Les intervalles indiqués sont les durées entre deux basculements. Les détecteurs sont lus toutes les 50 ms. Le buzzer utilise 2 kHz. En cas d'erreur, les deux pompes sont activées comme dans le programme photographié pour limiter le débordement. En réel, une protection indépendante contre la marche à sec est nécessaire.

## Lancer le projet

1. Ouvrir [Mokxi](https://mokxi.com/learn/esp32-wifi-simulator).
2. Sélectionner ESP32-S3-DevKitC-1 et reproduire le montage de la capture.
3. Ajouter la bibliothèque LiquidCrystal_I2C.
4. Copier le [programme simplifié](gestion-citerne/gestion-citerne.ino) dans sketch.ino.
5. Vérifier la broche d'alarme et les modules, puis lancer la simulation et tester les interrupteurs.

## Photos du programme original

- [Photo 1](photos/programme-1.jpg)
- [Photo 2](photos/programme-2.jpg)
- [Photo 3](photos/programme-3.jpg)
- [Photo 4](photos/programme-4.jpg)
- [Photo 5](photos/programme-5.jpg)
- [Photo 6](photos/programme-6.jpg)
- [Photo 7](photos/programme-7.jpg)

## Compte rendu

La capture Mokxi montre le niveau 0 et les deux pompes ainsi que l'alarme indiquées OFF. Les autres résultats du tableau sont attendus d'après le code, pas des essais confirmés. Le programme fourni est une réécriture simplifiée des photos, non compilée ni testée ici. Le fichier diagram.json original n'a pas été fourni. La supervision Web demandée dans le TP reste à réaliser ; elle n'est pas présente dans le code photographié.

Lien du projet Mokxi : à compléter.

Les fiches de réponses vierges transmises sont dans le dossier [fiches](fiches/). Les photos du code contiennent des reflets personnels : vérifier avant publication publique.

## Conclusion

Ce projet associe électronique, programmation et automatisation pour surveiller une citerne et commander ses pompes. Le prototype doit encore être validé sur les autres niveaux. Utiliser uniquement des moteurs basse tension et des interfaces de puissance adaptées pour les essais réels.
