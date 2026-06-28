# managed_components — d'où viennent ces libs ?

## Réponse courte

**Tu ne les as pas installées à la main.** Le dossier `managed_components/` est créé et rempli **automatiquement** par l'**IDF Component Manager** d'Espressif lors du premier `idf.py build` (ou `idf.py reconfigure`).

La seule action manuelle que tu as faite (ou devais faire) : déclarer les dépendances dans `main/idf_component.yml`.

## Comment ça marche

```
main/idf_component.yml          ← tu écris ça (manifeste)
        │
        ▼  idf.py build
IDF Component Manager
        │
        ├── Télécharge depuis le registry Espressif (HTTPS)
        ├── Clone depuis GitLab (SSH) pour light-blicker
        └── Écrit dans managed_components/
        │
        ▼
dependencies.lock               ← versions exactes figées
```

### Fichier source de vérité : `main/idf_component.yml`

```yaml
dependencies:
  espressif/esp-zboss-lib: "1.0.9"
  espressif/esp-zigbee-lib: "1.0.9"
  espressif/led_strip: "~2.0.0"
  light-blicker:
    git: git@gitlab.com:shift204308/esp32h2-components/light-blinker.git
    version: "main"
  idf:
    version: ">=5.0.0"
```

### Fichier de lock : `dependencies.lock`

Généré automatiquement. Contient les versions exactes et les hash de chaque composant. **À committer** pour reproduire le même build sur une autre machine.

État actuel (extrait) :

| Composant | Version | Source |
| --------- | ------- | ------ |
| `espressif/esp-zboss-lib` | 1.0.9 | [components.espressif.com](https://components.espressif.com/) |
| `espressif/esp-zigbee-lib` | 1.0.9 | [components.espressif.com](https://components.espressif.com/) |
| `espressif/led_strip` | 2.0.0 | [components.espressif.com](https://components.espressif.com/) |
| `light-blicker` | commit `f1ea834` | GitLab Shift (SSH) |
| `idf` | 5.2.1 | ESP-IDF installé localement |

## Contenu de `managed_components/`

```
managed_components/
├── espressif__esp-zboss-lib/     # Stack Zigbee bas niveau (ZBOSS)
├── espressif__esp-zigbee-lib/    # API Zigbee haut niveau (ZCL, HA, commissioning)
├── espressif__led_strip/         # Driver LED WS2812 via RMT
└── light-blicker/                # Composant maison Shift (clignotements)
```

Le préfixe `espressif__` est ajouté automatiquement par le Component Manager pour les libs du registry.

## Rôle de chaque lib

### `espressif/esp-zboss-lib`

- Stack radio **ZBOSS** (Zigbee PRO)
- Binaires précompilés pour chaque cible (dont ESP32-H2)
- Repo : [github.com/espressif/esp-zboss-lib](https://github.com/espressif/esp-zboss-lib)

### `espressif/esp-zigbee-lib`

- Couche API au-dessus de ZBOSS
- Headers utilisés dans le projet : `esp_zigbee_core.h`, `ha/esp_zigbee_ha_standard.h`, clusters ZCL
- Repo : [github.com/espressif/esp-zigbee-sdk](https://github.com/espressif/esp-zigbee-sdk)

### `espressif/led_strip`

- Driver pour bandeaux LED adressables (WS2812, SK6812…)
- Utilisé par `main/light_driver.c` via RMT
- Repo : [idf-extra-components/led_strip](https://github.com/espressif/idf-extra-components/tree/master/led_strip)

### `light-blicker` (composant Shift)

- Repo : `git@gitlab.com:shift204308/esp32h2-components/light-blinker.git`
- Fait clignoter la LED via `start_blinking(n)` — appelé depuis `esp_zb_light.c`
- Dépend de `light_driver.h` (couplage : le blinker pilote la même LED que Zigbee)
- **Nécessite une clé SSH** configurée pour GitLab

## Commandes utiles

### Télécharger / mettre à jour les composants

```bash
idf.py reconfigure
# ou simplement
idf.py build
```

### Forcer le re-téléchargement

```bash
rm -rf managed_components
idf.py fullclean
idf.py build
```

### Mettre à jour une version

1. Modifier `main/idf_component.yml` (ex. `"1.0.10"`)
2. Supprimer `managed_components/` et `dependencies.lock`
3. `idf.py build` — un nouveau `dependencies.lock` sera généré

### Ajouter une nouvelle dépendance

1. Ajouter une entrée dans `main/idf_component.yml`
2. `idf.py build`
3. Committer `idf_component.yml` + `dependencies.lock`

## Faut-il committer `managed_components/` ?

**Non, en général.** C'est un dossier généré, recréé au build. Ce qui compte :

- ✅ `main/idf_component.yml` — ce que tu veux
- ✅ `dependencies.lock` — ce que tu as obtenu
- ❌ `managed_components/` — cache local (actuellement non suivi par Git)

Si tu veux des builds hors-ligne sans accès réseau, tu peux committer `managed_components/`, mais ce n'est pas la pratique recommandée par Espressif.

## Dépannage

| Problème | Solution |
| -------- | -------- |
| `Failed to resolve component 'light-blicker'` | Vérifier l'accès SSH à GitLab : `ssh -T git@gitlab.com` |
| Composant introuvable sur le registry | Vérifier la connexion internet, la version dans `idf_component.yml` |
| Build utilise une vieille version | `rm -rf managed_components dependencies.lock && idf.py build` |
| Hash mismatch | Ne pas modifier manuellement les fichiers dans `managed_components/` |

## Références

- [IDF Component Manager — doc officielle](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/tools/idf-component-manager.html)
- [Registry des composants Espressif](https://components.espressif.com/)
