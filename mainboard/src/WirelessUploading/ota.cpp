#include <WiFi.h>
#include <ArduinoOTA.h>
#include <Update.h>
#include "esp_ota_ops.h"
#include "ota.h"
#include "radio.h"

const char* AP_SSID      = IS_TRANSMITTER ? "superbike-tx" : "superbike-rx";
const char* OTA_HOSTNAME = IS_TRANSMITTER ? "radio-tx"     : "radio-rx";
const char* OTA_PASSWORD = "change-me-too";   // must match --auth in platformio.ini


static bool firmwareConfirmed = false;
static unsigned long otaBootTime = 0;

static void markFirmwareHealthy() {
  if (firmwareConfirmed) return;
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state;
  if (esp_ota_get_state_partition(running, &state) == ESP_OK &&
      state == ESP_OTA_IMG_PENDING_VERIFY) {
    esp_ota_mark_app_valid_cancel_rollback();
    Serial.println("[OTA] New firmware marked valid");
  }
  firmwareConfirmed = true;
}

static bool bikeIsSafeForUpdate() {
  return true;   // TODO: real CAN-derived state
}

void otaBegin() {
  Serial.printf("Running from partition: %s\n",
                esp_ota_get_running_partition()->label);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, NULL, 6);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.setSleep(false);
  Serial.printf("AP up: %s  IP: %s\n", AP_SSID,
                WiFi.softAPIP().toString().c_str());

  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([]() {
    if (!bikeIsSafeForUpdate()) {
      Serial.println("[OTA] Refused: bike not in safe state");
      Update.abort();   // end()/begin() would NOT stop it: the upload is already running
      return;
    }
    Serial.println("[OTA] Update starting");
  });
  ArduinoOTA.onProgress([](unsigned int done, unsigned int total) {
    Serial.printf("[OTA] %u%%\r", done * 100 / total);
  });
  ArduinoOTA.onEnd([]() { Serial.println("\n[OTA] Done, rebooting"); });
  ArduinoOTA.onError([](ota_error_t err) { Serial.printf("[OTA] Error %u\n", err); });
  ArduinoOTA.begin();

  otaBootTime = millis();
}

void otaLoop() {
  ArduinoOTA.handle();
  if (!firmwareConfirmed && millis() - otaBootTime > 10000) {
    markFirmwareHealthy();
  }
}
