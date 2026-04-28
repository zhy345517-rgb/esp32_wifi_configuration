#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    WIFI_PORTAL_STATUS_IDLE = 0,
    WIFI_PORTAL_STATUS_CONNECTING,
    WIFI_PORTAL_STATUS_CONNECTED,
    WIFI_PORTAL_STATUS_FAILED,
} wifi_portal_connect_status_t;

typedef struct {
    const char *ap_ssid_prefix;
    const char *ap_password;
    uint8_t ap_channel;
    uint8_t max_connection;
    bool start_ntp_after_connected;
} wifi_portal_config_t;

typedef struct {
    wifi_portal_connect_status_t status;
    char ap_ssid[33];
    char sta_ip[16];
    char fail_reason[64];
} wifi_portal_state_t;

#define WIFI_PORTAL_DEFAULT_CONFIG()                   \
    {                                                  \
        .ap_ssid_prefix = "ESP32_WIFI",               \
        .ap_password = NULL,                           \
        .ap_channel = 1,                               \
        .max_connection = 4,                           \
        .start_ntp_after_connected = true,             \
    }

esp_err_t wifi_portal_start(const wifi_portal_config_t *config);
esp_err_t wifi_portal_stop(void);
void wifi_portal_get_state(wifi_portal_state_t *state);
const char *wifi_portal_status_string(wifi_portal_connect_status_t status);

#ifdef __cplusplus
}
#endif
