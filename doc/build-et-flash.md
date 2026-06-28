# Build et flash

## Prérequis

Environnement ESP-IDF activé — voir [environnement-dev.md](environnement-dev.md).

## Commandes courantes

```bash
cd /Volumes/Data02/shift/iot/relay-zigbee

python3() { /usr/local/Caskroom/miniconda/base/bin/python "$@"; }
source /Volumes/Data02/programmes/HSP_zigbee_smarthome/esp-idf/export.sh
```

### Build seul

```bash
idf.py build
```

Produit `build/relay-zigbee.bin` (+ bootloader, partition table).

Au premier build, le Component Manager télécharge `managed_components/` — voir [managed-components.md](managed-components.md).

### Flash

Trouver le port série :

```bash
# macOS
ls /dev/cu.usbmodem*

# Linux
ls /dev/ttyUSB* /dev/ttyACM*
```

Flasher :

```bash
idf.py -p /dev/cu.usbmodemFD3401 flash
```

Remplacer le port par celui de ta carte.

### Flash + moniteur série

```bash
idf.py -p PORT flash monitor
```

Quitter le moniteur : `Ctrl+]`

### Moniteur seul

```bash
idf.py -p PORT monitor
```

### Effacer toute la flash

Utile pour repartir de zéro (réseau Zigbee, NVS corrompu) :

```bash
idf.py -p PORT erase-flash
```

Puis re-flasher :

```bash
idf.py -p PORT flash
```

## Nettoyage

```bash
idf.py clean          # supprime build/ (garde sdkconfig)
idf.py fullclean      # supprime build/ + régénère cmake
```

Pour tout réinitialiser y compris les composants téléchargés :

```bash
rm -rf build managed_components dependencies.lock
idf.py set-target esp32h2
idf.py build
```

## Configuration interactive

```bash
idf.py menuconfig
```

Sections importantes :

- **Component config → Zigbee** — rôle, traces debug
- **Partition Table** — tailles des partitions

Les valeurs par défaut du projet sont dans `sdkconfig.defaults`.

## Artefacts de build

| Fichier | Rôle |
| ------- | ---- |
| `build/relay-zigbee.bin` | Firmware application |
| `build/bootloader/bootloader.bin` | Bootloader |
| `build/partition_table/partition-table.bin` | Table de partitions |
| `build/relay-zigbee.map` | Carte mémoire (debug symboles) |
| `build/compile_commands.json` | IntelliSense / clangd |

## Taille firmware (référence)

Dernier build connu :

- Application : ~715 Ko (`0xae970` bytes)
- Partition app : 900 Ko — ~22 % libre
- Bootloader : ~21 Ko

## Dépannage build / flash

| Erreur | Piste |
| ------ | ----- |
| `python doesn't exist` | Forcer Python 3.12 — [environnement-dev.md](environnement-dev.md) |
| `Serial port not found` | Câble USB, driver, bon port (`cu.*` sur macOS) |
| `Failed to connect` | Maintenir BOOT enfoncé au flash, ou réduire baud : `-b 115200` |
| Erreur `light-blicker` git | Accès SSH GitLab — [managed-components.md](managed-components.md) |
| `idf.py: command not found` | `source .../esp-idf/export.sh` pas exécuté |

## Flash avec esptool directement (debug)

```bash
esptool.py --chip esp32h2 -p PORT -b 460800 \
  write_flash --flash_mode dio --flash_freq 48m --flash_size 2MB \
  0x0 build/bootloader/bootloader.bin \
  0x8000 build/partition_table/partition-table.bin \
  0x10000 build/relay-zigbee.bin
```

`idf.py flash` fait la même chose automatiquement.
