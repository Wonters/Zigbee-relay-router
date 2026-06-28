# Zigbee — réseau et intégration

## Rôle de l'appareil

| Paramètre | Valeur |
| --------- | ------ |
| Rôle | **Router** (`ESP_ZB_DEVICE_TYPE_ROUTER`) |
| Config Kconfig | `CONFIG_ZB_ROUTER_ROLE=y`, `CONFIG_ZB_ZCZR=y` |
| Max children | 10 |
| Install code | Désactivé (`install_code_policy = 0`) |
| Canaux | Tous (`ESP_ZB_TRANSCEIVER_ALL_CHANNELS_MASK`) |

Un **Router** peut relayer le trafic Zigbee et accepter des enfants. C'est différent de l'exemple Espressif d'origine qui utilisait un **End Device**.

Pour repasser en End Device : `menuconfig` → désactiver Router, activer ED, et adapter `esp_zb_cfg_t` dans `esp_zb_light.c`.

## Identité sur le réseau

| Paramètre | Valeur |
| --------- | ------ |
| Endpoint | `12` |
| Profile | Home Automation (`0x0104`) |
| Device ID | On/Off Output |
| Cluster principal | On/Off (`0x0006`) |
| Attribut commandé | `on_off` (`0x0000`, type bool) |
| Fabricant (Basic) | `Shift` |
| Modèle (Basic) | `lightOnOff` |

## Commissioning (rejoindre un réseau)

Séquence au démarrage :

1. **ZDO Config Ready** — stack initialisée
2. **Device First Start** (usine) → `ESP_ZB_BDB_MODE_NETWORK_STEERING`
3. **Steering** — scan des réseaux, tentative de join
4. Si succès → log PAN ID, canal, short address + 4 clignotements
5. Si échec → retry steering après 1 seconde

Au **reboot** (déjà sur un réseau) :

1. Fermeture réseau local (`esp_zb_bdb_close_network()`)
2. Re-steering
3. 2 clignotements LED

En cas de **perte de lien** (`ESP_ZB_NWK_SIGNAL_NO_ACTIVE_LINKS_LEFT`) :

- Re-steering automatique

## Intégration Zigbee2MQTT

### Procédure

1. Coordinateur en **permit join** (Zigbee2MQTT : `permit_join: true`)
2. Alimenter ou reset l'ESP32-H2
3. L'appareil fait du network steering et rejoint le réseau
4. Il apparaît dans Z2M avec modèle `lightOnOff` / fabricant `Shift`
5. Contrôle on/off via le topic MQTT associé

### Si l'appareil ne rejoint pas

- Vérifier que permit join est actif
- `idf.py -p PORT erase-flash` puis re-flash (efface NVS Zigbee)
- Rapprocher l'appareil du coordinateur
- Vérifier les canaux Zigbee (l'appareil scanne tous les canaux 11–26)

### Si l'appareil était sur un autre réseau

Le steering ne rejoint pas automatiquement un autre PAN sans factory reset. Options :

```bash
idf.py -p PORT erase-flash
idf.py -p PORT flash
```

Ou laisser l'appareil en factory-new au premier boot.

## Logs utiles

```
I ESP_ZB_ON_OFF_LIGHT: Zigbee stack initialized
I ESP_ZB_ON_OFF_LIGHT: Start network steering
I ESP_ZB_ON_OFF_LIGHT: Joined network successfully (Extended PAN ID: ..., PAN ID: 0x...., Channel:.., Short Address: 0x....)
I ESP_ZB_ON_OFF_LIGHT: Received message: endpoint(12), cluster(0x6), attribute(0x0), data size(1)
I ESP_ZB_ON_OFF_LIGHT: Light sets to On
```

## Stockage réseau Zigbee

Les credentials réseau (PAN, clés, adresse) sont stockés dans les partitions `zb_storage` et `zb_fct` — voir [partitions-nvs.md](partitions-nvs.md).

C'est pourquoi un `erase-flash` est nécessaire pour « oublier » un réseau.

## Traces debug Zigbee

Dans `menuconfig` → **Component config → Zigbee** :

- `CONFIG_ZB_TRACE_LEVEL` — niveau de trace (-1 = off par défaut)
- `CONFIG_ZB_TRACE_MASK` — masque des modules

Activer les traces augmente fortement le volume de logs série.

## Références

- [ESP Zigbee SDK — commissioning](https://docs.espressif.com/projects/esp-zigbee-sdk/en/latest/esp32h2/developing_zigbee_products.html)
- [ZCL On/Off cluster](https://zigbeealliance.org/wp-content/uploads/2019/12/07-5123-06-zigbee-cluster-library-specification.pdf)
