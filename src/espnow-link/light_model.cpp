#include "light_model.h"
#include "../ui/ui.h"        // ui_set_light()
#include "homekit.h"   // homekit_set_state()
#include "espnow_link.h"
#include <Arduino.h>   // millis()

static constexpr uint32_t ACK_TIMEOUT_MS = 1000;
static bool s_pending[LIGHT_COUNT] = {false};   // đang chờ node trả STATE
static uint32_t s_sent_at[LIGHT_COUNT] = {0};

static bool s_on[LIGHT_COUNT] = {false};


static void on_node_state(bool on) {
  light_apply_state(0, on);
}

void light_model_init() {
  espnow_link_set_state_callback(on_node_state);
}

void light_set(uint8_t id, bool on) {
  if (id >= LIGHT_COUNT) return;
  if (id == 0) espnow_link_send_relay(on);
  s_pending[id] = true;          
  s_sent_at[id] = millis();
}

void light_apply_state(uint8_t id, bool on) {
  if (id >= LIGHT_COUNT) return;
  s_pending[id] = false;
  s_on[id] = on;
  ui_set_light(id, on);
  homekit_set_state(id, on);
}

void light_poll() {
  for (uint8_t id = 0; id < LIGHT_COUNT; id++) {
    if (s_pending[id] && millis() - s_sent_at[id] > ACK_TIMEOUT_MS) {
      s_pending[id] = false;
      Serial.printf("[light] %u: no reply, revert\n", id);
      ui_set_light(id, s_on[id]);
      homekit_set_state(id, s_on[id]);
    }
  }
}

bool light_get(uint8_t id) {
  return id < LIGHT_COUNT ? s_on[id] : false;
}
