#include <esp_bt.h>
#include <stdio.h>
#include <syscfg/syscfg.h>

extern "C" esp_err_t tb_bt_controller_init_default()
{
    esp_bt_controller_config_t config = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
#if CONFIG_IDF_TARGET_ESP32
    config.mode = ESP_BT_MODE_BLE;
    config.ble_max_conn = CONFIG_BT_NIMBLE_MAX_CONNECTIONS;
#elif CONFIG_IDF_TARGET_ESP32C3
    config.ble_max_act = MYNEWT_VAL(BLE_MAX_CONNECTIONS)
                         + MYNEWT_VAL(BLE_ROLE_BROADCASTER)
                         + MYNEWT_VAL(BLE_ROLE_OBSERVER);
#elif CONFIG_IDF_TARGET_ESP32S3
    (void)config;
#else
    config.nimble_max_connections = CONFIG_BT_NIMBLE_MAX_CONNECTIONS;
#endif

#if CONFIG_IDF_TARGET_ESP32C3 || CONFIG_IDF_TARGET_ESP32S3
    printf("[BLE] controller config size=%u ble_max_act=%u\n",
           (unsigned)sizeof(config), (unsigned)config.ble_max_act);
#endif
    return esp_bt_controller_init(&config);
}
