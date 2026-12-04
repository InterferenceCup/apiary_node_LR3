# Компонент app_config: структура настроек + загрузка/сохранение в NVS.
idf_component_register(
    SRCS "app_config.c"
    INCLUDE_DIRS "."
    REQUIRES nvs_flash
    PRIV_REQUIRES config
)