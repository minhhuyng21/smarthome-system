#pragma once

// Simple WiFi setup: ESP Screen makes its own WiFi (SoftAP) + a small web page.
// Phone joins "ESP-Screen-Setup", opens http://192.168.4.1, types SSID + password.

void wifi_setup_start();     // start AP + web server (call when user taps START SETUP)
void wifi_setup_poll();      // call in loop(), handles the phone's requests
bool wifi_setup_running();   // true while the setup AP is on
