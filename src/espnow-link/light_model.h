#pragma once
#include <stdint.h>

// Hien co 1 relay = 1 den (Living Room). Them den: tang so nay + them dong trong light_set().
constexpr uint8_t LIGHT_COUNT = 1;

void light_poll();                            // goi trong loop(): xu ly timeout
void light_model_init();                      // goi 1 lan trong setup()
void light_set(uint8_t id, bool on);          // YEU CAU bat/tat (UI, HomeKit goi)
void light_apply_state(uint8_t id, bool on);  // SU THAT tu node (chi duoc goi trong loop())
bool light_get(uint8_t id);                   // doc trang thai hien tai
