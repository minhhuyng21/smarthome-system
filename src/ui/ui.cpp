#include "ui.h"
#include "lvgl_pro/esp32_screen.h"
#include "espnow-link/light_model.h"

static bool s_syncing_light_state = false;

static void on_light1_state_changed(lv_observer_t *, lv_subject_t *subject) {
  if (s_syncing_light_state) return;
  light_set(0, lv_subject_get_int(subject) != 0);
}

void ui_bind_controls(void) {
  s_syncing_light_state = true;
  lv_subject_set_int(subject_light1_on, light_get(0));   // đúng trạng thái thật lúc boot
  lv_subject_set_int(subject_light2_on, 0);             // chưa có relay
  lv_subject_add_observer(subject_light1_on, on_light1_state_changed, nullptr);
  s_syncing_light_state = false;
}

void ui_set_light(uint8_t id, bool on) {
  if (id != 0) return;

  s_syncing_light_state = true;
  lv_subject_set_int(subject_light1_on, on);
  s_syncing_light_state = false;
}

void ui_set_hk_state(int state) {
  if (subject_hk_state == NULL) return;   // UI not created yet (homekit_begin runs first)
  lv_subject_set_int(subject_hk_state, state);
}

void ui_set_hk_info(const char *code, const char *qr) {
  if (subject_hk_code == NULL || subject_hk_qr == NULL) return;   // UI not created yet
  lv_subject_set_string(subject_hk_code, code);
  lv_subject_set_string(subject_hk_qr, qr);
}

