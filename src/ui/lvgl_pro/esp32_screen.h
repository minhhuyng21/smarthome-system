/**
 * @file esp32_screen.h
 */

#ifndef LVGL_PRO_ESP32_SCREEN_H
#define LVGL_PRO_ESP32_SCREEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      DEFINES
 *********************/

/* Target(s) select at startup: one or more ESP32_SCREEN_TARGET_* values OR-ed together. */
#ifndef ESP32_SCREEN_COMPILE_TARGET
#define ESP32_SCREEN_COMPILE_TARGET ESP32_SCREEN_TARGET_ALL
#endif

/*********************
 *      INCLUDES
 *********************/

#include "esp32_screen_gen.h"

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void esp32_screen_init(const char * asset_path);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_ESP32_SCREEN_H*/