idf_component_register(
    SRCS "main.c" "network.c" 
    REQUIRES apiary_board sensors ui config esp_timer esp_system freertos esp_event esp_http_server esp_netif esp_wifi mqtt nvs_flash app_config app_console app_network_nvs app_update
    PRIV_REQUIRES config
)