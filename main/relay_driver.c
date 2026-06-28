/*
 * SPDX-FileCopyrightText: 2024 Shift
 *
 * SPDX-License-Identifier: LicenseRef-Included
 */

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "relay_driver.h"

static const char *TAG = "RELAY_DRIVER";

static int relay_gpio_level(bool power)
{
    return power ? CONFIG_RELAY_ON_LEVEL : CONFIG_RELAY_OFF_LEVEL;
}

void relay_driver_set_power(bool power)
{
    int level = relay_gpio_level(power);
    ESP_ERROR_CHECK(gpio_set_level(CONFIG_RELAY_GPIO, level));
    ESP_LOGI(TAG, "Relay sets to %s (open-drain %s)", power ? "On" : "Off",
             level ? "released" : "low");
}

void relay_driver_init(bool power)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << CONFIG_RELAY_GPIO,
        /* Open-drain requis : OFF = relâcher IN, pas pousser à 3,3 V. */
        .mode = GPIO_MODE_OUTPUT_OD,
        /* Pull-up externe sur le module relais (IN → 5 V via résistance). */
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));
    relay_driver_set_power(power);
}
