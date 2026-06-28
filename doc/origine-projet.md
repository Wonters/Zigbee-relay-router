# Origine du projet

## En bref

`relay-zigbee` est un firmware **ESP-IDF** pour **ESP32-H2** qui expose un appareil Zigbee **On/Off** (type ampoule / sortie relais). Il est dérivé de l'exemple officiel Espressif `HA_on_off_light`, personnalisé pour Shift.

## Base Espressif

Le point de départ est l'exemple Zigbee Home Automation d'Espressif :

- [HA_on_off_light](https://github.com/espressif/esp-zigbee-sdk/tree/main/examples/esp_zigbee_HA_sample/HA_on_off_light)
- SDK : [esp-zigbee-sdk](https://github.com/espressif/esp-zigbee-sdk)

Fichiers encore reconnaissables de l'exemple d'origine :

| Fichier | Origine |
| ------- | ------- |
| `main/esp_zb_light.c` | Logique Zigbee (signal handler, clusters, commissioning) |
| `main/light_driver.c` / `.h` | Pilote LED WS2812 (exemple Espressif) |
| `main/esp_zb_light.h` | Constantes Zigbee (endpoint, config radio) |

## Personnalisations Shift

Ajouts / modifications par rapport à l'exemple Espressif :

| Élément | Détail |
| ------- | ------ |
| `main/device_info.c` | Fabricant `Shift`, modèle `lightOnOff`, versions matériel/logiciel |
| Endpoint Zigbee | `12` (au lieu de `10` dans l'exemple) |
| Type d'appareil | `ESP_ZB_HA_ON_OFF_OUTPUT_DEVICE_ID` (sortie on/off) |
| Rôle réseau | **Router** (`CONFIG_ZB_ROUTER_ROLE=y`) — pas End Device |
| Composant `light-blicker` | Clignotements LED au reboot et après jonction réseau |
| Reconnexion auto | Handler `ESP_ZB_NWK_SIGNAL_NO_ACTIVE_LINKS_LEFT` |

## Dépôts Git

| Dépôt | URL |
| ----- | --- |
| Ce projet | `git@gitlab.com:shift204308/esp32h2-zigbee/lightonoff.git` |
| Composant blinker | `git@gitlab.com:shift204308/esp32h2-components/light-blinker.git` |

## Historique Git local

```
68ef044  init          — premier commit applicatif (code + idf_component.yml)
fc99f83  Initial commit — template GitLab vide
2db50c7  readme        — merge + README
```

Le projet a été initialisé en février 2025 (date code dans `device_info.c` : `20250250`).

## Fichiers versionnés vs générés

| Fichier / dossier | Dans Git ? | Rôle |
| ----------------- | ---------- | ---- |
| `main/` | ✅ | Code source du firmware |
| `main/idf_component.yml` | ✅ | **Manifeste des dépendances** (source de vérité) |
| `dependencies.lock` | ✅ | Versions figées au dernier build réussi |
| `sdkconfig` | ✅ (si commité) | Configuration Kconfig compilée |
| `sdkconfig.defaults` | ✅ | Valeurs par défaut du projet |
| `managed_components/` | ❌ (non suivi) | **Téléchargé automatiquement** au build |
| `build/` | ❌ | Artefacts de compilation |

## Dev Container (optionnel)

Le dossier `.devcontainer/` fournit un environnement Docker basé sur `espressif/idf`. Utile si tu ne veux pas configurer ESP-IDF en local. Voir [environnement-dev.md](environnement-dev.md).
