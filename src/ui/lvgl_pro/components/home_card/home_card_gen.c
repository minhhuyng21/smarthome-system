/**
 * @file home_card_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_card_gen.h"
#include "../../esp32_screen.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef HOME_CARD_STRING_LEN
    #define HOME_CARD_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * stat;
    char stat_buf[HOME_CARD_STRING_LEN];
    char stat_prev_buf[HOME_CARD_STRING_LEN];

    /* A plain <prop> a binding froze. The runtime inlines it, because it
     * re-parses the view per instance; the generator compiles once, so the value
     * is kept here and read back in the callback. A plain field, not a subject:
     * nothing ever notifies on it. */
    int32_t index_snapshot;

    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;

    /* One bit per `{…}` trigger, so only a false-to-true edge fires */
    uint8_t play_timeline_event_lv_obj_0_prev : 1;
    uint8_t play_timeline_event_lv_obj_0_2_prev : 1;
} home_card_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_tl_active_create(lv_obj_t * obj);

static uint32_t home_card_get_instance_event;
static void home_card_get_instance_cb(lv_event_t * e);
static home_card_t * home_card_get_instance(lv_obj_t * obj);
static void home_card_destroy_instance(home_card_t * inst);
static void home_card_delete_cb(lv_event_t * e);
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t home_card_play_timeline_event_trigger_code;
/* Private event code for a condition trigger. One per XML element, never per
 * instance, so it cannot run away. */
