/**
 * @file settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "settings_gen.h"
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

static void settings_home_card_1_stat_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_home_card_2_stat_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void settings_lv_obj_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`settings` is already initialized as a permanent screen. Returning with no change.");
        return settings;
    }

    static lv_style_t s_bg;
    static lv_style_t s_t28;
    static lv_style_t s_stack;
    static lv_style_t s_hit;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_t28);
        lv_style_init(&s_stack);
        lv_style_init(&s_hit);

        lv_style_set_bg_color(&s_bg, C_SCREEN);
        lv_style_set_bg_opa(&s_bg, 255);
        lv_style_set_pad_all(&s_bg, 0);
        lv_style_set_border_width(&s_bg, 0);
        lv_style_set_text_color(&s_t28, C_STRIP_TXT);
        lv_style_set_text_font(&s_t28, font_28);
        lv_style_set_bg_opa(&s_stack, 0);
        lv_style_set_border_width(&s_stack, 0);
        lv_style_set_pad_all(&s_stack, 0);
        lv_style_set_pad_row(&s_stack, 8);
        lv_style_set_bg_opa(&s_hit, 0);
        lv_style_set_border_width(&s_hit, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = settings;
        lv_obj_set_name_static(lv_obj_0, "settings_#");

        lv_obj_add_style(lv_obj_0, &s_bg, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 18);
        lv_label_set_text(lv_label_0, "Settings");
        lv_obj_add_style(lv_label_0, &s_t28, 0);

        lv_obj_t * stack = lv_obj_create(lv_obj_0);
        lv_obj_set_name(stack, "stack");
        lv_obj_set_x(stack, 16);
        lv_obj_set_y(stack, 64);
        lv_obj_set_width(stack, 448);
        lv_obj_set_height(stack, 240);
        lv_obj_set_flex_flow(stack, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(stack, false);
        lv_obj_add_style(stack, &s_stack, 0);
        home_card_create(stack, 0, "light", "LIGHT - HOME", "1 LIGHT", "Tap to open", "");

        lv_obj_t * home_card_1 = home_card_create(stack, 1, "wifi", "Wifi setup", lv_subject_get_string(subject_wifi_stat), "Scan QR to configure", "");
        lv_subject_add_observer_obj(subject_wifi_stat, settings_home_card_1_stat_binding_cb, home_card_1, NULL);

        lv_obj_t * home_card_2 = home_card_create(stack, 2, "devices", "Devices", lv_subject_get_string(subject_dev_stat), "Scan Devices", "");
        lv_subject_add_observer_obj(subject_dev_stat, settings_home_card_2_stat_binding_cb, home_card_2, NULL);

        home_card_create(stack, 3, "pair", "Pair HomeKit", "HOMEKIT", "Tap to show setup code", "");

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_1, 16);
        lv_obj_set_y(lv_obj_1, 64);
        lv_obj_set_width(lv_obj_1, 448);
        lv_obj_set_height(lv_obj_1, 108);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_subject_add_observer_obj(subject_active, settings_lv_obj_1_hidden_binding_cb, lv_obj_1, NULL);
        lv_obj_add_style(lv_obj_1, &s_hit, 0);
        lv_obj_add_screen_load_event(lv_obj_1, LV_EVENT_CLICKED, home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 300, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 16);
        lv_obj_set_y(lv_obj_2, 108);
        lv_obj_set_width(lv_obj_2, 448);
        lv_obj_set_height(lv_obj_2, 108);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_subject_add_observer_obj(subject_active, settings_lv_obj_2_hidden_binding_cb, lv_obj_2, NULL);
        lv_obj_add_style(lv_obj_2, &s_hit, 0);
        lv_obj_add_screen_load_event(lv_obj_2, LV_EVENT_CLICKED, wifi_setup, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 300, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_3, 16);
        lv_obj_set_y(lv_obj_3, 152);
        lv_obj_set_width(lv_obj_3, 448);
        lv_obj_set_height(lv_obj_3, 108);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_subject_add_observer_obj(subject_active, settings_lv_obj_3_hidden_binding_cb, lv_obj_3, NULL);
        lv_obj_add_style(lv_obj_3, &s_hit, 0);
        lv_obj_add_screen_load_event(lv_obj_3, LV_EVENT_CLICKED, devices, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 300, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 16);
        lv_obj_set_y(lv_obj_4, 196);
        lv_obj_set_width(lv_obj_4, 448);
        lv_obj_set_height(lv_obj_4, 108);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_subject_add_observer_obj(subject_active, settings_lv_obj_4_hidden_binding_cb, lv_obj_4, NULL);
        lv_obj_add_style(lv_obj_4, &s_hit, 0);
        lv_obj_add_screen_load_event(lv_obj_4, LV_EVENT_CLICKED, pair, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 300, 0);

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

static void settings_home_card_1_stat_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    home_card_set_stat(obj, lv_subject_get_string(subject_wifi_stat));
}

static void settings_home_card_2_stat_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    home_card_set_stat(obj, lv_subject_get_string(subject_dev_stat));
}

static void settings_lv_obj_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_active) != 0);
}

static void settings_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_active) != 1);
}

static void settings_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_active) != 2);
}

static void settings_lv_obj_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_active) != 3);
}

