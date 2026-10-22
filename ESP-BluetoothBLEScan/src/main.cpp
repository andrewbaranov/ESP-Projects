#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "BLE_SCAN";

/// Callback обработчик событий BLE GAP
static void gap_callback(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param)
{
    switch(event)
    {
        case ESP_GAP_BLE_SCAN_RESULT_EVT: {
            auto &res = param->scan_rst;

            if (res.search_evt == ESP_GAP_SEARCH_INQ_RES_EVT) {
                uint8_t name_len = 0;
                uint8_t *adv_name = esp_ble_resolve_adv_data(res.ble_adv, ESP_BLE_AD_TYPE_NAME_CMPL, &name_len);
                if (!adv_name) {
                    adv_name = esp_ble_resolve_adv_data(res.ble_adv, ESP_BLE_AD_TYPE_NAME_SHORT, &name_len);
                }

                char name[32] = {0}; // буфер для имени
                if (adv_name && name_len > 0) {
                    if (name_len > sizeof(name) - 1) name_len = sizeof(name) - 1;
                    memcpy(name, adv_name, name_len);
                    name[name_len] = '\0';
                    ESP_LOGI(TAG, "Device found: RSSI: %d, Address: %02x:%02x:%02x:%02x:%02x:%02x, Name: %s",
                        res.rssi,
                        res.bda[0], res.bda[1], res.bda[2],
                        res.bda[3], res.bda[4], res.bda[5],
                        name
                    );
                } else {
                    ESP_LOGI(TAG, "Device found: RSSI: %d, Address: %02x:%02x:%02x:%02x:%02x:%02x",
                        res.rssi,
                        res.bda[0], res.bda[1], res.bda[2],
                        res.bda[3], res.bda[4], res.bda[5]
                    );
                }
            }
            break;
        }

        default:
            break;
    }
}

extern "C" void app_main()
{
    ESP_LOGI(TAG, "Initializing BLE...");

    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_bt_controller_init(&bt_cfg));
    ESP_ERROR_CHECK(esp_bt_controller_enable(ESP_BT_MODE_BLE));

    ESP_ERROR_CHECK(esp_bluedroid_init());
    ESP_ERROR_CHECK(esp_bluedroid_enable());

    ESP_ERROR_CHECK(esp_ble_gap_register_callback(gap_callback));

    esp_ble_scan_params_t scan_params = {
        .scan_type              = BLE_SCAN_TYPE_ACTIVE,
        .own_addr_type          = BLE_ADDR_TYPE_PUBLIC,
        .scan_filter_policy     = BLE_SCAN_FILTER_ALLOW_ALL,
        .scan_interval          = 0x50,
        .scan_window            = 0x30,
        .scan_duplicate         = BLE_SCAN_DUPLICATE_DISABLE
    };

    ESP_ERROR_CHECK(esp_ble_gap_set_scan_params(&scan_params));

    while (true) {
        ESP_LOGI(TAG, "Starting BLE scan...");
        esp_ble_gap_start_scanning(5);
        vTaskDelay(pdMS_TO_TICKS(20000));
    }
}
