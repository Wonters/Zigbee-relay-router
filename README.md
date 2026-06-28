# relay-zigbee

Firmware Zigbee pour ESP32-H2 : appareil **On/Off** (cluster `0x0006`) compatible Home Automation, basé sur l'[ESP Zigbee SDK](https://github.com/espressif/esp-zigbee-sdk).

| Cible supportée | ESP32-H2 |
| --------------- | -------- |

> Documentation détaillée : **[doc/index.md](doc/index.md)** — origine du projet, `managed_components`, environnement, build, Zigbee, matériel…

## Description

Ce projet expose un endpoint Zigbee **On/Off Output** contrôlé à distance (Zigbee2MQTT, coordinateur, etc.). L'état reçu pilote une LED RGB adressable (WS2812) sur la carte.

**Identité Zigbee (cluster Basic) :**

| Attribut | Valeur |
| -------- | ------ |
| Fabricant | Shift |
| Modèle | lightOnOff |
| Endpoint | 12 |
| Rôle réseau | Router |

**Comportement :**

- Au premier démarrage : commissioning réseau (network steering)
- Après reconnexion : 2 clignotements LED
- Après jonction réussie : 4 clignotements LED
- Perte de lien : tentative de rejoin automatique

## Prérequis

- [ESP-IDF](https://docs.espressif.com/projects/esp-idf/) **5.2** (testé avec la toolchain HSP Zigbee)
- Python **3.11 ou 3.12** pour les outils ESP-IDF (Python 3.14 n'est pas supporté)
- Carte **ESP32-H2** avec câble USB
- Un coordinateur Zigbee (Zigbee2MQTT, Sonoff ZBDongle-E, autre ESP32-H2 en coordinateur, etc.)

## Configuration matérielle

| Élément | Valeur |
| ------- | ------ |
| LED WS2812 | GPIO 8 |
| Nombre de LEDs | 1 |

Ces valeurs sont définies dans `main/light_driver.h`. Modifiez-les si votre câblage diffère.

## Build et flash

### 1. Activer l'environnement ESP-IDF

Si `python3` pointe vers la version 3.14, forcez Python 3.12 avant de sourcer ESP-IDF :

```bash
cd /Volumes/Data02/shift/iot/relay-zigbee

python3() { /usr/local/Caskroom/miniconda/base/bin/python "$@"; }
source /Volumes/Data02/programmes/HSP_zigbee_smarthome/esp-idf/export.sh
```

> L'environnement Python ESP-IDF se trouve dans `~/.espressif/python_env/idf5.2_py3.12_env`.

### 2. Configurer la cible (première fois uniquement)

```bash
idf.py set-target esp32h2
```

### 3. Builder

```bash
idf.py build
```

### 4. Flasher

Remplacez `PORT` par le port série de la carte (`/dev/cu.usbmodem*` sur macOS, `/dev/ttyUSB0` sur Linux) :

```bash
idf.py -p PORT flash
```

### 5. Monitorer les logs

```bash
idf.py -p PORT monitor
```

Pour builder, flasher et monitorer en une commande :

```bash
idf.py -p PORT flash monitor
```

Quitter le moniteur série : `Ctrl+]`

### Effacer la flash (optionnel)

Recommandé si vous changez de réseau Zigbee ou si des données NVS posent problème :

```bash
idf.py -p PORT erase-flash
```

## Sortie attendue

```
I (xxx) ESP_ZB_ON_OFF_LIGHT: Zigbee stack initialized
I (xxx) ESP_ZB_ON_OFF_LIGHT: Start network steering
I (xxx) ESP_ZB_ON_OFF_LIGHT: Joined network successfully (Extended PAN ID: ..., PAN ID: 0x...., Channel:..)
I (xxx) ESP_ZB_ON_OFF_LIGHT: Received message: endpoint(12), cluster(0x6), attribute(0x0), data size(1)
I (xxx) ESP_ZB_ON_OFF_LIGHT: Light sets to On
```

## Intégration Zigbee2MQTT

1. Mettez le coordinateur en mode **permit join**
2. Alimentez ou redémarrez l'ESP32-H2 — il tentera de rejoindre le réseau
3. L'appareil apparaît comme `lightOnOff` (fabricant Shift)
4. Contrôlez l'état on/off depuis Zigbee2MQTT ou Home Assistant

## Structure du projet

```
relay-zigbee/
├── main/
│   ├── esp_zb_light.c      # Stack Zigbee, commissioning, handler On/Off
│   ├── light_driver.c      # Pilote LED WS2812 (RMT)
│   ├── device_info.c       # Attributs cluster Basic (fabricant, modèle…)
│   └── idf_component.yml   # Dépendances (esp-zigbee-lib, led_strip, blinker)
├── managed_components/     # Composants téléchargés par IDF Component Manager
├── partitions.csv          # Table de partitions (NVS, Zigbee storage)
└── sdkconfig.defaults      # Config par défaut (rôle Router, Zigbee activé)
```

## Dépendances

Gérées automatiquement via [IDF Component Manager](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/tools/idf-component-manager.html) — voir [doc/managed-components.md](doc/managed-components.md) :

- `espressif/esp-zigbee-lib` 1.0.9
- `espressif/esp-zboss-lib` 1.0.9
- `espressif/led_strip` ~2.0.0
- `light-blicker` (composant Shift, GitLab)

## Configuration avancée

```bash
idf.py menuconfig
```

Sections utiles :

- **Component config → Zigbee** : rôle (Router / End Device), traces
- **Partition Table** : taille des partitions Zigbee

Le rôle **Router** est activé par défaut (`CONFIG_ZB_ROUTER_ROLE=y` dans `sdkconfig.defaults`).

## Dépannage

| Problème | Piste |
| -------- | ----- |
| `python doesn't exist` avec ESP-IDF | Utiliser Python 3.12 (voir section Build) |
| L'appareil ne rejoint pas le réseau | Vérifier permit join, effacer la flash, rapprocher du coordinateur |
| Port série introuvable | `ls /dev/cu.*` (macOS) ou `ls /dev/ttyUSB*` (Linux) |
| Erreur à l'import du composant `light-blicker` | Vérifier l'accès SSH à GitLab (`git@gitlab.com:shift204308/...`) |

## Références

- [ESP Zigbee SDK — documentation](https://docs.espressif.com/projects/esp-zigbee-sdk)
- [ESP Zigbee SDK — dépôt GitHub](https://github.com/espressif/esp-zigbee-sdk)
- [Exemple HA_on_off_light Espressif](https://github.com/espressif/esp-zigbee-sdk/tree/main/examples/esp_zigbee_HA_sample/HA_on_off_light)

## Licence

Code dérivé des exemples Espressif (voir en-têtes SPDX dans les fichiers sources).
