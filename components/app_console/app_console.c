#include "esp_console.h"
#include "argtable3/argtable3.h"
#include "app_config.h"
#include "esp_https_ota.h"
#include "app_network_nvs.h"
#include <stdio.h>

static struct { struct arg_str *url; struct arg_end *end; } ota_args;

static int cmd_show(int argc, char **argv)
{
    printf("role=%s addr=0x%02X interval=%lu\n",
           g_config.role, g_config.addr, (unsigned long)g_config.interval_s);
    printf("wifi_ssid=%s mqtt=%s:%u\n",
           g_config.wifi_ssid, g_config.mqtt_host, g_config.mqtt_port);
    printf("cal_tare=%.2f cal_scale=%.3f swarm_thr=%.3f\n",
           g_config.cal_tare, g_config.cal_scale, g_config.swarm_thr);
    return 0;   
}

static int cmd_save(int argc, char **argv)
{
    esp_err_t r = config_save();
    printf(r == ESP_OK ? "saved\n" : "save failed: %s\n", esp_err_to_name(r));
    return r == ESP_OK ? 0 : 1;
}


static struct { struct arg_int *s; struct arg_end *end; } interval_args;

static int cmd_interval(int argc, char **argv)
{
    int nerrors = arg_parse(argc, argv, (void **)&interval_args);
    if (nerrors) {
        arg_print_errors(stdout, interval_args.end, "interval");
        return 1;
    }
    g_config.interval_s = (uint32_t)interval_args.s->ival[0];
    printf("interval=%lu (use 'save' to persist)\n",
           (unsigned long)g_config.interval_s);
    return 0;
}


static struct { struct arg_dbl *tare; struct arg_dbl *scale; struct arg_end *end; } cal_args;

static int cmd_cal(int argc, char **argv)
{
    int nerrors = arg_parse(argc, argv, (void **)&cal_args);
    if (nerrors) {
        arg_print_errors(stdout, cal_args.end, "cal");
        return 1;
    }
    g_config.cal_tare  = (float)cal_args.tare->dval[0];
    g_config.cal_scale = (float)cal_args.scale->dval[0];
    printf("cal_tare=%.2f cal_scale=%.3f (use 'save')\n",
           g_config.cal_tare, g_config.cal_scale);
    return 0;
}


static int cmd_ota(int argc, char **argv)
{
    int nerrors = arg_parse(argc, argv, (void **)&ota_args);
    if (nerrors) {
        arg_print_errors(stdout, ota_args.end, "ota");
        return 1;
    }
    const char *url = ota_args.url->sval[0];

    esp_err_t err = app_network_connect_once();
    if (err != ESP_OK) {
        printf("Wi-Fi connect failed: %s\n", esp_err_to_name(err));
        return 1;
    }

    printf("Starting OTA from: %s\n", url);
    esp_http_client_config_t http_cfg = { .url = url, .timeout_ms = 15000 };
    esp_https_ota_config_t ota_cfg = { .http_config = &http_cfg };
    err = esp_https_ota(&ota_cfg);
    if (err == ESP_OK) {
        printf("OTA success, restarting...\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
        esp_restart();
    } else {
        printf("OTA failed: %s\n", esp_err_to_name(err));
    }
    return err == ESP_OK ? 0 : 1;
}


void console_start(void)
{
    esp_console_repl_t *repl = NULL;
    esp_console_repl_config_t repl_cfg = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    esp_console_dev_uart_config_t uart_cfg = ESP_CONSOLE_DEV_UART_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_console_new_repl_uart(&uart_cfg, &repl_cfg, &repl));

    esp_console_cmd_t c;

    // Регистрация простых команд без аргументов.
    c = (esp_console_cmd_t){ .command = "show", .help = "Show config", .func = cmd_show };
    esp_console_cmd_register(&c);
    c = (esp_console_cmd_t){ .command = "save", .help = "Save config to NVS", .func = cmd_save };
    esp_console_cmd_register(&c);

    // interval <sec>
    interval_args.s = arg_int1("s", NULL, "<sec>", "interval in seconds");
    interval_args.end = arg_end(1);
    c = (esp_console_cmd_t){ .command = "interval", .help = "Set interval",
                             .func = cmd_interval, .argtable = &interval_args };
    esp_console_cmd_register(&c);

    // cal <tare> <scale>
    cal_args.tare = arg_dbl1(NULL, NULL, "<tare>", "tare");
    cal_args.scale = arg_dbl1(NULL, NULL, "<scale>", "counts per gram");
    cal_args.end = arg_end(1);
    c = (esp_console_cmd_t){ .command = "cal", .help = "Set calibration",
                             .func = cmd_cal, .argtable = &cal_args };
    esp_console_cmd_register(&c);

    ota_args.url = arg_str1(NULL, NULL, "<url>", "firmware URL");
    ota_args.end = arg_end(1);
    c = (esp_console_cmd_t){ .command="ota", .help="Start OTA from URL",
                            .func=cmd_ota, .argtable=&ota_args };
    esp_console_cmd_register(&c);

    // Запуск REPL: теперь команды принимаются из serial-монитора.
    ESP_ERROR_CHECK(esp_console_start_repl(repl));
}
