/**
 * @file devices_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "devices_gen.h"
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

static lv_style_t * devices_s_dot_off_ref; /* set in create(), read by a binding callback */
static lv_style_t * devices_s_row_empty_ref; /* set in create(), read by a binding callback */
static void devices_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_obj_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void devices_lv_label_6_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * devices_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`devices` is already initialized as a permanent screen. Returning with no change.");
        return devices;
    }

    static lv_style_t s_bg;
    static lv_style_t s_t14;
    static lv_style_t s_dim;
    static lv_style_t s_t28;
    static lv_style_t s_btn;
    static lv_style_t s_btn_pressed;
    static lv_style_t s_row;
    static lv_style_t s_row_empty;
    static lv_style_t s_dot;
    static lv_style_t s_dot_off;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_t14);
        lv_style_init(&s_dim);
        lv_style_init(&s_t28);
        lv_style_init(&s_btn);
        lv_style_init(&s_btn_pressed);
        lv_style_init(&s_row);
        lv_style_init(&s_row_empty);
        lv_style_init(&s_dot);
        lv_style_init(&s_dot_off);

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
        lv_style_set_bg_color(&s_row, C_TEAL);
        lv_style_set_bg_opa(&s_row, 255);
        lv_style_set_radius(&s_row, 12);
        lv_style_set_border_width(&s_row, 0);
        lv_style_set_pad_all(&s_row, 0);
        lv_style_set_opa(&s_row_empty, 120);
        lv_style_set_bg_color(&s_dot, lv_color_hex(0x1f9d55));
        lv_style_set_bg_opa(&s_dot, 255);
        lv_style_set_radius(&s_dot, 5);
        lv_style_set_border_width(&s_dot, 0);
        lv_style_set_bg_color(&s_dot_off, lv_color_hex(0x9aa6bf));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = devices;
        lv_obj_set_name_static(lv_obj_0, "devices_#");

        lv_obj_add_style(lv_obj_0, &s_bg, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 20);
        lv_label_set_text(lv_label_0, "Devices");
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

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 16);
        lv_obj_set_y(lv_label_2, 64);
        lv_subject_add_observer_obj(subject_dev_info, devices_lv_label_2_text_binding_cb, lv_label_2, NULL);
        lv_obj_add_style(lv_label_2, &s_dim, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 16);
        lv_obj_set_y(lv_obj_2, 92);
        lv_obj_set_width(lv_obj_2, 448);
        lv_obj_set_height(lv_obj_2, 48);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_subject_add_observer_obj(subject_node1_state, devices_lv_obj_2_hidden_binding_cb, lv_obj_2, NULL);
        lv_obj_add_style(lv_obj_2, &s_row, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_obj_3, 14);
        lv_obj_set_width(lv_obj_3, 10);
        lv_obj_set_height(lv_obj_3, 10);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &s_dot, 0);
        lv_obj_add_style(lv_obj_3, &s_dot_off, 0);
        devices_s_dot_off_ref = &s_dot_off;
        lv_subject_add_observer_obj(subject_node1_state, devices_lv_obj_3_style_enabled_cb, lv_obj_3, NULL);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_obj_set_align(lv_label_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_3, 36);
        lv_label_set_text(lv_label_3, "Light 1");
        lv_obj_add_style(lv_label_3, &s_t14, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_2);
        lv_obj_set_align(lv_label_4, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_4, -16);
        lv_subject_add_observer_obj(subject_node1_mac, devices_lv_label_4_text_binding_cb, lv_label_4, NULL);
        lv_obj_add_style(lv_label_4, &s_dim, 0);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 16);
        lv_obj_set_y(lv_obj_4, 148);
        lv_obj_set_width(lv_obj_4, 448);
        lv_obj_set_height(lv_obj_4, 48);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_set_clickable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &s_row, 0);
        lv_obj_add_style(lv_obj_4, &s_row_empty, 0);
        devices_s_row_empty_ref = &s_row_empty;
        lv_subject_add_observer_obj(subject_node2_state, devices_lv_obj_4_style_enabled_cb, lv_obj_4, NULL);
        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_obj_5, 14);
        lv_obj_set_width(lv_obj_5, 10);
        lv_obj_set_height(lv_obj_5, 10);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_subject_add_observer_obj(subject_node2_state, devices_lv_obj_5_hidden_binding_cb, lv_obj_5, NULL);
        lv_obj_add_style(lv_obj_5, &s_dot, 0);
        lv_obj_add_style(lv_obj_5, &s_dot_off, 0);
        devices_s_dot_off_ref = &s_dot_off;
        lv_subject_add_observer_obj(subject_node2_state, devices_lv_obj_5_style_enabled_cb, lv_obj_5, NULL);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_4);
        lv_obj_set_align(lv_label_5, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_5, 36);
        lv_label_set_text(lv_label_5, "Light 2");
        lv_obj_add_style(lv_label_5, &s_t14, 0);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_4);
        lv_obj_set_align(lv_label_6, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_label_6, -16);
        lv_subject_add_observer_obj(subject_node2_state, devices_lv_label_6_text_binding_cb, lv_label_6, NULL);
        lv_subject_add_observer_obj(subject_node2_mac, devices_lv_label_6_text_binding_cb, lv_label_6, NULL);
        lv_obj_add_style(lv_label_6, &s_dim, 0);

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

static void devices_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_dev_info));
}

static void devices_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_node1_state) == 0);
}

static void devices_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, devices_s_dot_off_ref, 0, lv_subject_get_int(subject_node1_state) == 2);
}

static void devices_lv_label_4_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(subject_node1_mac));
}

static void devices_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, devices_s_row_empty_ref, 0, lv_subject_get_int(subject_node2_state) == 0);
}

static void devices_lv_obj_5_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_node2_state) == 0);
}

static void devices_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, devices_s_dot_off_ref, 0, lv_subject_get_int(subject_node2_state) == 2);
}

static void devices_lv_label_6_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_node2_state) == 0 ? "Not connected" : lv_subject_get_string(subject_node2_mac));
}

