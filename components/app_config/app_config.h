#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

typedef struct {
    char     role[8];          
    uint16_t addr;             
    uint32_t interval_s;       

    char     wifi_ssid[33];    
    char     wifi_pass[65];    
    char     mqtt_host[128];   
    uint16_t mqtt_port;        

    float    cal_tare;         
    float    cal_scale;        
    float    swarm_thr;        
} app_config_t;


extern app_config_t g_config;

void config_defaults(void);

esp_err_t config_load(void);
esp_err_t config_save(void);