#include <HomeSpan.h>
#include "homekit.h"
#include "light_model.h"
#include "Preferences.h"
#include "ui/ui.h"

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
static void on_status(HS_STATUS s) {
  Serial.printf("[homekit] %s\n", homeSpan.statusString(s));
  int st = hk_state_from_status(s);
  if (st >= 0) {
    s_hk_state = st;         
    ui_set_hk_state(st);
  }
}

static void on_pair(boolean paired) {
  s_hk_state = paired ? 2 : 1;
  ui_set_hk_state(s_hk_state);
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
  }
};

static HkLight *s_lights[LIGHT_COUNT] = {nullptr};
void homekit_begin() {
  homeSpan.setPairingCode(HK_CODE);
  homeSpan.setQRID(HK_QRID);      
  homeSpan.setStatusCallback(on_status);   
  homeSpan.setPairCallback(on_pair);      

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
