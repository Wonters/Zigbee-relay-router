# Environnement de développement

## Vue d'ensemble

| Élément | Valeur sur cette machine |
| ------- | ------------------------ |
| ESP-IDF | `/Volumes/Data02/programmes/HSP_zigbee_smarthome/esp-idf` |
| Version IDF | 5.2.1 (figée dans `dependencies.lock`) |
| Cible | `esp32h2` |
| Outils compilateur | `~/.espressif/tools/` (riscv32-esp-elf, openocd, esptool…) |
| Python ESP-IDF | `~/.espressif/python_env/idf5.2_py3.12_env` |
| Extension VS Code | `espressif.esp-idf-extension` (configurée dans `.vscode/`) |

## Activer ESP-IDF dans un terminal

```bash
cd /Volumes/Data02/shift/iot/relay-zigbee

# IMPORTANT : python3 système = 3.14, incompatible ESP-IDF
python3() { /usr/local/Caskroom/miniconda/base/bin/python "$@"; }

source /Volumes/Data02/programmes/HSP_zigbee_smarthome/esp-idf/export.sh
```

Tu peux ajouter l'alias `python3()` dans ton `~/.zshrc` ou créer un script `activate-idf.sh` à la racine du projet.

### Pourquoi forcer Python 3.12 ?

| Environnement | État |
| ------------- | ---- |
| `python3` système (Homebrew) | 3.14.4 — **non supporté** par ESP-IDF 5.2 |
| `idf5.2_py3.12_env` | ✅ Fonctionnel (Miniconda 3.12.8) |
| `idf5.2_py3.11_env` | ❌ Cassé (pointe vers un conda `hsp_zigbee_smarthome` supprimé) |
| `idf5.2_py3.14_env` | ⚠️ Création partielle, install échouée (`greenlet`) |

Emplacement des venvs Python ESP-IDF :

```
~/.espressif/python_env/
├── idf5.2_py3.12_env/   ← utiliser celui-ci
├── idf5.2_py3.11_env/   ← cassé
└── idf5.2_py3.14_env/   ← à supprimer si besoin
```

### Réinstaller l'environnement Python ESP-IDF (si nécessaire)

```bash
cd /Volumes/Data02/programmes/HSP_zigbee_smarthome/esp-idf
python3.12 ./install.sh esp32h2
```

Ne pas lancer `install.sh` avec Python 3.14.

## Première configuration du projet

```bash
idf.py set-target esp32h2    # une seule fois
idf.py menuconfig            # optionnel
idf.py build                 # télécharge managed_components + compile
```

`set-target` génère / met à jour `sdkconfig` pour ESP32-H2.

## Dev Container (alternative Docker)

Fichiers : `.devcontainer/devcontainer.json` + `Dockerfile`

- Image de base : `espressif/idf:latest`
- ESP-IDF dans le conteneur : `/opt/esp/idf`
- Extensions VS Code : `espressif.esp-idf-extension`, `espressif.esp-idf-web`
- Mode `--privileged` pour accès USB/série

Utile si tu ne veux pas maintenir ESP-IDF en local. Le chemin HSP Zigbee local n'est pas utilisé dans ce cas.

## Extension ESP-IDF (VS Code / Cursor)

Fichiers de config présents :

- `.vscode/settings.json`
- `.vscode/c_cpp_properties.json`
- `.vscode/launch.json`

L'extension peut builder/flasher depuis l'UI si `idf.espIdfPath` pointe vers le bon ESP-IDF.

## Vérifier que tout est OK

```bash
idf.py --version
python --version          # doit afficher 3.12.x dans le venv ESP-IDF
riscv32-esp-elf-gcc --version
```

## Structure `~/.espressif/`

```
~/.espressif/
├── python_env/           # Virtualenvs Python pour idf.py, esptool, etc.
├── tools/                # Chaînes de compilation, OpenOCD, esptool
├── espidf.constraints.v5.2.txt
└── dist/                 # Archives téléchargées par install.sh
```

Ces outils sont **partagés entre tous les projets ESP-IDF** de la machine — pas spécifiques à `relay-zigbee`.
