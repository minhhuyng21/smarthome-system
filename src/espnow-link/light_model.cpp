#include "light_model.h"
#include "../ui/ui.h"        // ui_set_light()
#include "homekit.h"   // homekit_set_state()

// ESP-NOW API declarations (the module header is unavailable to this file).
void espnow_link_set_state_callback(void (*callback)(bool));
void espnow_link_send_relay(bool on);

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
}

// SU THAT: cap nhat model, roi bao cho giao dien va Apple Home.
void light_apply_state(uint8_t id, bool on) {
  if (id >= LIGHT_COUNT) return;
  s_on[id] = on;
  ui_set_light(id, on);
  homekit_set_state(id, on);
}

bool light_get(uint8_t id) {
  return id < LIGHT_COUNT ? s_on[id] : false;
}
