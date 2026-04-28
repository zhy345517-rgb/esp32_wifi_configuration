#include "ntp_time.h"

#include <time.h>

#include "esp_log.h"
#include "esp_sntp.h"

static const char *TAG = "ntp_time";

static bool s_time_synced = false;
static bool s_initialized = false;

static void time_sync_notification_cb(struct timeval *tv)
{
    (void)tv;
    s_time_synced = true;
    ESP_LOGI(TAG, "time sync completed");
}

void ntp_time_init(void)
{
    if (s_initialized) {
        return;
    }

    setenv("TZ", "CST-8", 1);
    tzset();

    esp_sntp_setoperatingmode(SNTP_OPMODE_POLL);
    esp_sntp_setservername(0, "ntp.aliyun.com");
    esp_sntp_set_sync_mode(SNTP_SYNC_MODE_IMMED);
    sntp_set_time_sync_notification_cb(time_sync_notification_cb);
    esp_sntp_init();

    s_initialized = true;
    ESP_LOGI(TAG, "sntp started");
}

bool ntp_time_is_synced(void)
{
    return s_time_synced;
}

bool ntp_time_get_str(char *buf, size_t buf_size)
{
    if (buf == NULL || buf_size < 20 || !s_time_synced) {
        return false;
    }

    time_t now = time(NULL);
    struct tm timeinfo;
    localtime_r(&now, &timeinfo);
    return strftime(buf, buf_size, "%Y-%m-%d %H:%M:%S", &timeinfo) > 0;
}
