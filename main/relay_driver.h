/*
 * SPDX-FileCopyrightText: 2024 Shift
 *
 * SPDX-License-Identifier: LicenseRef-Included
 *
 * Pilote relais SRD-05VDC-SL-C sur module 1 canal (ex. HW-307).
 *
 * Câblage module :
 *   VCC → 5 V (bobine SRD-05VDC, obligatoire)
 *   GND → masse commune avec l'ESP32-H2
 *   IN  → CONFIG_RELAY_GPIO (open-drain, pas de 5 V sur le GPIO ESP)
 *
 * Contacts de puissance (charge OFF au repos, câblage typique) :
 *   Phase réseau → COM
 *   Charge (L)   → NO
 *   NC           → libre
 *
 * Logique IN (module actif LOW + pull-up interne vers VCC 5 V) :
 *   IN à GND (0 V)     → bobine ON  → COM relié à NO, LED verte allumée
 *   IN flottant (~5 V) → bobine OFF → COM relié à NC
 *
 * Le push-pull 3,3 V ne suffit pas pour couper le relais : il faut relâcher IN
 * (open-drain HIGH = haute impédance) pour laisser le pull-up du module monter IN à 5 V.
 */

#pragma once

#include <stdbool.h>

#define RELAY_DEFAULT_ON  true
#define RELAY_DEFAULT_OFF false

#define CONFIG_RELAY_GPIO 10

/* Open-drain : ON = tirer IN à GND, OFF = relâcher IN (pull-up 5 V du module). */
#define CONFIG_RELAY_ON_LEVEL 0
#define CONFIG_RELAY_OFF_LEVEL 1

/**
 * @brief Commande bobine relais (niveau maintenu via open-drain).
 *
 * @param power true pour activer, false pour couper
 */
void relay_driver_set_power(bool power);

/**
 * @brief Init GPIO en sortie open-drain (GPIO_MODE_OUTPUT_OD).
 *
 * Pas de pull-up ESP : le module fournit déjà le pull-up vers 5 V sur IN.
 *
 * @param power état initial supposé au boot
 */
void relay_driver_init(bool power);
