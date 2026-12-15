#include <Arduino.h>
#include <lvgl.h>
#include <JC3248W535.h>                  
#include "ui/lvgl_pro/esp32_screen.h"    
#include "espnow-link/espnow_link.h"             
#include <HomeSpan.h>                  // để gọi homeSpan.poll()
#include "espnow-link/light_model.h"
#include "espnow-link/homekit.h"
#include "ui/ui.h"
JC3248W535_Display display;
JC3248W535_Touch touch;

static uint8_t draw_buf[480 * 40 * 2] __attribute__((aligned(4)));

static bool canvas_dirty = false;

// ---------- Bridge 1: time ----------
// LVGL needs a millisecond tick for animations, timers and long-press.
// On Arduino the docs use millis() for this. [S2][S5]
static uint32_t my_tick_cb() {
  return millis();
}

// ---------- Bridge 2: send pixels to the screen ----------
// LVGL calls this after it has rendered an area into draw_buf.
// LVGL only renders in memory; copying pixels to the real display
// is the job of this function. [S1][S6]
static void my_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  // Copy the rendered strip into the driver's full-screen Canvas. [D][S6]
  display.getCanvas()->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px_map, w, h);
  canvas_dirty = true;

  // Mandatory: tells LVGL the buffer is free to reuse. Without it LVGL
  // waits forever. [S1][S5]
  lv_display_flush_ready(disp);
}

// ---------- Bridge 3: read the touch panel ----------
// LVGL calls this periodically; you only report position + pressed/released.
// LVGL itself turns that into CLICKED / VALUE_CHANGED events. [S3][S5]
static void my_touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data) {
  TouchPoint p = {};                       // [D] driver type
  if (touch.read(p) && p.touched) {
    data->point.x = p.x;
    data->point.y = p.y;
    data->state = LV_INDEV_STATE_PRESSED;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

void setup() {
  Serial.begin(115200);

  if (!espnow_link_init()) {
    Serial.println("ESP-NOW init failed, UI will still run");
  }

  // 1. Hardware first [D]
  display.begin();
  display.setRotation(ROTATION_90);        // landscape 480 x 320
  display.backlightOn();
  touch.begin();
  display.setTouchRotation(&touch);

  // 2. LVGL core: lv_init() must come before any other lv_ call. [S5]
  lv_init();
  lv_tick_set_cb(my_tick_cb);              // [S2][S5]

  // 3. LVGL display: create -> color format -> buffer -> flush callback. [S1]
  lv_display_t *disp = lv_display_create(480, 320);
  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(disp, draw_buf, nullptr, sizeof(draw_buf),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(disp, my_flush_cb);

  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touch_read_cb);
  lv_indev_set_display(indev, disp);

  light_model_init();   
  homekit_begin();         
  esp32_screen_init("");
  lv_screen_load(home_create());
  ui_bind_controls();
}

void loop() {
  homeSpan.poll();
  espnow_link_poll();      // đã có
  lv_timer_handler();      // đã có         // Apple Home: check for new commands [H]
  lv_timer_handler();

  // Push the whole Canvas to the LCD only if something was redrawn. [D]
  if (canvas_dirty) {
    display.flush();
    canvas_dirty = false;
  }
  delay(5);                                // let the system breathe [S5]
}