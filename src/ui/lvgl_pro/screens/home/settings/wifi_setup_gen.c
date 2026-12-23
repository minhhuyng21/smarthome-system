/**
 * @file wifi_setup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wifi_setup_gen.h"
#include "../../../esp32_screen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void wifi_setup_set_subject_cb(lv_event_t * e);
static void wifi_setup_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wifi_setup_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`wifi_setup` is already initialized as a permanent screen. Returning with no change.");
        return wifi_setup;
    }

    static lv_style_t s_bg;
    static lv_style_t s_t14;
    static lv_style_t s_dim;
    static lv_style_t s_t28;
    static lv_style_t s_btn;
    static lv_style_t s_btn_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_t14);
        lv_style_init(&s_dim);
        lv_style_init(&s_t28);
        lv_style_init(&s_btn);
        lv_style_init(&s_btn_pressed);

        lv_style_set_bg_color(&s_bg, C_SCREEN);
        lv_style_set_bg_opa(&s_bg, 255);
        lv_style_set_pad_all(&s_bg, 0);
        lv_style_set_border_width(&s_bg, 0);
        lv_style_set_text_color(&s_t14, C_STRIP_TXT);
        lv_style_set_text_font(&s_t14, font_14);
        lv_style_set_text_color(&s_dim, C_DIM);
        lv_style_set_text_font(&s_dim, font_14);
        lv_style_set_text_color(&s_t28, C_STRIP_TXT);
        lv_style_set_text_font(&s_t28, font_28);
        lv_style_set_bg_color(&s_btn, C_TEAL);
        lv_style_set_bg_opa(&s_btn, 255);
        lv_style_set_radius(&s_btn, 14);
        lv_style_set_border_width(&s_btn, 0);
        lv_style_set_pad_all(&s_btn, 0);
        lv_style_set_opa(&s_btn_pressed, 190);
        lv_style_set_translate_y(&s_btn_pressed, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = wifi_setup;
        lv_obj_set_name_static(lv_obj_0, "wifi_setup_#");

        lv_obj_add_style(lv_obj_0, &s_bg, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 20);
        lv_label_set_text(lv_label_0, "WiFi Setup");
        lv_obj_add_style(lv_label_0, &s_t28, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_obj_1, -16);
        lv_obj_set_y(lv_obj_1, 20);
        lv_obj_set_width(lv_obj_1, 112);
        lv_obj_set_height(lv_obj_1, 32);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &s_btn, 0);
        lv_obj_add_style(lv_obj_1, &s_btn_pressed, LV_STATE_PRESSED);
        lv_obj_add_screen_load_event(lv_obj_1, LV_EVENT_CLICKED, settings, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 300, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_1, "< Back");
        lv_obj_add_style(lv_label_1, &s_t14, 0);

        lv_obj_t * lv_qrcode_0 = lv_qrcode_create(lv_obj_0);
        lv_obj_set_x(lv_qrcode_0, 55);
        lv_obj_set_y(lv_qrcode_0, 70);
        lv_qrcode_set_size(lv_qrcode_0, 140);
        lv_qrcode_set_dark_color(lv_qrcode_0, lv_color_hex(0x000000));
        lv_qrcode_set_light_color(lv_qrcode_0, lv_color_hex(0xffffff));
        lv_qrcode_set_quiet_zone(lv_qrcode_0, true);
        lv_qrcode_set_data(lv_qrcode_0, "WIFI:T:WPA;S:ESP-Screen-Setup;P:21012008;;");

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 55);
        lv_obj_set_y(lv_label_2, 218);
        lv_label_set_text(lv_label_2, "Join ESP-wifi");
        lv_obj_add_style(lv_label_2, &s_dim, 0);

        lv_obj_t * lv_qrcode_1 = lv_qrcode_create(lv_obj_0);
        lv_obj_set_x(lv_qrcode_1, 285);
        lv_obj_set_y(lv_qrcode_1, 70);
        lv_qrcode_set_size(lv_qrcode_1, 140);
        lv_qrcode_set_dark_color(lv_qrcode_1, lv_color_hex(0x000000));
        lv_qrcode_set_light_color(lv_qrcode_1, lv_color_hex(0xffffff));
        lv_qrcode_set_quiet_zone(lv_qrcode_1, true);
        lv_qrcode_set_data(lv_qrcode_1, "http://192.168.4.1");

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_3, 285);
        lv_obj_set_y(lv_label_3, 218);
        lv_label_set_text(lv_label_3, "Open 192.168.4.1");
        lv_obj_add_style(lv_label_3, &s_dim, 0);

        lv_obj_t * btn_start = lv_obj_create(lv_obj_0);
        lv_obj_set_name(btn_start, "btn_start");
        lv_obj_set_align(btn_start, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(btn_start, -16);
        lv_obj_set_width(btn_start, 240);
        lv_obj_set_height(btn_start, 44);
        lv_obj_set_scrollable(btn_start, false);
        lv_obj_add_style(btn_start, &s_btn, 0);
        lv_obj_add_style(btn_start, &s_btn_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(btn_start, wifi_setup_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_4 = lv_label_create(btn_start);
        lv_obj_set_align(lv_label_4, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_wifi_ap, wifi_setup_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_add_style(lv_label_4, &s_t14, 0);

        the_root = lv_obj_0;
    }
    #endif

    if (the_root) screen_created = true;

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wifi_setup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_wifi_ap, 1);
}

static void wifi_setup_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_wifi_ap) == 1 ? "SETUP RUNNING..." : "START SETUP");
}

