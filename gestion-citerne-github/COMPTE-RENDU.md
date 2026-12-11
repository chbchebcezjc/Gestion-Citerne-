# Réponses au TP

## Activité 1
Les détecteurs sont des entrées logiques car ils ont deux états. Avec INPUT_PULLUP, LOW indique un seuil atteint. Le tableau de fonctionnement et les broches figurent dans le README. Algorithme : initialiser, lire les capteurs, vérifier leur cohérence, commander les sorties, afficher le niveau et recommencer. Les relais évitent d'alimenter les moteurs directement depuis les GPIO ; prévoir alimentation adaptée et protections inductives.

## Activités 2 et 3
Le montage utilise trois interrupteurs, deux relais, deux pompes, un LCD, un voyant et un buzzer. La lecture intervient toutes les 50 ms. En cas d'incohérence, les deux pompes sont commandées et l'alarme est intermittente pour limiter le débordement. Prévoir une protection contre la marche à sec en réel.

## Activités 4 à 6
LCD 2004, adresse 0x27, SDA GPIO 8 (données), SCL GPIO 9 (horloge). Le LCD affiche le niveau, les pompes et l'alarme. La supervision Web reste à intégrer : serveur HTTP consultatif, actualisation automatique des états. Le dépôt GitHub doit contenir les sources et captures ; sa publication reste à effectuer.

## Activité 7
Voir le tableau du README. Pour le retour 3 vers 2, les deux pompes restent ON et l'alarme s'arrête ; au retour 1, seule P1 reste ON ; au retour 0, toutes les sorties s'arrêtent. Seul l'affichage du niveau 0 est documenté par la capture. Les autres essais sont à effectuer.

## Conclusion
Le prototype permet d'étudier l'automatisation de la vidange d'une citerne. Les limites sont l'absence de validation complète et de supervision Web, ainsi que l'absence de simulation réaliste des débits et des pannes. Les liens Mokxi et GitHub restent à compléter.
