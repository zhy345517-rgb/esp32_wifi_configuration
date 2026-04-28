idf_component_register(SRCS "wifi_portal.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_event esp_http_server esp_netif esp_wifi nvs_flash dns_server ntp_time lwip
                       EMBED_FILES "index.html")
