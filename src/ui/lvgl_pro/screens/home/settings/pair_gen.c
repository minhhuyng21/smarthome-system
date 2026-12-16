/**
 * @file pair_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "pair_gen.h"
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

static void pair_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_qrcode_0_data_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_obj_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void pair_lv_label_11_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * pair_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`pair` is already initialized as a permanent screen. Returning with no change.");
        return pair;
    }

    static lv_style_t s_bg;
    static lv_style_t s_t14;
    static lv_style_t s_dim;
    static lv_style_t s_t28;
    static lv_style_t s_code;
    static lv_style_t s_btn;
    static lv_style_t s_btn_pressed;
    static lv_style_t s_group;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_t14);
        lv_style_init(&s_dim);
        lv_style_init(&s_t28);
        lv_style_init(&s_code);
        lv_style_init(&s_btn);
        lv_style_init(&s_btn_pressed);
        lv_style_init(&s_group);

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
        lv_style_set_text_color(&s_code, C_ACCENT);
        lv_style_set_text_font(&s_code, font_28);
        lv_style_set_bg_color(&s_btn, C_TEAL);
        lv_style_set_bg_opa(&s_btn, 255);
        lv_style_set_radius(&s_btn, 14);
        lv_style_set_border_width(&s_btn, 0);
        lv_style_set_pad_all(&s_btn, 0);
        lv_style_set_opa(&s_btn_pressed, 190);
        lv_style_set_translate_y(&s_btn_pressed, 2);
        lv_style_set_bg_opa(&s_group, 0);
        lv_style_set_border_width(&s_group, 0);
        lv_style_set_pad_all(&s_group, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = pair;
        lv_obj_set_name_static(lv_obj_0, "pair_#");

        lv_obj_add_style(lv_obj_0, &s_bg, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 20);
        lv_label_set_text(lv_label_0, "Pair HomeKit");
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

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 0);
        lv_obj_set_y(lv_obj_2, 64);
        lv_obj_set_width(lv_obj_2, 480);
        lv_obj_set_height(lv_obj_2, 200);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_obj_2_hidden_binding_cb, lv_obj_2, NULL);
        lv_obj_add_style(lv_obj_2, &s_group, 0);
        lv_obj_t * lv_qrcode_0 = lv_qrcode_create(lv_obj_2);
        lv_obj_set_x(lv_qrcode_0, 40);
        lv_obj_set_y(lv_qrcode_0, 10);
        lv_qrcode_set_size(lv_qrcode_0, 160);
        lv_qrcode_set_dark_color(lv_qrcode_0, lv_color_hex(0x000000));
        lv_qrcode_set_light_color(lv_qrcode_0, lv_color_hex(0xffffff));
        lv_qrcode_set_quiet_zone(lv_qrcode_0, true);
        lv_subject_add_observer_obj(subject_hk_qr, pair_lv_qrcode_0_data_binding_cb, lv_qrcode_0, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_2, 232);
        lv_obj_set_y(lv_label_2, 16);
        lv_label_set_text(lv_label_2, "Setup code");
        lv_obj_add_style(lv_label_2, &s_dim, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_3, 232);
        lv_obj_set_y(lv_label_3, 40);
        lv_subject_add_observer_obj(subject_hk_code, pair_lv_label_3_text_binding_cb, lv_label_3, NULL);
        lv_obj_add_style(lv_label_3, &s_code, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_4, 232);
        lv_obj_set_y(lv_label_4, 96);
        lv_label_set_text(lv_label_4, "1. Open Home app");
        lv_obj_add_style(lv_label_4, &s_t14, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_5, 232);
        lv_obj_set_y(lv_label_5, 118);
        lv_label_set_text(lv_label_5, "2. Tap + > Add Accessory");
        lv_obj_add_style(lv_label_5, &s_t14, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_6, 232);
        lv_obj_set_y(lv_label_6, 140);
        lv_label_set_text(lv_label_6, "3. Scan QR or enter code");
        lv_obj_add_style(lv_label_6, &s_t14, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_3, 0);
        lv_obj_set_y(lv_obj_3, 64);
        lv_obj_set_width(lv_obj_3, 480);
        lv_obj_set_height(lv_obj_3, 200);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_obj_3_hidden_binding_cb, lv_obj_3, NULL);
        lv_obj_add_style(lv_obj_3, &s_group, 0);
        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_3);
        lv_obj_set_align(lv_label_7, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_7, 0);
        lv_obj_set_y(lv_label_7, -16);
        lv_label_set_text(lv_label_7, "Paired");
        lv_obj_add_style(lv_label_7, &s_code, 0);

        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_3);
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_8, 0);
        lv_obj_set_y(lv_label_8, 20);
        lv_label_set_text(lv_label_8, "Control your lights in Apple Home");
        lv_obj_add_style(lv_label_8, &s_dim, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 0);
        lv_obj_set_y(lv_obj_4, 64);
        lv_obj_set_width(lv_obj_4, 480);
        lv_obj_set_height(lv_obj_4, 200);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_obj_4_hidden_binding_cb, lv_obj_4, NULL);
        lv_obj_add_style(lv_obj_4, &s_group, 0);
        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_4);
        lv_obj_set_align(lv_label_9, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_9, 0);
        lv_obj_set_y(lv_label_9, -16);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_label_9_text_binding_cb, lv_label_9, NULL);
        lv_obj_add_style(lv_label_9, &s_t28, 0);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_4);
        lv_obj_set_align(lv_label_10, LV_ALIGN_CENTER);
        lv_obj_set_x(lv_label_10, 0);
        lv_obj_set_y(lv_label_10, 20);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_label_10_text_binding_cb, lv_label_10, NULL);
        lv_obj_add_style(lv_label_10, &s_dim, 0);

        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_11, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(lv_label_11, -20);
        lv_subject_add_observer_obj(subject_hk_state, pair_lv_label_11_text_binding_cb, lv_label_11, NULL);
        lv_obj_add_style(lv_label_11, &s_dim, 0);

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

static void pair_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hk_state) != 1);
}

static void pair_lv_qrcode_0_data_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_qrcode_set_data(obj, lv_subject_get_string(subject_hk_qr));
}

static void pair_lv_label_3_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_hk_code));
}

static void pair_lv_obj_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hk_state) != 2);
}

static void pair_lv_obj_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hk_state) == 1 || lv_subject_get_int(subject_hk_state) == 2);
}

static void pair_lv_label_9_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_hk_state) == 3 ? "Connecting to WiFi..." : "WiFi not set up");
}

static void pair_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_hk_state) == 3 ? "Please wait" : "Go to Settings > Wifi setup first");
}

static void pair_lv_label_11_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s", (lv_subject_get_int(subject_hk_state) == 2 ? "HomeKit: paired" : "HomeKit: offline") ? "true" : "false");
    lv_label_set_text(obj, lv_subject_get_int(subject_hk_state) == 1 ? "Waiting for iPhone..." : eval_buf_1);
}

