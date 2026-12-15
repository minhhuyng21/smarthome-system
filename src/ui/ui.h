#pragma once
#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

void ui_bind_controls(void);
void ui_set_light(uint8_t id, bool on);

#ifdef __cplusplus
}
#endif