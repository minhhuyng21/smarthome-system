/**
 * @file esp32_screen_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "esp32_screen.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t esp32_screen_target = ESP32_SCREEN_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

lv_obj_t * home = NULL;
lv_obj_t * pair = NULL;
lv_obj_t * settings = NULL;
lv_obj_t * wifi_setup = NULL;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_14;
extern lv_font_t font_14_data;
lv_font_t * font_20;
extern lv_font_t font_20_data;
lv_font_t * font_28;
extern lv_font_t font_28_data;

/*----------------
 * Images
 *----------------*/



/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_active;
lv_subject_t * subject_light1_on;
lv_subject_t * subject_light2_on;
lv_subject_t * subject_hk_state;
lv_subject_t * subject_hk_code;
lv_subject_t * subject_hk_qr;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void esp32_screen_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if ESP32_SCREEN_CHECK_COMPILE_TARGET(ESP32_SCREEN_TARGET_ALL)
    if (esp32_screen_check_target(ESP32_SCREEN_TARGET_ALL)) {
        if (!font_14) {
            /* font_14 */
            /* get font 'font_14' from a C array */
            font_14 = &font_14_data;

        }
        if (!font_20) {
            /* font_20 */
            /* get font 'font_20' from a C array */
            font_20 = &font_20_data;

        }
        if (!font_28) {
            /* font_28 */
            /* get font 'font_28' from a C array */
            font_28 = &font_28_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/



    /*----------------
     * Global styles
     *----------------*/

    /*----------------
     * Subjects
     *----------------*/
    subject_active = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_active, 0);
    subject_light1_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_light1_on, 0);
    lv_subject_set_max_value_int(subject_light1_on, 1);
    lv_subject_set_int(subject_light1_on, 1);
    subject_light2_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_light2_on, 0);
    lv_subject_set_max_value_int(subject_light2_on, 1);
    lv_subject_set_int(subject_light2_on, 0);
    subject_hk_state = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hk_state, 0);
    lv_subject_set_max_value_int(subject_hk_state, 3);
    lv_subject_set_int(subject_hk_state, 1);
    static char subject_hk_code_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_hk_code_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_hk_code = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_hk_code, subject_hk_code_buf, subject_hk_code_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_hk_code, "210-12-008");
    static char subject_hk_qr_buf[UI_SUBJECT_STRING_LENGTH];
    static char subject_hk_qr_prev_buf[UI_SUBJECT_STRING_LENGTH];
    subject_hk_qr = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(subject_hk_qr, subject_hk_qr_buf, subject_hk_qr_prev_buf, UI_SUBJECT_STRING_LENGTH);
    lv_subject_set_string(subject_hk_qr, "X-HM://0023TFX2GESPS");

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_14, "font_14");
    check_font(&font_20, "font_20");
    check_font(&font_28, "font_28");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_14", font_14);
    lv_xml_register_font(NULL, "font_20", font_20);
    lv_xml_register_font(NULL, "font_28", font_28);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_active", subject_active);
    lv_xml_register_subject(NULL, "subject_light1_on", subject_light1_on);
    lv_xml_register_subject(NULL, "subject_light2_on", subject_light2_on);
    lv_xml_register_subject(NULL, "subject_hk_state", subject_hk_state);
    lv_xml_register_subject(NULL, "subject_hk_code", subject_hk_code);
    lv_xml_register_subject(NULL, "subject_hk_qr", subject_hk_qr);

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
    /* Create all the permanent screens first so that they can reference each other */
    home = lv_obj_create(NULL);
    pair = lv_obj_create(NULL);
    settings = lv_obj_create(NULL);
    wifi_setup = lv_obj_create(NULL);

    home_create();
    pair_create();
    settings_create();
    wifi_setup_create();
#endif
}

void esp32_screen_set_target(uint32_t target)
{
    esp32_screen_target = target;
}

uint32_t esp32_screen_get_target(void)
{
    return esp32_screen_target;
}

bool esp32_screen_check_target(uint32_t target)
{
    return (esp32_screen_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}