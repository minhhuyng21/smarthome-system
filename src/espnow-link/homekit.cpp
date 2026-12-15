#include <HomeSpan.h>
#include "homekit.h"
#include "light_model.h"

// Mot den = mot Service::LightBulb.
struct HkLight : Service::LightBulb {
  SpanCharacteristic *power;
  uint8_t lightId;

  HkLight(uint8_t id) : Service::LightBulb(), lightId(id) {
    power = new Characteristic::On(0);        // mac dinh tat
  }


  boolean update() override {
    bool want = power->getNewVal();
    light_set(lightId, want);                 // chi GUI lenh, khong cho node tra loi
    return true;                              // tra ve nhanh de HomeSpan khong bi treo
  }
};

static HkLight *s_lights[LIGHT_COUNT] = {nullptr};

void homekit_begin() {
  homeSpan.begin(Category::Bridges, "ESP Screen");

  new SpanAccessory();                        // accessory dau tien = chinh cai cau (bridge)
    new Service::AccessoryInformation();
      new Characteristic::Identify();

  new SpanAccessory();                        // den 0
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name("Living Room");
    s_lights[0] = new HkLight(0);
}

// Node bao trang thai that -> keo Apple Home ve dung trang thai.
void homekit_set_state(uint8_t id, bool on) {
  if (id < LIGHT_COUNT && s_lights[id]) s_lights[id]->power->setVal(on);
}