static lv_event_code_t home_card_play_timeline_event_trigger_code_2;
static void home_card_strip_stat_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_card_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_card_set_subject_cb(lv_event_t * e);
static void home_card_lv_obj_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject);
static void home_card_lv_obj_0_play_timeline_event_cond_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * home_card_create(lv_obj_t * parent, int32_t index, const char * key, const char * title, const char * stat, const char * desc, const char * tag)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t s_card;
    static lv_style_t s_card_pressed;
    static lv_style_t s_orange;
    static lv_style_t s_group;
    static lv_style_t s_strip_title;
    static lv_style_t s_strip_stat;
    static lv_style_t s_big_small;
    static lv_style_t s_big_title;

    static bool style_inited = false;

    if (!style_inited) {
        static const lv_style_prop_t s_card_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_card_trans_dsc;
        static const lv_style_prop_t s_card_pressed_trans_props[] = {LV_STYLE_OPA, LV_STYLE_TRANSLATE_Y, 0};
        static lv_style_transition_dsc_t s_card_pressed_trans_dsc;


        /*Init all styles*/
        lv_style_init(&s_card);
        lv_style_init(&s_card_pressed);
        lv_style_init(&s_orange);
        lv_style_init(&s_group);
        lv_style_init(&s_strip_title);
        lv_style_init(&s_strip_stat);
        lv_style_init(&s_big_small);
        lv_style_init(&s_big_title);

        lv_style_set_bg_color(&s_card, C_TEAL);
        lv_style_set_bg_opa(&s_card, 255);
        lv_style_set_radius(&s_card, 20);
        lv_style_set_border_width(&s_card, 0);
        lv_style_set_pad_all(&s_card, 0);
        lv_style_transition_dsc_init(&s_card_trans_dsc, s_card_trans_props, lv_anim_path_linear, 180, 0, NULL);
        lv_style_set_transition(&s_card, &s_card_trans_dsc);
        lv_style_set_opa(&s_card_pressed, 190);
        lv_style_set_translate_y(&s_card_pressed, 2);
        lv_style_transition_dsc_init(&s_card_pressed_trans_dsc, s_card_pressed_trans_props, lv_anim_path_linear, 80, 0, NULL);
        lv_style_set_transition(&s_card_pressed, &s_card_pressed_trans_dsc);
        lv_style_set_bg_color(&s_orange, C_ACCENT);
        lv_style_set_bg_opa(&s_orange, 0);
        lv_style_set_radius(&s_orange, 20);
        lv_style_set_border_width(&s_orange, 0);
        lv_style_set_bg_opa(&s_group, 0);
        lv_style_set_border_width(&s_group, 0);
        lv_style_set_pad_all(&s_group, 0);
        lv_style_set_opa(&s_group, 0);
        lv_style_set_text_color(&s_strip_title, C_STRIP_TXT);
        lv_style_set_text_font(&s_strip_title, font_14);
        lv_style_set_text_color(&s_strip_stat, C_DIM);
        lv_style_set_text_font(&s_strip_stat, font_14);
        lv_style_set_text_color(&s_big_small, C_INK);
        lv_style_set_text_font(&s_big_small, font_14);
        lv_style_set_text_color(&s_big_title, C_INK);
        lv_style_set_text_font(&s_big_title, font_28);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(home_card_get_instance_event == 0) home_card_get_instance_event = lv_event_register_id();
    home_card_t * inst = lv_malloc(sizeof(home_card_t));
    lv_memzero(inst, sizeof(home_card_t));
    inst->stat = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->stat, inst->stat_buf, inst->stat_prev_buf, HOME_CARD_STRING_LEN);
    lv_subject_set_string(inst->stat, stat);
    inst->index_snapshot = index;

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "home_card_#");
        lv_obj_add_event_cb(lv_obj_0, home_card_get_instance_cb, home_card_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 36);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &s_card, 0);
        lv_obj_add_style(lv_obj_0, &s_card_pressed, LV_STATE_PRESSED);
        lv_obj_t * orange = lv_obj_create(lv_obj_0);
        lv_obj_set_name(orange, "orange");
        lv_obj_set_width(orange, lv_pct(100));
        lv_obj_set_height(orange, lv_pct(100));
        lv_obj_set_clickable(orange, false);
        lv_obj_set_scrollable(orange, false);
        lv_obj_add_style(orange, &s_orange, 0);

        lv_obj_t * strip_title = lv_label_create(lv_obj_0);
        lv_obj_set_name(strip_title, "strip_title");
        lv_obj_set_align(strip_title, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(strip_title, 18);
        lv_obj_set_y(strip_title, 0);
        lv_label_set_text(strip_title, title);
        lv_obj_add_style(strip_title, &s_strip_title, 0);

        lv_obj_t * strip_stat = lv_label_create(lv_obj_0);
        lv_obj_set_name(strip_stat, "strip_stat");
        lv_obj_set_align(strip_stat, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(strip_stat, -18);
        lv_obj_set_y(strip_stat, 0);
        lv_subject_add_observer_obj(inst->stat, home_card_strip_stat_text_binding_cb, strip_stat, inst);
        lv_obj_add_style(strip_stat, &s_strip_stat, 0);

        lv_obj_t * big = lv_obj_create(lv_obj_0);
        lv_obj_set_name(big, "big");
        lv_obj_set_width(big, lv_pct(100));
        lv_obj_set_height(big, lv_pct(100));
        lv_obj_set_clickable(big, false);
        lv_obj_set_scrollable(big, false);
        lv_obj_add_style(big, &s_group, 0);
        lv_obj_t * lv_label_0 = lv_label_create(big);
        lv_obj_set_x(lv_label_0, 18);
        lv_obj_set_y(lv_label_0, 20);
        lv_label_set_text(lv_label_0, title);
        lv_obj_add_style(lv_label_0, &s_big_title, 0);

        lv_obj_t * lv_label_1 = lv_label_create(big);
        lv_obj_set_align(lv_label_1, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(lv_label_1, 18);
        lv_obj_set_y(lv_label_1, -18);
        lv_label_set_text(lv_label_1, desc);
        lv_obj_add_style(lv_label_1, &s_big_small, 0);

        lv_obj_t * lv_label_2 = lv_label_create(big);
        lv_obj_set_align(lv_label_2, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(lv_label_2, -18);
        lv_obj_set_y(lv_label_2, -18);
        lv_subject_add_observer_obj(inst->stat, home_card_lv_label_2_text_binding_cb, lv_label_2, inst);
        lv_obj_add_style(lv_label_2, &s_big_small, 0);

        lv_obj_add_event_cb(lv_obj_0, home_card_set_subject_cb, LV_EVENT_CLICKED, inst);
        if(home_card_play_timeline_event_trigger_code == 0) home_card_play_timeline_event_trigger_code = lv_event_register_id();
        if(home_card_play_timeline_event_trigger_code_2 == 0) home_card_play_timeline_event_trigger_code_2 = lv_event_register_id();

        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _HOME_CARD_TIMELINE_CNT);
        at_array[HOME_CARD_TIMELINE_TL_ACTIVE] = timeline_tl_active_create(lv_obj_0);
        inst->timelines = at_array;

        lv_obj_add_play_timeline_event(lv_obj_0, home_card_play_timeline_event_trigger_code, home_card_get_timeline(lv_obj_0, HOME_CARD_TIMELINE_TL_ACTIVE), 0, false);
        lv_subject_add_observer_obj(subject_active, home_card_lv_obj_0_play_timeline_event_cond_cb, lv_obj_0, inst);
        lv_obj_add_play_timeline_event(lv_obj_0, home_card_play_timeline_event_trigger_code_2, home_card_get_timeline(lv_obj_0, HOME_CARD_TIMELINE_TL_ACTIVE), 0, true);
        lv_subject_add_observer_obj(subject_active, home_card_lv_obj_0_play_timeline_event_cond_cb_2, lv_obj_0, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, home_card_delete_cb, LV_EVENT_DELETE, inst);
    else home_card_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void home_card_set_stat(lv_obj_t * obj, const char * stat)
{
    home_card_t * inst = home_card_get_instance(obj);
    if(inst) lv_subject_set_string(inst->stat, stat);
}

const char * home_card_get_stat(lv_obj_t * obj)
{
    home_card_t * inst = home_card_get_instance(obj);
    return inst ? lv_subject_get_string(inst->stat) : NULL;
}

lv_anim_timeline_t * home_card_get_timeline(lv_obj_t * obj, home_card_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _HOME_CARD_TIMELINE_CNT) {
        LV_LOG_WARN("home_card has no timeline with %d ID", timeline_id);
        return NULL;
    }

    home_card_t * inst = home_card_get_instance(obj);
    return inst ? inst->timelines[timeline_id] : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Helper function to execute animations */
static void int_anim_exec_cb(lv_anim_t * a, int32_t v)
{
    uint32_t data = (lv_uintptr_t)lv_anim_get_user_data(a);
    lv_style_prop_t prop = data >> 24;
    lv_style_selector_t selector = data & 0x00ffffff;

    lv_style_value_t style_value;
    style_value.num = v;
    lv_obj_set_local_style_prop(a->var, prop, style_value, selector);
}

static lv_anim_timeline_t * timeline_tl_active_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_HEIGHT & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, obj);
    lv_anim_set_values(&a, 36, 108);
    lv_anim_set_duration(&a, 320);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_BG_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "orange"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 320);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "strip_title"));
    lv_anim_set_values(&a, 255, 0);
    lv_anim_set_duration(&a, 150);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "strip_stat"));
    lv_anim_set_values(&a, 255, 0);
    lv_anim_set_duration(&a, 150);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "big"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 200);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 120, &a);

    return at;
}

