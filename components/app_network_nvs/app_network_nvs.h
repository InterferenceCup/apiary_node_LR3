#pragma once
#include <stdbool.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "screen.h"  
 
void app_network_start(QueueHandle_t measurements);
esp_err_t app_network_publish_once(const measurement_t *data);
const char *app_network_setup_ssid(void);
const char *app_network_setup_password(void);
void app_network_provisioning_start(void);
esp_err_t app_network_connect_once(void);