#include "messages.h"

#include <cstring>

#include <cJSON.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>

#include "board_caps.h"
#include "display.h"
#include "handlers.h"
#include "ntp.h"
#include "nvs_settings.h"
#include "sockets.h"
#include "version.h"
#include "wifi.h"

namespace {

const char* TAG = "messages";

constexpr int WEBSOCKET_PROTOCOL_VERSION = 1;

}  // namespace

esp_err_t msg_send_client_info_now() {
  esp_err_t ret = ESP_OK;
  uint8_t mac[6];
  auto cfg = config_get();

  cJSON* root = cJSON_CreateObject();
  if (!root) return ESP_ERR_NO_MEM;

  cJSON* ci = cJSON_AddObjectToObject(root, "client_info");
  if (!ci) {
    cJSON_Delete(root);
    return ESP_FAIL;
  }

  cJSON_AddStringToObject(ci, "firmware_version", FIRMWARE_VERSION);
  cJSON_AddStringToObject(ci, "firmware_type", "ESP32");
  cJSON_AddStringToObject(ci, "board", BOARD_MODEL_NAME);
  cJSON_AddNumberToObject(ci, "protocol_version", WEBSOCKET_PROTOCOL_VERSION);

  if (wifi_get_mac(mac) == 0) {
    char mac_str[18];
    snprintf(mac_str, sizeof(mac_str), "%02x:%02x:%02x:%02x:%02x:%02x",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    cJSON_AddStringToObject(ci, "mac", mac_str);
  } else {
    ESP_LOGW(TAG,
             "Failed to get MAC address; sending client info without MAC.");
  }

  char active_ssid[MAX_SSID_LEN + 1] = {0};
  wifi_get_ssid_str(active_ssid, sizeof(active_ssid));
  cJSON_AddStringToObject(ci, "ssid", active_ssid);
  cJSON_AddStringToObject(ci, "hostname", cfg.hostname);
  cJSON_AddStringToObject(ci, "syslog_addr", cfg.syslog_addr);
  char ntp_server[NTP_SERVER_MAX_LEN];
  ntp_get_server(ntp_server, sizeof(ntp_server));
  cJSON_AddStringToObject(ci, "sntp_server", ntp_server);
  cJSON_AddStringToObject(ci, "image_url", cfg.image_url);
  if (cfg.api_key[0] != '\0') {
    cJSON_AddBoolToObject(ci, "has_api_key", true);
  }
  cJSON_AddBoolToObject(ci, "swap_colors", cfg.swap_colors);
  cJSON_AddStringToObject(ci, "color_order",
                          display_get_panel_bgr() ? "bgr" : "rgb");
  cJSON_AddBoolToObject(ci, "clock_8mhz", display_get_clock_mhz() == 8);
  cJSON_AddNumberToObject(ci, "wifi_power_save", cfg.wifi_power_save);
  cJSON_AddBoolToObject(ci, "skip_display_version",
                        cfg.skip_display_version);
  cJSON_AddBoolToObject(ci, "skip_boot_animation",
                        cfg.skip_boot_animation);
  cJSON_AddBoolToObject(ci, "ap_mode", cfg.ap_mode);
  cJSON_AddBoolToObject(ci, "prefer_ipv6", cfg.prefer_ipv6);
  cJSON_AddBoolToObject(ci, "disable_touch", cfg.disable_touch);
  cJSON_AddBoolToObject(ci, "touch_beep", cfg.touch_beep);

  char* json_str = cJSON_PrintUnformatted(root);
  if (json_str) {
    ESP_LOGI(TAG, "Sending client info: %s", json_str);
    int sent = sockets_send_text(json_str, strlen(json_str),
                                 pdMS_TO_TICKS(5000));
    if (sent < 0) {
      ESP_LOGE(TAG, "Failed to send client info: %d", sent);
      ret = ESP_FAIL;
    }
    free(json_str);
  } else {
    ret = ESP_ERR_NO_MEM;
  }

  cJSON_Delete(root);
  return ret;
}

esp_err_t msg_send_client_info() { return handlers_request_client_info(); }
