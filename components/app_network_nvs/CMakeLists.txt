# Компонент app_network_nvs: сеть (Wi-Fi/MQTT), читающая настройки
# из g_config (app_config) вместо отдельного network_config_t.
idf_component_register(
    SRCS "app_network_nvs.c"
    INCLUDE_DIRS "."
    REQUIRES app_config
             apiary_board
             ui
             esp_wifi
             esp_event
             esp_netif
             mqtt
             esp_http_server
             nvs_flash
)