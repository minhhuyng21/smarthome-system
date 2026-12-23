/**
 * @file home_card_gen.h
 */

#ifndef LVGL_PRO_HOME_CARD_GEN_H
#define LVGL_PRO_HOME_CARD_GEN_H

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

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef enum {
    HOME_CARD_TIMELINE_TL_ACTIVE = 0,
    _HOME_CARD_TIMELINE_CNT = 1
}home_card_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * home_card_create(lv_obj_t * parent, int32_t index, const char * key, const char * title, const char * stat, const char * desc, const char * tag);
/**
 * Set the `stat` property of a home_card, and notify everything bound to it.
 * @param obj       pointer to a home_card, or to any widget inside one
 * @param stat  the new value. It is copied, so it need not stay alive
 */
void home_card_set_stat(lv_obj_t * obj, const char * stat);

/**
 * Get the current `stat` property of a home_card.
 * @param obj       pointer to a home_card, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a home_card
 */
const char * home_card_get_stat(lv_obj_t * obj);

/**
 * Get a timeline of a home_card
 * @param obj          pointer to a home_card component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * home_card_get_timeline(lv_obj_t * obj, home_card_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_HOME_CARD_GEN_H*/