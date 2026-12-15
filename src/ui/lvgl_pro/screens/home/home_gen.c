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

static lv_style_t * home_s_card_on_ref; /* set in create(), read by a binding callback */
static lv_style_t * home_s_t14_on_ref; /* set in create(), read by a binding callback */
static lv_style_t * home_s_t28_on_ref; /* set in create(), read by a binding callback */
static lv_style_t * home_s_pill_on_ref; /* set in create(), read by a binding callback */
static lv_style_t * home_s_pill_t_on_ref; /* set in create(), read by a binding callback */
static lv_style_t * home_s_t20_on_ref; /* set in create(), read by a binding callback */
static void home_lv_obj_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_set_subject_cb(lv_event_t * e);
static void home_set_subject_cb_2(lv_event_t * e);
static void home_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_6_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_8_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_set_subject_cb_3(lv_event_t * e);
static void home_lv_label_9_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_10_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_11_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_11_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_obj_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_set_subject_cb_4(lv_event_t * e);
static void home_lv_label_12_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_13_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_13_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_obj_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_14_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_lv_label_14_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");

    static bool screen_created = false;
    if (screen_created) {
        LV_LOG_WARN("`home` is already initialized as a permanent screen. Returning with no change.");
        return home;
    }

    static lv_style_t s_bg;
    static lv_style_t s_status;
    static lv_style_t s_card;
    static lv_style_t s_card_on;
    static lv_style_t s_card_pressed;
    static lv_style_t s_t14;
    static lv_style_t s_t14_on;
    static lv_style_t s_t20;
    static lv_style_t s_t20_on;
    static lv_style_t s_t28;
    static lv_style_t s_t28_on;
    static lv_style_t s_pill;
    static lv_style_t s_pill_big;
    static lv_style_t s_pill_on;
    static lv_style_t s_pill_t14;
    static lv_style_t s_pill_t28;
    static lv_style_t s_pill_t_on;

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t s_card_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_card_trans_dsc;
        static const lv_style_prop_t s_card_pressed_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_card_pressed_trans_dsc;


        /*Init all styles*/
        lv_style_init(&s_bg);
        lv_style_init(&s_status);
        lv_style_init(&s_card);
        lv_style_init(&s_card_on);
        lv_style_init(&s_card_pressed);
        lv_style_init(&s_t14);
        lv_style_init(&s_t14_on);
        lv_style_init(&s_t20);
        lv_style_init(&s_t20_on);
        lv_style_init(&s_t28);
        lv_style_init(&s_t28_on);
        lv_style_init(&s_pill);
        lv_style_init(&s_pill_big);
        lv_style_init(&s_pill_on);
        lv_style_init(&s_pill_t14);
        lv_style_init(&s_pill_t28);
        lv_style_init(&s_pill_t_on);

        lv_style_set_bg_color(&s_bg, C_SCREEN);
        lv_style_set_bg_opa(&s_bg, 255);
        lv_style_set_pad_all(&s_bg, 0);
        lv_style_set_border_width(&s_bg, 0);
        lv_style_set_text_color(&s_status, C_DIM);
        lv_style_set_text_font(&s_status, font_14);
        lv_style_set_bg_color(&s_card, C_TEAL);
        lv_style_set_bg_opa(&s_card, 255);
        lv_style_set_radius(&s_card, 14);
        lv_style_set_border_width(&s_card, 0);
        lv_style_set_pad_all(&s_card, 0);
        lv_style_transition_dsc_init(&s_card_trans_dsc, s_card_trans_props, lv_anim_path_linear, 200, 0, NULL);
        lv_style_set_transition(&s_card, &s_card_trans_dsc);
        lv_style_set_bg_color(&s_card_on, C_ACCENT);
        lv_style_set_opa(&s_card_pressed, 190);
        lv_style_set_translate_y(&s_card_pressed, 2);
        lv_style_transition_dsc_init(&s_card_pressed_trans_dsc, s_card_pressed_trans_props, lv_anim_path_linear, 80, 0, NULL);
        lv_style_set_transition(&s_card_pressed, &s_card_pressed_trans_dsc);
        lv_style_set_text_color(&s_t14, C_STRIP_TXT);
        lv_style_set_text_font(&s_t14, font_14);
        lv_style_set_text_color(&s_t14_on, C_INK);
        lv_style_set_text_color(&s_t20, C_STRIP_TXT);
        lv_style_set_text_font(&s_t20, font_20);
        lv_style_set_text_color(&s_t20_on, C_INK);
        lv_style_set_text_color(&s_t28, C_STRIP_TXT);
        lv_style_set_text_font(&s_t28, font_28);
        lv_style_set_text_color(&s_t28_on, C_INK);
        lv_style_set_bg_color(&s_pill, C_SCREEN);
        lv_style_set_bg_opa(&s_pill, 255);
        lv_style_set_radius(&s_pill, 15);
        lv_style_set_border_width(&s_pill, 0);
        lv_style_set_pad_all(&s_pill, 0);
        lv_style_set_radius(&s_pill_big, 26);
        lv_style_set_bg_color(&s_pill_on, C_INK);
        lv_style_set_text_color(&s_pill_t14, C_DIM);
        lv_style_set_text_font(&s_pill_t14, font_14);
        lv_style_set_text_color(&s_pill_t28, C_DIM);
        lv_style_set_text_font(&s_pill_t28, font_28);
        lv_style_set_text_color(&s_pill_t_on, C_ACCENT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = home;
        lv_obj_set_name_static(lv_obj_0, "home_#");

        lv_obj_add_style(lv_obj_0, &s_bg, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_0, 16);
        lv_obj_set_y(lv_label_0, 10);
        lv_label_set_text(lv_label_0, "ESP-HUB 192.168.1.42");
        lv_obj_add_style(lv_label_0, &s_status, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_label_1, -16);
        lv_obj_set_y(lv_label_1, 10);
        lv_label_set_text(lv_label_1, "WIFI OK - HOMEKIT PAIRED");
        lv_obj_add_style(lv_label_1, &s_status, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_obj_set_x(lv_label_2, 16);
        lv_obj_set_y(lv_label_2, 30);
        lv_label_set_text(lv_label_2, "Home");
        lv_obj_add_style(lv_label_2, &s_t28, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_obj_1, -16);
        lv_obj_set_y(lv_obj_1, 30);
        lv_obj_set_width(lv_obj_1, 112);
        lv_obj_set_height(lv_obj_1, 32);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &s_card, 0);
        lv_obj_add_style(lv_obj_1, &s_card_pressed, LV_STATE_PRESSED);
        lv_obj_add_screen_load_event(lv_obj_1, LV_EVENT_CLICKED, settings, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 300, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_obj_set_align(lv_label_3, LV_ALIGN_CENTER);
        lv_label_set_text(lv_label_3, "Settings >");
        lv_obj_add_style(lv_label_3, &s_t14, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_2, 16);
        lv_obj_set_y(lv_obj_2, 74);
        lv_obj_set_width(lv_obj_2, 219);
        lv_obj_set_height(lv_obj_2, 230);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &s_card, 0);
        lv_obj_add_style(lv_obj_2, &s_card_on, 0);
        home_s_card_on_ref = &s_card_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_obj_2_style_enabled_cb, lv_obj_2, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_obj_2_style_enabled_cb, lv_obj_2, NULL);
        lv_obj_add_style(lv_obj_2, &s_card_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(lv_obj_2, home_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(lv_obj_2, home_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_4, 16);
        lv_obj_set_y(lv_label_4, 16);
        lv_label_set_text(lv_label_4, "QUICK CONTROL");
        lv_obj_add_style(lv_label_4, &s_t14, 0);
        lv_obj_add_style(lv_label_4, &s_t14_on, 0);
        home_s_t14_on_ref = &s_t14_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_4_style_enabled_cb, lv_label_4, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_4_style_enabled_cb, lv_label_4, NULL);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_5, 16);
        lv_obj_set_y(lv_label_5, 38);
        lv_label_set_text(lv_label_5, "Lights");
        lv_obj_add_style(lv_label_5, &s_t28, 0);
        lv_obj_add_style(lv_label_5, &s_t28_on, 0);
        home_s_t28_on_ref = &s_t28_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_5_style_enabled_cb, lv_label_5, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_5_style_enabled_cb, lv_label_5, NULL);

        lv_obj_t * lv_label_6 = lv_label_create(lv_obj_2);
        lv_obj_set_x(lv_label_6, 16);
        lv_obj_set_y(lv_label_6, 78);
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_6_text_binding_cb, lv_label_6, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_6_text_binding_cb, lv_label_6, NULL);
        lv_obj_add_style(lv_label_6, &s_t14, 0);
        lv_obj_add_style(lv_label_6, &s_t14_on, 0);
        home_s_t14_on_ref = &s_t14_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_6_style_enabled_cb, lv_label_6, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_6_style_enabled_cb, lv_label_6, NULL);

        lv_obj_t * lv_label_7 = lv_label_create(lv_obj_2);
        lv_obj_set_align(lv_label_7, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_7, 16);
        lv_obj_set_y(lv_label_7, -80);
        lv_label_set_text(lv_label_7, "TAP TO SWITCH ALL");
        lv_obj_add_style(lv_label_7, &s_t14, 0);
        lv_obj_add_style(lv_label_7, &s_t14_on, 0);
        home_s_t14_on_ref = &s_t14_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_7_style_enabled_cb, lv_label_7, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_7_style_enabled_cb, lv_label_7, NULL);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_obj_3, 16);
        lv_obj_set_y(lv_obj_3, -16);
        lv_obj_set_width(lv_obj_3, 187);
        lv_obj_set_height(lv_obj_3, 52);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &s_pill, 0);
        lv_obj_add_style(lv_obj_3, &s_pill_big, 0);
        lv_obj_add_style(lv_obj_3, &s_pill_on, 0);
        home_s_pill_on_ref = &s_pill_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_obj_3_style_enabled_cb, lv_obj_3, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_obj_3_style_enabled_cb, lv_obj_3, NULL);
        lv_obj_t * lv_label_8 = lv_label_create(lv_obj_3);
        lv_obj_set_align(lv_label_8, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_8_text_binding_cb, lv_label_8, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_8_text_binding_cb, lv_label_8, NULL);
        lv_obj_add_style(lv_label_8, &s_pill_t28, 0);
        lv_obj_add_style(lv_label_8, &s_pill_t_on, 0);
        home_s_pill_t_on_ref = &s_pill_t_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_8_style_enabled_cb, lv_label_8, NULL);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_8_style_enabled_cb, lv_label_8, NULL);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_4, 245);
        lv_obj_set_y(lv_obj_4, 74);
        lv_obj_set_width(lv_obj_4, 219);
        lv_obj_set_height(lv_obj_4, 110);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &s_card, 0);
        lv_obj_add_style(lv_obj_4, &s_card_on, 0);
        home_s_card_on_ref = &s_card_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_obj_4_style_enabled_cb, lv_obj_4, NULL);
        lv_obj_add_style(lv_obj_4, &s_card_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(lv_obj_4, home_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_4);
        lv_obj_set_x(lv_label_9, 16);
        lv_obj_set_y(lv_label_9, 12);
        lv_label_set_text(lv_label_9, "Living Room");
        lv_obj_add_style(lv_label_9, &s_t20, 0);
        lv_obj_add_style(lv_label_9, &s_t20_on, 0);
        home_s_t20_on_ref = &s_t20_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_9_style_enabled_cb, lv_label_9, NULL);

        lv_obj_t * lv_label_10 = lv_label_create(lv_obj_4);
        lv_obj_set_x(lv_label_10, 16);
        lv_obj_set_y(lv_label_10, 42);
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_10_text_binding_cb, lv_label_10, NULL);
        lv_obj_add_style(lv_label_10, &s_t14, 0);
        lv_obj_add_style(lv_label_10, &s_t14_on, 0);
        home_s_t14_on_ref = &s_t14_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_10_style_enabled_cb, lv_label_10, NULL);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_4);
        lv_obj_set_align(lv_obj_5, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_obj_5, 16);
        lv_obj_set_y(lv_obj_5, -14);
        lv_obj_set_width(lv_obj_5, 72);
        lv_obj_set_height(lv_obj_5, 30);
        lv_obj_set_clickable(lv_obj_5, false);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &s_pill, 0);
        lv_obj_add_style(lv_obj_5, &s_pill_on, 0);
        home_s_pill_on_ref = &s_pill_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_obj_5_style_enabled_cb, lv_obj_5, NULL);
        lv_obj_t * lv_label_11 = lv_label_create(lv_obj_5);
        lv_obj_set_align(lv_label_11, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_11_text_binding_cb, lv_label_11, NULL);
        lv_obj_add_style(lv_label_11, &s_pill_t14, 0);
        lv_obj_add_style(lv_label_11, &s_pill_t_on, 0);
        home_s_pill_t_on_ref = &s_pill_t_on;
        lv_subject_add_observer_obj(subject_living_on, home_lv_label_11_style_enabled_cb, lv_label_11, NULL);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_0);
        lv_obj_set_x(lv_obj_6, 245);
        lv_obj_set_y(lv_obj_6, 194);
        lv_obj_set_width(lv_obj_6, 219);
        lv_obj_set_height(lv_obj_6, 110);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &s_card, 0);
        lv_obj_add_style(lv_obj_6, &s_card_on, 0);
        home_s_card_on_ref = &s_card_on;
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_obj_6_style_enabled_cb, lv_obj_6, NULL);
        lv_obj_add_style(lv_obj_6, &s_card_pressed, LV_STATE_PRESSED);
        lv_obj_add_event_cb(lv_obj_6, home_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_12 = lv_label_create(lv_obj_6);
        lv_obj_set_x(lv_label_12, 16);
        lv_obj_set_y(lv_label_12, 12);
        lv_label_set_text(lv_label_12, "Bedroom");
        lv_obj_add_style(lv_label_12, &s_t20, 0);
        lv_obj_add_style(lv_label_12, &s_t20_on, 0);
        home_s_t20_on_ref = &s_t20_on;
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_12_style_enabled_cb, lv_label_12, NULL);

        lv_obj_t * lv_label_13 = lv_label_create(lv_obj_6);
        lv_obj_set_x(lv_label_13, 16);
        lv_obj_set_y(lv_label_13, 42);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_13_text_binding_cb, lv_label_13, NULL);
        lv_obj_add_style(lv_label_13, &s_t14, 0);
        lv_obj_add_style(lv_label_13, &s_t14_on, 0);
        home_s_t14_on_ref = &s_t14_on;
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_13_style_enabled_cb, lv_label_13, NULL);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_6);
        lv_obj_set_align(lv_obj_7, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_obj_7, 16);
        lv_obj_set_y(lv_obj_7, -14);
        lv_obj_set_width(lv_obj_7, 72);
        lv_obj_set_height(lv_obj_7, 30);
        lv_obj_set_clickable(lv_obj_7, false);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &s_pill, 0);
        lv_obj_add_style(lv_obj_7, &s_pill_on, 0);
        home_s_pill_on_ref = &s_pill_on;
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_obj_7_style_enabled_cb, lv_obj_7, NULL);
        lv_obj_t * lv_label_14 = lv_label_create(lv_obj_7);
        lv_obj_set_align(lv_label_14, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_14_text_binding_cb, lv_label_14, NULL);
        lv_obj_add_style(lv_label_14, &s_pill_t14, 0);
        lv_obj_add_style(lv_label_14, &s_pill_t_on, 0);
        home_s_pill_t_on_ref = &s_pill_t_on;
        lv_subject_add_observer_obj(subject_bedroom_on, home_lv_label_14_style_enabled_cb, lv_label_14, NULL);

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

