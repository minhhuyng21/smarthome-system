#pragma once
#include <Arduino.h>

// Start WiFi (STA mode) + ESP-NOW and register the receiver as a peer.
bool espnow_link_init();

// Queue a relay command. true = queued, NOT "delivered".
bool espnow_link_send_relay(bool on);

// Call from loop(): prints the real delivery result outside the WiFi task.
void espnow_link_poll();

typedef void (*espnow_state_cb_t)(bool on);
void espnow_link_set_state_callback(espnow_state_cb_t cb);