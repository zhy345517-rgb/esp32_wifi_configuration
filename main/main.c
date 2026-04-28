#include "esp_err.h"
#include "esp_log.h"

#include "wifi_portal.h"

static const char *TAG = "app_main";

void app_main(void)
{
	wifi_portal_config_t portal_cfg = WIFI_PORTAL_DEFAULT_CONFIG();
	portal_cfg.ap_ssid_prefix = "ESP32S3_WIFI";
	portal_cfg.max_connection = 4;
	portal_cfg.start_ntp_after_connected = true;

	esp_err_t err = wifi_portal_start(&portal_cfg);
	if (err != ESP_OK) {
		ESP_LOGE(TAG, "wifi_portal_start failed: %s", esp_err_to_name(err));
		return;
	}

	ESP_LOGI(TAG, "wifi manager started");
}
