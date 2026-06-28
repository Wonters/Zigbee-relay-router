# Partitions et stockage

## Table de partitions

Fichier : `partitions.csv`

| Nom | Type | Sous-type | Offset | Taille | Rôle |
| --- | ---- | --------- | ------ | ------ | ---- |
| `nvs` | data | nvs | 0x9000 | 24 Ko | Config générale ESP-IDF (WiFi, prefs…) |
| `phy_init` | data | phy | 0xF000 | 4 Ko | Données calibration RF |
| `factory` | app | factory | 0x10000 | 900 Ko | **Firmware application** |
| `zb_storage` | data | fat | 0xF1000 | 16 Ko | Stockage stack Zigbee (ZBOSS) |
| `zb_fct` | data | fat | 0xF5000 | 1 Ko | Factory data Zigbee |

Config Kconfig associée (`sdkconfig.defaults`) :

```
CONFIG_PARTITION_TABLE_CUSTOM=y
CONFIG_PARTITION_TABLE_CUSTOM_FILENAME="partitions.csv"
CONFIG_PARTITION_TABLE_OFFSET=0x8000
```

## Ce qui est stocké où

### NVS (`nvs`)

- Données générales ESP-IDF
- Initialisé dans `app_main()` via `nvs_flash_init()`

### `zb_storage` + `zb_fct`

- Credentials réseau Zigbee (PAN ID, clés, adresse courte…)
- Persistance entre reboots
- C'est ce qui permet à l'appareil de **se reconnecter** sans re-pairing complet

### `factory`

- Image `relay-zigbee.bin` (~715 Ko au dernier build)
- 22 % d'espace libre restant dans la partition

## Effacer le stockage

| Action | Effet |
| ------ | ----- |
| `idf.py erase-flash` | Efface **tout** (NVS + Zigbee + firmware) |
| Re-flash sans erase | Garde les credentials Zigbee si la partition n'est pas écrasée |

Pour forcer un nouveau pairing Zigbee, faire `erase-flash` puis `flash`.

## Taille flash

Flash configurée en **2 Mo** (`CONFIG_ESPTOOLPY_FLASHSIZE_2MB`).

Offsets flash lors du programmation :

| Offset | Contenu |
| ------ | ------- |
| 0x0 | Bootloader |
| 0x8000 | Partition table |
| 0x10000 | Application |

Ces offsets sont gérés automatiquement par `idf.py flash`.

## Modifier les partitions

1. Éditer `partitions.csv`
2. Vérifier qu'il n'y a pas de chevauchement d'offsets
3. `idf.py fullclean && idf.py build`

> Augmenter `factory` si le firmware grossit. La partition actuelle (900 Ko) laisse ~185 Ko de marge.

## sdkconfig.defaults vs sdkconfig

| Fichier | Rôle |
| ------- | ---- |
| `sdkconfig.defaults` | Valeurs par défaut **versionnées** du projet (Zigbee router, partitions…) |
| `sdkconfig` | Config effective générée / modifiée par `menuconfig` et `set-target` |
| `sdkconfig.old` | Backup automatique de la précédente config |

Pour réappliquer les defaults :

```bash
idf.py set-target esp32h2
# ou supprimer sdkconfig et rebuilder
```
