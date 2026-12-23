#include "espnow_link.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include "protocol.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <string.h>

static QueueHandle_t s_rx_q = nullptr;
static espnow_state_cb_t s_state_cb = nullptr;
static const uint8_t RECEIVER_MAC[6] = {0x4C, 0xC3, 0x82, 0xF2, 0xC0, 0x88};
static const uint8_t LIGHT_NODE_ID = 0;
static const uint8_t LIGHT_CHANNEL = 0;
static const uint8_t ESPNOW_WIFI_CHANNEL = 6;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
static void on_recv(const esp_now_recv_info_t *info, const uint8_t *data, int len)
{
  const uint8_t *src = info->src_addr;
#else
static void on_recv(const uint8_t *src, const uint8_t *data, int len)
{
#endif
  if (len != sizeof(Msg)) return;
  if (memcmp(src, RECEIVER_MAC, 6) != 0) return;  
  Msg message;
  memcpy(&message, data, sizeof(message));
  if (message.type != MSG_STATE ||
      message.nodeId != LIGHT_NODE_ID ||
      message.channel != LIGHT_CHANNEL ||
      message.value > 1) {
    return;
  }
  if (s_rx_q) xQueueSend(s_rx_q, &message, 0);
}

void espnow_link_set_state_callback(espnow_state_cb_t cb) { s_state_cb = cb; }

static bool s_ready = false;
static volatile bool s_status_new = false;
static volatile bool s_last_ok = false;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
static void on_sent(const wifi_tx_info_t *info, esp_now_send_status_t status)
#else
static void on_sent(const uint8_t *mac, esp_now_send_status_t status)
#endif
{
  s_last_ok = (status == ESP_NOW_SEND_SUCCESS);
  s_status_new = true;
}



bool espnow_link_init() {
  WiFi.mode(WIFI_STA);
  Serial.printf("[espnow] screen MAC = %s\n", WiFi.macAddress().c_str());
  WiFi.disconnect();
  esp_wifi_set_channel(ESPNOW_WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);

  uint8_t ch; wifi_second_chan_t sc;
  esp_wifi_get_channel(&ch, &sc);
  Serial.printf("[espnow] home channel = %u\n", ch);

  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_send_cb(on_sent);

  s_rx_q = xQueueCreate(8, sizeof(Msg));
  esp_now_register_recv_cb(on_recv);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, RECEIVER_MAC, 6);
  peer.channel = 0;  
  peer.encrypt = false;

  s_ready = (esp_now_add_peer(&peer) == ESP_OK);
  return s_ready;
}

bool espnow_link_send_relay(bool on) {
  if (!s_ready) return false;

  Msg message = {};
  message.type = MSG_SET;
  message.nodeId = LIGHT_NODE_ID;
  message.channel = LIGHT_CHANNEL;
  message.value = on ? 1 : 0;

  return esp_now_send(RECEIVER_MAC, (const uint8_t *)&message, sizeof(message)) == ESP_OK;
}

void espnow_link_poll() {
  static bool s_online = false;
  bool online = (WiFi.status() == WL_CONNECTED);
  if (online && !s_online) {
    WiFi.setSleep(false);
    Serial.printf("[espnow] WiFi up, channel = %d\n", (int)WiFi.channel());
  }
  s_online = online;

  if (s_status_new) {
    s_status_new = false;
    Serial.printf("[espnow] delivery %s\n", s_last_ok ? "OK" : "FAILED");
  }
  Msg message;
  while (s_rx_q && xQueueReceive(s_rx_q, &message, 0) == pdTRUE) {
    Serial.printf("[espnow] STATE from node: %u\n", message.value);
    if (s_state_cb) s_state_cb(message.value != 0);
  }
}