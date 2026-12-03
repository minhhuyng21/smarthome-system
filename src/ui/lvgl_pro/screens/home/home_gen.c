/**
 * @file home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_gen.h"
#include "../../esp32_screen.h"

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

lv_obj_t * home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_light_off;
    static lv_style_t style_light_on;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_light_off);
        lv_style_init(&style_light_on);

        lv_style_set_bg_color(&style_light_off, lv_color_hex(0x4B5563));
        lv_style_set_radius(&style_light_off, 16);
        lv_style_set_border_width(&style_light_off, 0);
        lv_style_set_bg_color(&style_light_on, lv_color_hex(0x16A34A));
        lv_style_set_radius(&style_light_on, 16);
        lv_style_set_border_width(&style_light_on, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "home_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x111827), 0);

        lv_obj_t * btn_light = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_light, "btn_light");
        lv_obj_set_x(btn_light, 150);
        lv_obj_set_y(btn_light, 115);
        lv_obj_set_width(btn_light, 180);
        lv_obj_set_height(btn_light, 90);
        lv_obj_set_checkable(btn_light, true);
        lv_obj_add_style(btn_light, &style_light_off, 0);
        lv_obj_add_style(btn_light, &style_light_on, LV_STATE_CHECKED);
        lv_obj_bind_state_if_eq(btn_light, light_status, LV_STATE_CHECKED, 1);
        lv_obj_add_subject_toggle_event(btn_light, light_status, LV_EVENT_CLICKED);
        lv_obj_t * lv_label_0 = lv_label_create(btn_light);
        lv_label_set_text(lv_label_0, "OFF");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xFFFFFF), 0);
        lv_obj_bind_flag_if_eq(lv_label_0, light_status, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_1 = lv_label_create(btn_light);
        lv_label_set_text(lv_label_1, "ON");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xFFFFFF), 0);
        lv_obj_bind_flag_if_eq(lv_label_1, light_status, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_add_event_cb(btn_light, on_relay_toggled, LV_EVENT_CLICKED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