static void home_lv_obj_2_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_card_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_on, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1 ? 0 : 1);
}

static void home_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_bedroom_on, lv_subject_get_int(subject_living_on));
}

static void home_lv_label_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t14_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t28_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_6_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%s", (int)(lv_subject_get_int(subject_living_on) + lv_subject_get_int(subject_bedroom_on)), " of 2 rooms ON");
    lv_label_set_text(obj, eval_buf_1);
}

static void home_lv_label_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t14_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t14_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_obj_3_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_8_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1 ? "ON" : "OFF");
}

static void home_lv_label_8_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_t_on_ref, 0, lv_subject_get_int(subject_living_on) == 1 || lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_obj_4_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_card_on_ref, 0, lv_subject_get_int(subject_living_on) == 1);
}

static void home_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_living_on, lv_subject_get_int(subject_living_on) == 1 ? 0 : 1);
}

static void home_lv_label_9_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t20_on_ref, 0, lv_subject_get_int(subject_living_on) == 1);
}

static void home_lv_label_10_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", "2 lamps - ", (lv_subject_get_int(subject_living_on) == 1 ? "ON" : "OFF") ? "true" : "false");
    lv_label_set_text(obj, eval_buf_1);
}

static void home_lv_label_10_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t14_on_ref, 0, lv_subject_get_int(subject_living_on) == 1);
}

static void home_lv_obj_5_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_on_ref, 0, lv_subject_get_int(subject_living_on) == 1);
}

static void home_lv_label_11_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_living_on) == 1 ? "ON" : "OFF");
}

static void home_lv_label_11_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_t_on_ref, 0, lv_subject_get_int(subject_living_on) == 1);
}

static void home_lv_obj_6_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_card_on_ref, 0, lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_bedroom_on, lv_subject_get_int(subject_bedroom_on) == 1 ? 0 : 1);
}

static void home_lv_label_12_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t20_on_ref, 0, lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_13_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%s%s", "1 lamp - ", (lv_subject_get_int(subject_bedroom_on) == 1 ? "ON" : "OFF") ? "true" : "false");
    lv_label_set_text(obj, eval_buf_1);
}

static void home_lv_label_13_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_t14_on_ref, 0, lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_obj_7_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_on_ref, 0, lv_subject_get_int(subject_bedroom_on) == 1);
}

static void home_lv_label_14_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_int(subject_bedroom_on) == 1 ? "ON" : "OFF");
}

static void home_lv_label_14_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, home_s_pill_t_on_ref, 0, lv_subject_get_int(subject_bedroom_on) == 1);
}

