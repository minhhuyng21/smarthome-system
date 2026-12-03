#include "espnow_link.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include "protocol.h"

// Must equal WIFI_CHANNEL in the receiver.
static const uint8_t ESPNOW_CHANNEL = 6;

static const uint8_t RECEIVER_MAC[6] = {0x4C, 0xC3, 0x82, 0xF2, 0xC0, 0x88};

static bool s_ready = false;
static volatile bool s_status_new = false;
static volatile bool s_last_ok = false;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
static void on_sent(const wifi_tx_info_t *info, esp_now_send_status_t status)
#else
static void on_sent(const uint8_t *mac, esp_now_send_status_t status)
#endif
{
  // Runs in the WiFi task: keep it tiny and never call lv_* here.
  s_last_ok = (status == ESP_NOW_SEND_SUCCESS);
  s_status_new = true;
}

bool espnow_link_init() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

  uint8_t ch; wifi_second_chan_t sc;
  esp_wifi_get_channel(&ch, &sc);
  Serial.printf("[espnow] home channel = %u\n", ch);

  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_send_cb(on_sent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, RECEIVER_MAC, 6);
  peer.channel = ESPNOW_CHANNEL;
  peer.encrypt = false;

  s_ready = (esp_now_add_peer(&peer) == ESP_OK);
  return s_ready;
}

bool espnow_link_send_relay(bool on) {
  if (!s_ready) return false;

  relay_cmd_t cmd = {};
  cmd.state = on ? 1 : 0;

  return esp_now_send(RECEIVER_MAC, (const uint8_t *)&cmd, sizeof(cmd)) == ESP_OK;
}

void espnow_link_poll() {
  if (s_status_new) {
    s_status_new = false;
    Serial.printf("[espnow] delivery %s\n", s_last_ok ? "OK" : "FAILED");
  }
}