#pragma once
#include <stdint.h>

typedef struct __attribute__((packed)) {
    uint8_t state;  // 0 = tắt, 1 = bật
} relay_cmd_t;