#include "device_info.h"
#include "esp_log.h"
#include <inttypes.h>

#define TAG "DEVICE_INFO"
const basic_device_info_t DEVICE_INFO = {
    .app_version = 0x0002,
    .stack_version = 0x0003,
    .hw_version = 0x0003,
    .manufacturer = {5, 'S', 'h', 'i', 'f', 't'},
    .model = {10, 'l', 'i', 'g', 'h', 't', 'O', 'n', 'O', 'f', 'f'},
    .date_code = {8, '2', '0', '2', '5', '0', '2', '5', '0'},
};

void add_basic_cluster_attributes(esp_zb_attribute_list_t *cluster) {
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_APPLICATION_VERSION_ID, &DEVICE_INFO.app_version);
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_STACK_VERSION_ID, &DEVICE_INFO.stack_version);
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_HW_VERSION_ID, &DEVICE_INFO.hw_version);
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_MANUFACTURER_NAME_ID, (void*)DEVICE_INFO.manufacturer);
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_MODEL_IDENTIFIER_ID, (void*)DEVICE_INFO.model);
    esp_zb_basic_cluster_add_attr(cluster, ESP_ZB_ZCL_ATTR_BASIC_DATE_CODE_ID, (void*)DEVICE_INFO.date_code);
    
    ESP_LOGI(TAG, "Basic cluster attributes added");
    ESP_LOGI(TAG, "App version: 0x%04" PRIx32, DEVICE_INFO.app_version);
    ESP_LOGI(TAG, "Stack version: 0x%04" PRIx32, DEVICE_INFO.stack_version);
    ESP_LOGI(TAG, "HW version: 0x%04" PRIx32, DEVICE_INFO.hw_version);
    ESP_LOGI(TAG, "Manufacturer: %.*s", DEVICE_INFO.manufacturer[0], &DEVICE_INFO.manufacturer[1]);
    ESP_LOGI(TAG, "Model: %.*s", DEVICE_INFO.model[0], &DEVICE_INFO.model[1]);
    ESP_LOGI(TAG, "Date code: %.*s", DEVICE_INFO.date_code[0], &DEVICE_INFO.date_code[1]);
}
