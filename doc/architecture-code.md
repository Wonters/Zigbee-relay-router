# Architecture du code

## Arborescence

```
relay-zigbee/
├── main/
│   ├── esp_zb_light.c       # Point d'entrée Zigbee, commissioning, handler On/Off
│   ├── esp_zb_light.h       # Config Zigbee (endpoint, radio, rôle)
│   ├── light_driver.c       # Pilote LED WS2812 (RMT)
│   ├── light_driver.h       # GPIO LED, API on/off
│   ├── device_info.c        # Attributs cluster Basic (fabricant, modèle)
│   ├── device_info.h
│   ├── CMakeLists.txt       # Enregistrement des sources
│   └── idf_component.yml    # Dépendances Component Manager
├── managed_components/      # Libs téléchargées (voir managed-components.md)
├── partitions.csv
├── sdkconfig.defaults
└── CMakeLists.txt           # project(relay-zigbee)
```

## Flux d'exécution

```
app_main()
  ├── nvs_flash_init()
  ├── esp_zb_platform_config()     # config radio IEEE 802.15.4
  ├── light_driver_init(OFF)       # init LED GPIO 8
  └── xTaskCreate(esp_zb_task)     # tâche FreeRTOS Zigbee
        ├── esp_zb_init()          # rôle Router
        ├── création clusters ZCL (Basic, On/Off, Identify)
        ├── esp_zb_device_register()
        └── esp_zb_main_loop_iteration()  # boucle infinie

Parallèle : esp_zb_app_signal_handler()
  ├── SKIP_STARTUP → init commissioning BDB
  ├── DEVICE_FIRST_START → network steering (rejoindre réseau)
  ├── DEVICE_REBOOT → re-steering + start_blinking(2)
  ├── STEERING OK → start_blinking(4)
  └── NO_ACTIVE_LINKS_LEFT → re-steering

Messages ZCL On/Off :
  zb_action_handler() → zb_attribute_handler()
    └── light_driver_set_power(on/off)
```

## Fichiers détaillés

### `esp_zb_light.c`

Cœur applicatif Zigbee.

| Fonction | Rôle |
| -------- | ---- |
| `app_main()` | Init NVS, radio, LED, lance la tâche Zigbee |
| `esp_zb_task()` | Configure et démarre la stack Zigbee |
| `esp_zb_app_signal_handler()` | Événements réseau (join, reboot, perte lien) |
| `zb_attribute_handler()` | Reçoit commandes cluster On/Off (`0x0006`) |
| `zb_action_handler()` | Dispatch des callbacks ZCL |

Clusters enregistrés sur l'endpoint `HA_ESP_LIGHT_ENDPOINT` (12) :

- **Basic** — infos fabricant/modèle (`device_info.c`)
- **On/Off** — état on/off (`0x0000`)
- **Identify** — identification (temps = 0)

Type d'appareil : `ESP_ZB_HA_ON_OFF_OUTPUT_DEVICE_ID`

### `device_info.c`

Remplit le cluster **Basic** pour l'identification dans Zigbee2MQTT / coordinateur :

| Attribut | Valeur |
| -------- | ------ |
| Manufacturer | `Shift` |
| Model | `lightOnOff` |
| Application version | `0x0002` |
| Stack version | `0x0003` |
| HW version | `0x0003` |
| Date code | `20250250` |

Format Zigbee : premier octet = longueur, suivis des caractères ASCII.

### `light_driver.c`

Abstraction matérielle de la LED.

- Driver : `espressif/led_strip` (composant managed)
- Protocole : WS2812 via **RMT**
- GPIO : `8` (défini dans `light_driver.h`)
- Couleur par défaut : blanc `(255, 255, 255)` — intensité 0 ou 255 selon on/off

> Pas de Kconfig pour le GPIO : les `#define CONFIG_EXAMPLE_STRIP_LED_*` sont en dur dans le header (héritage de l'exemple Espressif).

### `light-blicker` (managed component)

Fichier : `managed_components/light-blicker/src/blinker.c`

| Fonction | Rôle |
| -------- | ---- |
| `start_blinking(n)` | Fait clignoter la LED `n` fois (500 ms on/off) |
| `toggle_light_cb()` | Callback timer, appelle `light_driver_set_power()` |

Appels dans `esp_zb_light.c` :

- `start_blinking(2)` — après reboot (reconnexion réseau)
- `start_blinking(4)` — après jonction réussie

**Couplage** : le blinker inclut `light_driver.h` directement — il ne peut pas être réutilisé sans ce driver.

## Tâches FreeRTOS

| Tâche | Stack | Priorité | Rôle |
| ----- | ----- | -------- | ---- |
| `Zigbee_main` | 4096 | 5 | Boucle principale Zigbee |
| Timer ESP (`blink_timer`) | — | — | Clignotements LED |

## Dépendances entre modules

```
esp_zb_light.c
  ├── esp_zb_light.h
  ├── device_info.h
  ├── blinker.h          ← managed_components/light-blicker
  └── (via handler) light_driver.h

light_driver.c
  └── led_strip.h        ← managed_components/espressif__led_strip

blinker.c
  └── light_driver.h     ← couplage fort
```

## Modifier le comportement

| Besoin | Fichier à modifier |
| ------ | ------------------ |
| Changer fabricant / modèle | `device_info.c` |
| Changer endpoint Zigbee | `esp_zb_light.h` (`HA_ESP_LIGHT_ENDPOINT`) + usages |
| Changer GPIO LED | `light_driver.h` |
| Changer rôle Router ↔ End Device | `sdkconfig.defaults` ou `menuconfig` + `esp_zb_light.c` |
| Ajouter un cluster ZCL | `esp_zb_task()` dans `esp_zb_light.c` |
| Ajouter une lib externe | `main/idf_component.yml` |
