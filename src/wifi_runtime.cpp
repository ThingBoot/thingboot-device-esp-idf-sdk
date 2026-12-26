#include <esp_wifi.h>

esp_err_t tb_wifi_init_default()
{
    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    return esp_wifi_init(&config);
}
