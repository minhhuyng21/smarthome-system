#include "light_model.h"
#include "../ui/ui.h"        // ui_set_light()
#include "homekit.h"   // homekit_set_state()
#include "espnow_link.h"
#include <Arduino.h>   // millis()

static constexpr uint32_t ACK_TIMEOUT_MS = 1000;
static bool s_pending[LIGHT_COUNT] = {false};   // đang chờ node trả STATE
static uint32_t s_sent_at[LIGHT_COUNT] = {0};

// Trang thai den ma man hinh TIN LA THAT (da duoc node xac nhan).
// Mat dien / khoi dong lai -> tat.
static bool s_on[LIGHT_COUNT] = {false};

// Node bao trang thai ve (goi tu espnow_link_poll(), tuc la trong loop()).
// Hien chi co 1 node, 1 relay -> la den so 0.
static void on_node_state(bool on) {
  light_apply_state(0, on);
}

void light_model_init() {
  espnow_link_set_state_callback(on_node_state);
}

// YEU CAU: chi gui lenh di. KHONG doi s_on, KHONG doi giao dien o day.
// Giao dien chi doi khi node tra STATE ve.
void light_set(uint8_t id, bool on) {
  if (id >= LIGHT_COUNT) return;
  if (id == 0) espnow_link_send_relay(on);
  s_pending[id] = true;          // gửi lỗi cũng chờ timeout rồi hoàn tác
  s_sent_at[id] = millis();
}

// SU THAT: cap nhat model, roi bao cho giao dien va Apple Home.
void light_apply_state(uint8_t id, bool on) {
  if (id >= LIGHT_COUNT) return;
  s_pending[id] = false;
  s_on[id] = on;
  ui_set_light(id, on);
  homekit_set_state(id, on);
}

// Node không trả lời: kéo UI và Apple Home về trạng thái thật gần nhất.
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
