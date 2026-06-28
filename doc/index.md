# Documentation relay-zigbee

Index de la documentation technique du projet. Chaque fichier couvre un sujet précis.

| Fichier | Sujet |
| ------- | ----- |
| [origine-projet.md](origine-projet.md) | D'où vient le projet, historique Git, base Espressif |
| [managed-components.md](managed-components.md) | `managed_components/` : origine, installation, mise à jour |
| [environnement-dev.md](environnement-dev.md) | ESP-IDF, Python, chemins sur cette machine |
| [build-et-flash.md](build-et-flash.md) | Compiler, flasher, monitorer, effacer la flash |
| [architecture-code.md](architecture-code.md) | Structure du code, fichiers, flux d'exécution |
| [zigbee-reseau.md](zigbee-reseau.md) | Rôle réseau, commissioning, identité appareil, Z2M |
| [materiel.md](materiel.md) | ESP32-H2, LED WS2812, GPIO |
| [partitions-nvs.md](partitions-nvs.md) | Table de partitions, stockage Zigbee / NVS |

## Démarrage rapide

Si tu reprends le projet sans te souvenir de grand-chose :

1. Lire [origine-projet.md](origine-projet.md) — contexte général
2. Lire [managed-components.md](managed-components.md) — **tu n'as rien installé à la main**, c'est automatique
3. Suivre [environnement-dev.md](environnement-dev.md) puis [build-et-flash.md](build-et-flash.md)
4. Pour le réseau Zigbee : [zigbee-reseau.md](zigbee-reseau.md)
