#pragma once
#include <stdint.h>

void homekit_begin();                         // goi trong setup(), SAU espnow_link_init()
void homekit_set_state(uint8_t id, bool on);  // goi khi node bao trang thai that
