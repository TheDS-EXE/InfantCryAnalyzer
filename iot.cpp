#include "iot.h"
#include "config.h"

#if ENABLE_IOT
#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"

static volatile bool     sCry    = false;
static volatile float    sScore  = 0.0f;
static volatile uint32_t sEvents = 0;

static void iotTask(void*) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  bool wasConnected = false;
  uint32_t last = 0;
  bool first = true;

  for (;;) {
    if (WiFi.status() != WL_CONNECTED) {
      wasConnected = false;
      vTaskDelay(pdMS_TO_TICKS(500));
      continue;
    }
    if (!wasConnected) {
      wasConnected = true;
      Serial.print("[iot] Wi-Fi connected, IP ");
      Serial.println(WiFi.localIP());
    }
    if (first || millis() - last >= IOT_INTERVAL_MS) {
      first = false;
      last = millis();
      String url = String("http://api.thingspeak.com/update?api_key=") + THINGSPEAK_API_KEY +
                   "&field1=" + String(sCry ? 1 : 0) +
                   "&field2=" + String((int)(sScore * 100)) +
                   "&field3=" + String((unsigned long)sEvents);
      HTTPClient http;
      http.setTimeout(4000);
      http.begin(url);
      int code = http.GET();
      Serial.printf("[iot] ThingSpeak HTTP %d\n", code);
      http.end();
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void iotBegin() { xTaskCreatePinnedToCore(iotTask, "iot", 8192, NULL, 1, NULL, 0); }
void iotUpdateStatus(bool cryNow, float score) { sCry = cryNow; sScore = score; }
void iotCountEvent() { sEvents = sEvents + 1; }

#else
void iotBegin() {}
void iotUpdateStatus(bool, float) {}
void iotCountEvent() {}
#endif
