/**
 * @file esp32_screen_gen.h
 */

#ifndef LVGL_PRO_ESP32_SCREEN_GEN_H
#define LVGL_PRO_ESP32_SCREEN_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void esp32_screen_set_target(uint32_t target);
uint32_t esp32_screen_get_target(void);
bool esp32_screen_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define ESP32_SCREEN_TARGET_UNDEFINED  (0 << 1)
#define ESP32_SCREEN_TARGET_TARGET1    (1 << 1)
#define ESP32_SCREEN_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef ESP32_SCREEN_COMPILE_TARGET
#define ESP32_SCREEN_COMPILE_TARGET ESP32_SCREEN_TARGET_ALL
#endif

#define ESP32_SCREEN_CHECK_COMPILE_TARGET(target) (ESP32_SCREEN_COMPILE_TARGET & (target) ? 1 : 0)

#define C_SCREEN (lv_color_hex(0xffffff))
#define C_ACCENT (lv_color_hex(0x042080))
#define C_TEAL (lv_color_hex(0xdbe4f3))
#define C_INK (lv_color_hex(0xffffff))
#define C_STRIP_TXT (lv_color_hex(0x061233))
#define C_DIM (lv_color_hex(0x2f4a8a))


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t esp32_screen_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

extern lv_obj_t * home;
extern lv_obj_t * devices;
extern lv_obj_t * pair;
extern lv_obj_t * settings;
extern lv_obj_t * wifi_setup;

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_14;
extern lv_font_t * font_20;
extern lv_font_t * font_28;


/*----------------
 * Images
 *----------------*/



/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_active;
extern lv_subject_t * subject_light1_on;
extern lv_subject_t * subject_light2_on;
extern lv_subject_t * subject_hk_state;
extern lv_subject_t * subject_hk_code;
extern lv_subject_t * subject_hk_qr;
extern lv_subject_t * subject_wifi_ap;
extern lv_subject_t * subject_wifi_stat;
extern lv_subject_t * subject_node1_state;
extern lv_subject_t * subject_node2_state;
extern lv_subject_t * subject_node1_mac;
extern lv_subject_t * subject_node2_mac;
extern lv_subject_t * subject_dev_stat;
extern lv_subject_t * subject_dev_info;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void esp32_screen_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/home_card/home_card_gen.h"
#include "screens/home/home_gen.h"
#include "screens/home/settings/devices_gen.h"
#include "screens/home/settings/pair_gen.h"
#include "screens/home/settings/settings_gen.h"
#include "screens/home/settings/wifi_setup_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_ESP32_SCREEN_GEN_H*/