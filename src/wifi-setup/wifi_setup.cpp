#include <WiFi.h>
#include <WebServer.h>
#include <HomeSpan.h>
#include "wifi_setup.h"

extern const char setup_html[] asm("_binary_src_wifi_setup_setup_html_start");

static const char *AP_SSID = "ESP-Screen-Setup";
static const char *AP_PASS = "21012008";

static WebServer server(80);   // web server on port 80 (normal http)
static bool s_running = false;

// Phone opens http://192.168.4.1/  -> send the form
static void handle_root() {
  server.send(200, "text/html", setup_html);
}

static void handle_save() {
  String ssid = server.arg("ssid");
  String pwd  = server.arg("pwd");

  if (ssid.length() == 0) {
    server.send(400, "text/plain", "WiFi name is empty");
    return;
  }
  server.send(200, "text/plain", "Saved. ESP Screen will restart now.");
  delay(500);                       
  homeSpan.setWifiCredentials(ssid.c_str(), pwd.c_str());
  ESP.restart();
}

void wifi_setup_start() {
  if (s_running) return;            

  WiFi.mode(WIFI_AP_STA);          
  WiFi.softAP(AP_SSID, AP_PASS);

  server.on("/", handle_root);
  server.on("/save", HTTP_POST, handle_save);
  server.begin();

  s_running = true;
  Serial.printf("[wifi-setup] AP '%s' started, open http://%s\n",AP_SSID, WiFi.softAPIP().toString().c_str());
}

void wifi_setup_poll() {
  if (s_running) server.handleClient();   
}

bool wifi_setup_running() {
  return s_running;
}
