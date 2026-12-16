#pragma once
#include <stdint.h>

typedef enum {
    MSG_SET = 1,
    MSG_STATE = 2,
    MSG_HELLO = 3
} MsgType;

typedef struct __attribute__((packed)) {
    uint8_t type;
    uint8_t nodeId;
    uint8_t channel;
    uint8_t value;
} Msg;