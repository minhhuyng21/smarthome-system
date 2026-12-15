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
    static lv_style_t s_status;
    static lv_style_t s_t14;
    static lv_style_t s_t28;
    static lv_style_t s_stack;
    static lv_style_t s_btn;
    static lv_style_t s_btn_pressed;

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t s_btn_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_btn_trans_dsc;
        static const lv_style_prop_t s_btn_pressed_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_btn_pressed_trans_dsc;


        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_status);
        lv_style_init(&s_t14);
        lv_style_init(&s_t28);
        lv_style_init(&s_stack);
        lv_style_init(&s_btn);
        lv_style_init(&s_btn_pressed);

        lv_style_set_bg_color(&s_bg, C_SCREEN);
        lv_style_set_bg_opa(&s_bg, 255);
        lv_style_set_pad_all(&s_bg, 0);
        lv_style_set_border_width(&s_bg, 0);
        lv_style_set_text_color(&s_status, C_DIM);
        lv_style_set_text_font(&s_status, font_14);
        lv_style_set_text_color(&s_t14, C_STRIP_TXT);
        lv_style_set_text_font(&s_t14, font_14);
        lv_style_set_text_color(&s_t28, C_STRIP_TXT);
        lv_style_set_text_font(&s_t28, font_28);
        lv_style_set_bg_opa(&s_stack, 0);
        lv_style_set_border_width(&s_stack, 0);
        lv_style_set_pad_all(&s_stack, 0);
        lv_style_set_pad_row(&s_stack, 6);
        lv_style_set_bg_color(&s_btn, C_TEAL);
        lv_style_set_bg_opa(&s_btn, 255);
        lv_style_set_radius(&s_btn, 14);
        lv_style_set_border_width(&s_btn, 0);
        lv_style_set_pad_all(&s_btn, 0);
        lv_style_transition_dsc_init(&s_btn_trans_dsc, s_btn_trans_props, lv_anim_path_linear, 200, 0, NULL);
        lv_style_set_transition(&s_btn, &s_btn_trans_dsc);
        lv_style_set_opa(&s_btn_pressed, 190);
        lv_style_set_translate_y(&s_btn_pressed, 2);
        lv_style_transition_dsc_init(&s_btn_pressed_trans_dsc, s_btn_pressed_trans_props, lv_anim_path_linear, 80, 0, NULL);
        lv_style_set_transition(&s_btn_pressed, &s_btn_pressed_trans_dsc);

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
        lv_obj_set_y(lv_label_0, 10);
        lv_label_set_text(lv_label_0, "ESP-HUB 192.168.1.42");
        lv_obj_add_style(lv_label_0, &s_status, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_1, 16);
        lv_obj_set_y(lv_label_1, 30);
        lv_label_set_text(lv_label_1, "Settings");
        lv_obj_add_style(lv_label_1, &s_t28, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_obj_1, -16);
        lv_obj_set_y(lv_obj_1, 30);
        lv_obj_set_width(lv_obj_1, 112);
        lv_obj_set_height(lv_obj_1, 32);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &s_btn, 0);
        lv_obj_add_style(lv_obj_1, &s_btn_pressed, LV_STATE_PRESSED);
        lv_obj_add_screen_load_event(lv_obj_1, LV_EVENT_CLICKED, home, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, 300, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_2, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_2, "< Home");
        lv_obj_add_style(lv_label_2, &s_t14, 0);

        lv_obj_t * stack = lv_obj_create(lv_obj_0);
        lv_obj_set_name(stack, "stack");
        lv_obj_set_x(stack, 16);
        lv_obj_set_y(stack, 74);
        lv_obj_set_width(stack, 448);
        lv_obj_set_height(stack, 230);
        lv_obj_set_flex_flow(stack, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_scrollable(stack, false);
        lv_obj_add_style(stack, &s_stack, 0);
        home_card_create(stack, 0, "light", "Light", "1/3 ON", "2 rooms - tap to switch", "ACTIVE 01/04");

        home_card_create(stack, 1, "wifi", "Wifi setup", "CONNECTED", "scan 2 QR to set up", "ACTIVE 02/04");

        home_card_create(stack, 2, "node", "Nodes", "1 ONLINE", "ESP-NOW - ch 6", "ACTIVE 03/04");

        home_card_create(stack, 3, "sys", "System", "v0.1", "HomeKit paired", "ACTIVE 04/04");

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

