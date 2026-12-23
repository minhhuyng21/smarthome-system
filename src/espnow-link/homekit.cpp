#include <HomeSpan.h>
#include "homekit.h"
#include "light_model.h"
#include "Preferences.h"
#include "ui/ui.h"
#include <WiFi.h>

static const char *HK_CODE = "21012008";  
static const char *HK_SHOW = "21012008"; 
static const char *HK_QRID = "ESPS";    


static int hk_state_from_status(HS_STATUS s) {
  switch (s) {
    case HS_WIFI_NEEDED:     return 0;   
    case HS_WIFI_CONNECTING: return 3;  
    case HS_PAIRING_NEEDED:  return 1;   
    case HS_PAIRED:
    case HS_CONNECTED:       return 2;   
    default:                 return -1;
  }
}

static int s_hk_state = 0;   // no wifi

// Print one line that says if HomeKit is on WiFi and advertising (mDNS)
static void hk_print_info(const char *why) {
  static const char *names[] = {"NO WIFI", "WAITING FOR PAIRING", "PAIRED", "CONNECTING"};
  bool up = (WiFi.status() == WL_CONNECTED);
  Serial.printf("[homekit] (%s) state=%s | wifi=%s", why,
                names[s_hk_state], up ? "OK" : "DOWN");
  if (up) {
    Serial.printf(" ssid=%s ip=%s ch=%d rssi=%d",
                  WiFi.SSID().c_str(), WiFi.localIP().toString().c_str(),
                  (int)WiFi.channel(), (int)WiFi.RSSI());
  }
  Serial.printf(" | mdns=%s | code=%s\n",
                up ? "advertising _hap._tcp" : "off", HK_SHOW);
  if (up && s_hk_state == 1) Serial.println("[homekit] -> iPhone on the same WiFi should see 'ESP Screen Control' now");
  if (up && s_hk_state == 2) Serial.println("[homekit] -> already paired: iPhone will NOT list it again (type U in Serial to unpair)");
}

static void on_status(HS_STATUS s) {
  Serial.printf("[homekit] %s\n", homeSpan.statusString(s));
  int st = hk_state_from_status(s);
  if (st >= 0) {
    s_hk_state = st;         
    ui_set_hk_state(st);
    hk_print_info("status");
  }
}

static void on_pair(boolean paired) {
  s_hk_state = paired ? 2 : 1;
  ui_set_hk_state(s_hk_state);
  Serial.printf("[homekit] pairing %s\n", paired ? "DONE" : "REMOVED");
}

static void on_connect(int count) {
  Serial.printf("[homekit] WiFi connected (time #%d)\n", count);
  hk_print_info("wifi");
}

// Call in loop(): prints the HomeKit status every 30 s
void homekit_log_poll() {
  static uint32_t last = 0;
  if (millis() - last < 30000) return;
  last = millis();
  hk_print_info("30s");
}
struct HkLight : Service::LightBulb {
  SpanCharacteristic *power;
  uint8_t lightId;
  HkLight(uint8_t id) : Service::LightBulb(), lightId(id) {
    power = new Characteristic::On(0);      
  }
  boolean update() override {
    bool want = power->getNewVal();
    light_set(lightId, want);       
    return true;          
  }
};

static HkLight *s_lights[LIGHT_COUNT] = {nullptr};
void homekit_begin() {
  homeSpan.setPortNum(1201);   // keep port 80 free for the WiFi setup page
  homeSpan.setPairingCode(HK_CODE);
  homeSpan.setQRID(HK_QRID);      
  homeSpan.setStatusCallback(on_status);   
  homeSpan.setPairCallback(on_pair);      
  homeSpan.setConnectionCallback(on_connect);

  homeSpan.begin(Category::Bridges, "ESP Screen Control");
  new SpanAccessory();               
    new Service::AccessoryInformation();
    new Characteristic::Identify();
  new SpanAccessory();           
    new Service::AccessoryInformation();
    new Characteristic::Identify();
    new Characteristic::Name("Light 1");
    s_lights[0] = new HkLight(0);
}
void homekit_set_state(uint8_t id, bool on) {
  if (id < LIGHT_COUNT && s_lights[id]) s_lights[id]->power->setVal(on);
}

void homekit_sync_ui() {
  ui_set_hk_info(HK_SHOW, "X-HM://0023TFX2GESPS");
  ui_set_hk_state(s_hk_state);
}
