/*
 * RM MC02 v2 - HMI canvas internals shared with the font data objects.
 */
#ifndef RM_APP_HMI_UI_CANVAS_INTERNAL_H
#define RM_APP_HMI_UI_CANVAS_INTERNAL_H

#include <stdint.h>

#define RM_CN_FONT_SIZE 162434u
#define RM_CN_GLYPH_SIZE 0x18u
#define RM_CN_LEAD_ROWS 0x5eu
#define RM_CN_MAX_LEAD 0x47u

extern const uint8_t rm_font_cn1212[RM_CN_FONT_SIZE];

#endif /* RM_APP_HMI_UI_CANVAS_INTERNAL_H */
