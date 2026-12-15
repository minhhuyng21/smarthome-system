#include "ui.h"
#include "lvgl_pro/esp32_screen.h"
#include "espnow-link/light_model.h"

static bool s_syncing_light_state = false;

static void on_living_state_changed(lv_observer_t *, lv_subject_t *subject) {
  if (s_syncing_light_state) return;
  light_set(0, lv_subject_get_int(subject) != 0);
}

void ui_bind_controls(void) {
  s_syncing_light_state = true;
  lv_subject_add_observer(subject_living_on, on_living_state_changed, nullptr);
  s_syncing_light_state = false;
}

void ui_set_light(uint8_t id, bool on) {
  if (id != 0) return;

  s_syncing_light_state = true;
  lv_subject_set_int(subject_living_on, on);
  s_syncing_light_state = false;
}