#pragma once
#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_bind_controls(void);
void ui_set_light(uint8_t id, bool on);
void ui_set_hk_state(int state);
void ui_set_hk_info(const char *code, const char *qr);
#ifdef __cplusplus
}
#endif