static void home_card_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static home_card_t * home_card_get_instance(lv_obj_t * obj)
{
    home_card_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, home_card_get_instance_event, &inst);
    }
    return inst;
}

static void home_card_destroy_instance(home_card_t * inst)
{
    lv_subject_delete(inst->stat);
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void home_card_delete_cb(lv_event_t * e)
{
    home_card_destroy_instance(lv_event_get_user_data(e));
}

static void home_card_strip_stat_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    home_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->stat));
}

static void home_card_lv_label_2_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    home_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->stat));
}

static void home_card_set_subject_cb(lv_event_t * e)
{
    home_card_t * inst = lv_event_get_user_data(e);
    lv_subject_set_int(subject_active, inst->index_snapshot);
}

static void home_card_lv_obj_0_play_timeline_event_cond_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    home_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_subject_get_int(subject_active) == inst->index_snapshot);
    if(now && !inst->play_timeline_event_lv_obj_0_prev) lv_obj_send_event(obj, home_card_play_timeline_event_trigger_code, NULL);
    inst->play_timeline_event_lv_obj_0_prev = now;
}

static void home_card_lv_obj_0_play_timeline_event_cond_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    home_card_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    bool now = (lv_subject_get_int(subject_active) != inst->index_snapshot);
    if(now && !inst->play_timeline_event_lv_obj_0_2_prev) lv_obj_send_event(obj, home_card_play_timeline_event_trigger_code_2, NULL);
    inst->play_timeline_event_lv_obj_0_2_prev = now;
}

