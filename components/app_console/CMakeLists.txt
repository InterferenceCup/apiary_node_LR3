# Компонент app_console: REPL и команды show/save/interval/cal.
idf_component_register(
    SRCS "app_console.c"
    INCLUDE_DIRS "."
    REQUIRES app_config console
    PRIV_REQUIRES esp_https_ota app_network_nvs bootloader_support
)