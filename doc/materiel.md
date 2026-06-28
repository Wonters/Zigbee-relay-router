# Matériel

## Carte cible

| Paramètre | Valeur |
| --------- | ------ |
| SoC | **ESP32-H2** |
| Radio | IEEE 802.15.4 (Zigbee) + BLE |
| Flash | 2 Mo |
| Revision testée | v0.1 |

Configuré via `idf.py set-target esp32h2` et `CONFIG_IDF_TARGET="esp32h2"` dans `sdkconfig`.

## Câblage LED

| Signal | GPIO | Détail |
| ------ | ---- | ------ |
| WS2812 DATA | **GPIO 8** | 1 LED adressable |

Défini dans `main/light_driver.h` :

```c
#define CONFIG_EXAMPLE_STRIP_LED_GPIO   8
#define CONFIG_EXAMPLE_STRIP_LED_NUMBER 1
```

Driver : `espressif/led_strip` — protocole WS2812 via périphérique **RMT** à 10 MHz.

Comportement :

- **On** : pixel blanc `(255, 255, 255)`
- **Off** : `(0, 0, 0)`

Pour changer de GPIO ou de nombre de LEDs, modifier `light_driver.h` puis rebuilder.

## USB / programmation

- Console série : **USB Serial/JTAG** intégré (`CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG_ENABLED=y`)
- Pas besoin de convertisseur UART externe sur la plupart des devkits ESP32-H2
- Port typique macOS : `/dev/cu.usbmodem*`

## Bouton BOOT

Non utilisé dans le firmware actuel. L'exemple Espressif d'origine utilisait un bouton pour toggle local — ici seul le contrôle Zigbee (et le blinker) pilote la LED.

## Alimentation

Alimentation via USB. Pour un déploiement final (relais, module dédié), vérifier :

- Consommation pic radio Zigbee
- Alimentation stable 3.3 V pour la LED WS2812 si alimentée séparément

## Cartes compatibles

Toute carte **ESP32-H2** avec :

- Antenne IEEE 802.15.4
- GPIO 8 accessible pour la LED (ou modifier le code)
- 2 Mo flash minimum (correspond à `CONFIG_ESPTOOLPY_FLASHSIZE_2MB`)

Le README Espressif mentionne aussi ESP32-C6 — ce projet est configuré et testé pour **H2 uniquement**.

## Schéma simplifié

```
┌─────────────────┐
│   ESP32-H2      │
│                 │
│  GPIO 8 ────────┼──► WS2812 LED (DATA)
│                 │
│  USB ───────────┼──► PC (flash + logs série)
│                 │
│  Antenne 802.15.4 ◄──► Réseau Zigbee
└─────────────────┘
```
