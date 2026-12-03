#include <Arduino.h>
#include "ui.h"

bool espnow_link_send_relay(bool on);

void on_relay_toggled(lv_event_t *e) {
  // Runs inside lv_timer_handler(), on the LVGL thread.
  lv_obj_t *btn = (lv_obj_t *)lv_event_get_target(e);

  // The button is checkable; the XML already toggled its state
  // (subject_toggle_event runs before this callback).
  bool on = lv_obj_has_state(btn, LV_STATE_CHECKED);

  // true only means "queued". The real result is reported by
  // espnow_link_poll() from loop().
  bool queued = espnow_link_send_relay(on);

  Serial.printf("[ui] relay -> %s (queued=%d)\n", on ? "ON" : "OFF", queued);
}