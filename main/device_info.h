#pragma once 

#include "esp_zigbee_core.h"

typedef struct {
    uint32_t app_version;
    uint32_t stack_version;
    uint32_t hw_version;
    uint8_t manufacturer[6];
    uint8_t model[13];
    uint8_t date_code[9];
} basic_device_info_t;

extern const basic_device_info_t DEVICE_INFO;

void add_basic_cluster_attributes(esp_zb_attribute_list_t *cluster);
