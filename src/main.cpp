
#include <Arduino.h>
#include <lvgl.h>
#include <JC3248W535.h>
#include <esp_heap_caps.h>

// LVGL Pro generated UI
#include "ui/lvgl_pro/esp32_screen.h"

// =====================================================
// 1. HARDWARE OBJECTS
// =====================================================

JC3248W535_Display display;
JC3248W535_Touch touch;

// LVGL objects
static lv_display_t *lv_display = nullptr;
static lv_indev_t *lv_touch = nullptr;

// LVGL partial drawing buffer
static uint8_t *lv_draw_buf = nullptr;

// Track whether Canvas needs updating
static bool canvas_dirty = false;


// =====================================================
// 2. LVGL TICK
// =====================================================

// LVGL needs elapsed time in milliseconds.

static uint32_t my_tick_cb()
{
    return (uint32_t)millis();
}


// =====================================================
// 3. DISPLAY FLUSH CALLBACK
// =====================================================

// LVGL calls this after rendering an area.
//
// area  = position of rendered area
// px_map = rendered pixel data

static void my_flush_cb(lv_display_t *disp,const lv_area_t *area,uint8_t *px_map){
    Arduino_Canvas *canvas = display.getCanvas();

    if (canvas == nullptr) {
        lv_display_flush_ready(disp);
        return;
    }

    uint32_t width = (uint32_t)(area->x2 - area->x1 + 1);

    uint32_t height = (uint32_t)(area->y2 - area->y1 + 1);

    // Copy LVGL RGB565 pixels into the hardware Canvas.

    canvas->draw16bitRGBBitmap(
        area->x1,
        area->y1,
        (uint16_t *)px_map,
        width,
        height
    );

    canvas_dirty = true;

    // LVGL's buffer has been copied synchronously.
    // It can now be reused.

    lv_display_flush_ready(disp);
}


// =====================================================
// 4. TOUCH READ CALLBACK
// =====================================================

// LVGL periodically calls this function to read touch.

static void my_touch_read_cb(
    lv_indev_t *indev,
    lv_indev_data_t *data
)
{
    TouchPoint point = {};

    if (touch.read(point) && point.touched) {

        data->point.x = point.x;
        data->point.y = point.y;

        data->state = LV_INDEV_STATE_PRESSED;

    } else {

        data->state = LV_INDEV_STATE_RELEASED;
    }
}


// =====================================================
// 5. INITIALIZE LVGL DISPLAY
// =====================================================

static bool init_lvgl_display()
{
    uint32_t width = display.width();
    uint32_t height = display.height();

    Serial.printf(
        "LVGL Display: %lu x %lu\n",
        (unsigned long)width,
        (unsigned long)height
    );

    // Render 40 rows per buffer.
    // RGB565 = 2 bytes per pixel.

    constexpr uint32_t BUFFER_ROWS = 40;

    uint32_t buffer_size =
        width * BUFFER_ROWS * 2;

    // Allocate fast internal RAM first.

    lv_draw_buf = (uint8_t *)heap_caps_malloc(
        buffer_size,
        MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT
    );

    // Fallback to PSRAM if internal RAM is insufficient.

    if (lv_draw_buf == nullptr) {
        lv_draw_buf = (uint8_t *)heap_caps_malloc(
            buffer_size,
            MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT
        );
    }

    if (lv_draw_buf == nullptr) {
        Serial.println("LVGL buffer allocation failed!");
        return false;
    }

    // Create LVGL display object.

    lv_display = lv_display_create(width, height);

    if (lv_display == nullptr) {
        Serial.println("LVGL display creation failed!");
        return false;
    }

    // Our display uses RGB565.

    lv_display_set_color_format(
        lv_display,
        LV_COLOR_FORMAT_RGB565
    );

    // Register draw buffer.

    lv_display_set_buffers(
        lv_display,
        lv_draw_buf,
        nullptr,
        buffer_size,
        LV_DISPLAY_RENDER_MODE_PARTIAL
    );

    // Register callback.

    lv_display_set_flush_cb(
        lv_display,
        my_flush_cb
    );

    Serial.println("LVGL Display registered!");

    return true;
}


// =====================================================
// 6. INITIALIZE LVGL TOUCH
// =====================================================

static void init_lvgl_touch()
{
    // Create input device.

    lv_touch = lv_indev_create();

    // Touchscreen behaves like a pointer.

    lv_indev_set_type(
        lv_touch,
        LV_INDEV_TYPE_POINTER
    );

    // Register touch callback.

    lv_indev_set_read_cb(
        lv_touch,
        my_touch_read_cb
    );

    // Associate input device with our display.

    lv_indev_set_display(
        lv_touch,
        lv_display
    );

    Serial.println("LVGL Touch registered!");
}


// =====================================================
// 7. SETUP
// =====================================================

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println(" JC3248W535 Smart Display");
    Serial.println("================================");

    // -------------------------------------------------
    // Step 1: Initialize physical LCD
    // -------------------------------------------------

    if (!display.begin()) {
        Serial.println("LCD initialization failed!");

        while (true) {
            delay(1000);
        }
    }

    Serial.println("LCD initialized!");

    // Set landscape orientation.
    // ROTATION_90 = 480 x 320.

    display.setRotation(ROTATION_90);

    display.backlightOn();

    Serial.printf(
        "LCD Resolution: %d x %d\n",
        display.width(),
        display.height()
    );

    // -------------------------------------------------
    // Step 2: Initialize physical Touch
    // -------------------------------------------------

    bool touch_ok = touch.begin();

    if (!touch_ok) {
        Serial.println("Touch initialization failed!");
    } else {
        display.setTouchRotation(&touch);
        Serial.println("Touch initialized!");
    }

    // -------------------------------------------------
    // Step 3: Initialize LVGL
    // -------------------------------------------------

    lv_init();

    lv_tick_set_cb(my_tick_cb);

    Serial.printf(
        "LVGL Version: %d.%d.%d\n",
        lv_version_major(),
        lv_version_minor(),
        lv_version_patch()
    );

    // -------------------------------------------------
    // Step 4: Register Display
    // -------------------------------------------------

    if (!init_lvgl_display()) {
        Serial.println("Display registration failed!");

        while (true) {
            delay(1000);
        }
    }

    // -------------------------------------------------
    // Step 5: Register Touch
    // -------------------------------------------------

    if (touch_ok) {
        init_lvgl_touch();
    }

    // -------------------------------------------------
    // Step 6: Initialize generated UI
    // -------------------------------------------------

    esp32_screen_init("");

    // home_create() is generated from screens/home/home.xml.
    // Confirm this prototype in screens/home/home_gen.h.

    lv_obj_t *home = home_create();

    if (home == nullptr) {
        Serial.println("Home screen creation failed!");

        while (true) {
            delay(1000);
        }
    }

    lv_screen_load(home);

    Serial.println("UI initialized!");
    Serial.println("System ready!");
}


// =====================================================
// 8. MAIN LOOP
// =====================================================

void loop()
{
    // LVGL processes:
    // - Touch input
    // - Widget events
    // - Timers
    // - Animations
    // - Rendering

    lv_timer_handler();

    // Flush the complete Canvas only when LVGL
    // has updated one or more display areas.

    if (canvas_dirty) {
        display.flush();
        canvas_dirty = false;
    }

    delay(5);
}
