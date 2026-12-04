#include "app_config.h"
#include "node_config.h"   
#include "nvs.h"
#include <string.h>


app_config_t g_config;


void config_defaults(void)
{
    memset(&g_config, 0, sizeof(g_config));

    strncpy(g_config.role, "LEAF", sizeof(g_config.role) - 1);
    g_config.addr = NODE_ADDRESS;

    g_config.interval_s = 60;

    g_config.mqtt_port = 1883;

    g_config.cal_tare  = SCALE_TARE;
    g_config.cal_scale = SCALE_COUNTS_PER_GRAM;

    g_config.swarm_thr = 0.0f;

}
esp_err_t config_load(void)
{
    config_defaults();   

    nvs_handle_t h;
    esp_err_t r = nvs_open("lab2", NVS_READONLY, &h);
    if (r != ESP_OK) {
        return r;        }

    size_t len = sizeof(g_config);
    r = nvs_get_blob(h, "appcfg", &g_config, &len);
    nvs_close(h);

    return (r == ESP_OK && len == sizeof(g_config)) ? ESP_OK : ESP_ERR_NOT_FOUND;
}


esp_err_t config_save(void)
{
    nvs_handle_t h;
    esp_err_t r = nvs_open("lab2", NVS_READWRITE, &h);
    if (r != ESP_OK) {
        return r;
    }

    r = nvs_set_blob(h, "appcfg", &g_config, sizeof(g_config));
    if (r == ESP_OK) {
            r = nvs_commit(h);
    }
    nvs_close(h);
    return r;
}