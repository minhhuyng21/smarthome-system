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




static String json_escape(const String &in) {
  String out;
  for (char c : in) {
    if (c == '"' || c == '\\') {
      out += '\\';
    }
    out += c;
  }
  return out;
}
static void handle_scan() {
  int n = WiFi.scanComplete();

  if (n == WIFI_SCAN_FAILED) {            
    WiFi.scanNetworks(true);             
    server.send(202, "application/json", "[]");   
    return;
  }
  if (n == WIFI_SCAN_RUNNING) {       
    server.send(202, "application/json", "[]");
    return;
  }

  String json = "[";
  for (int i = 0; i < n; i++) {
    if (WiFi.SSID(i).length() == 0) continue;     // hidden network, skip
    if (json.length() > 1) json += ",";
    json += "{\"ssid\":\"" + json_escape(WiFi.SSID(i)) + "\"";
    json += ",\"rssi\":" + String(WiFi.RSSI(i));
    json += ",\"lock\":" + String(WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? 0 : 1);
    json += "}";
  }
  json += "]";

  WiFi.scanDelete();                     
  server.send(200, "application/json", json);    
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
  server.on("/scan", handle_scan);
  server.begin();
  WiFi.scanNetworks(true);
  s_running = true;
  Serial.printf("[wifi-setup] AP '%s' started, open http://%s\n",AP_SSID, WiFi.softAPIP().toString().c_str());
}

void wifi_setup_poll() {
  if (s_running) server.handleClient();   
}

bool wifi_setup_running() {
  return s_running;
}
