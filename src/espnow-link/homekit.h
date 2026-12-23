#pragma once
#include <stdint.h>

void homekit_begin();                         
void homekit_set_state(uint8_t id, bool on);  // call when node state changes
void homekit_sync_ui(); // call in setup() to sync UI with HomeKit state
void homekit_log_poll(); // call in loop(): prints HomeKit status every 30 s
