/*
 * RM MC02 v2 - 128x64 monochrome canvas, fonts, pictures and scroll text.
 *
 * Framebuffer layout (verified from the golden oled_draw_point):
 *   index = x * 8 + (y >> 3), bit = 1u << (y & 7)
 * i.e. one byte column per x coordinate and eight 8-pixel pages.
 *
 * Fonts: the golden ASC2-1206 (6x12) and ASC2-1608 (8x16) tables are
 * column-major with bit 7 of each byte on top.  A 6x8 variant uses the
 * first byte of every 6x12 column.  GB2312 12x12 glyphs come from the
 * golden chinese1212 library (24 bytes per glyph, 12 columns of 2 bytes).
 */
#include "rm/app/hmi.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ui_canvas_internal.h"
#include "ui_font_data.inc"

struct rm_canvas {
    rm_hal_t *hal;
    rm_hal_oled_t *oled;
    uint8_t fb[RM_UI_FB_SIZE];
    int dirty;
    int refresh_stopped;
};

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_canvas_t *rm_canvas_create(rm_hal_t *hal)
{
    rm_canvas_t *canvas = (rm_canvas_t *)calloc(1u, sizeof(*canvas));

    if (canvas == NULL) {
        return NULL;
    }
    canvas->hal = hal;
    canvas->dirty = 1;
    return canvas;
}

void rm_canvas_destroy(rm_canvas_t *canvas)
{
    if (canvas == NULL) {
        return;
    }
    rm_canvas_stop(canvas);
    free(canvas);
}

rm_err_t rm_canvas_start(rm_canvas_t *canvas)
{
    rm_err_t rc;

    if (canvas == NULL || canvas->hal == NULL) {
        return RM_ERR_PARAM;
    }
    if (canvas->oled != NULL) {
        return RM_OK;
    }
    /*
     * Golden gui_loop() calls oled_enable() (CS_ON, ioctl 0x20006b02)
     * immediately before oled_init() (open + INIT ioctl + clear).  The
     * ATSHA pause hook may have left the panel deselected, so reselect it
     * before the init sequence exactly like the golden ordering.
     */
    if (canvas->hal->ops->oled_enable != NULL) {
        (void)canvas->hal->ops->oled_enable(canvas->hal);
    }
    rc = canvas->hal->ops->oled_open(canvas->hal, &canvas->oled);
    if (rc != RM_OK) {
        canvas->oled = NULL;
        return rc;
    }
    (void)canvas->hal->ops->oled_ioctl(canvas->oled, RM_OLED_IOCTL_INIT);
    rm_canvas_clear(canvas, 0);
    return RM_OK;
}

void rm_canvas_stop(rm_canvas_t *canvas)
{
    if (canvas == NULL || canvas->oled == NULL) {
        return;
    }
    (void)canvas->hal->ops->oled_close(canvas->oled);
    canvas->oled = NULL;
}

int rm_canvas_is_open(const rm_canvas_t *canvas)
{
    return canvas != NULL && canvas->oled != NULL;
}

/* ------------------------------------------------------------------ */
/* Pixels and shapes                                                   */
/* ------------------------------------------------------------------ */

void rm_canvas_clear(rm_canvas_t *canvas, int fill)
{
    if (canvas == NULL) {
        return;
    }
    memset(canvas->fb, fill ? 0xff : 0x00, sizeof(canvas->fb));
    canvas->dirty = 1;
}

void rm_canvas_pixel(rm_canvas_t *canvas, int x, int y, int on)
{
    uint8_t mask;

    if (canvas == NULL || x < 0 || x >= RM_UI_WIDTH || y < 0 ||
        y >= RM_UI_HEIGHT) {
        return;
    }
    mask = (uint8_t)(1u << (unsigned)(y & 7));
    if (on) {
        canvas->fb[(size_t)x * 8u + (size_t)(y >> 3)] |= mask;
    } else {
        canvas->fb[(size_t)x * 8u + (size_t)(y >> 3)] &= (uint8_t)~mask;
    }
    canvas->dirty = 1;
}

void rm_canvas_invert_pixel(rm_canvas_t *canvas, int x, int y)
{
    if (canvas == NULL || x < 0 || x >= RM_UI_WIDTH || y < 0 ||
        y >= RM_UI_HEIGHT) {
        return;
    }
    canvas->fb[(size_t)x * 8u + (size_t)(y >> 3)] ^=
        (uint8_t)(1u << (unsigned)(y & 7));
    canvas->dirty = 1;
}

int rm_canvas_get_pixel(const rm_canvas_t *canvas, int x, int y)
{
    if (canvas == NULL || x < 0 || x >= RM_UI_WIDTH || y < 0 ||
        y >= RM_UI_HEIGHT) {
        return 0;
    }
    return (canvas->fb[(size_t)x * 8u + (size_t)(y >> 3)] &
            (uint8_t)(1u << (unsigned)(y & 7)))
               ? 1
               : 0;
}

void rm_canvas_hline(rm_canvas_t *canvas, int x0, int x1, int y, int on)
{
    int x;

    if (x0 > x1) {
        int tmp = x0;
        x0 = x1;
        x1 = tmp;
    }
    for (x = x0; x <= x1; x++) {
        rm_canvas_pixel(canvas, x, y, on);
    }
}

void rm_canvas_vline(rm_canvas_t *canvas, int x, int y0, int y1, int on)
{
    int y;

    if (y0 > y1) {
        int tmp = y0;
        y0 = y1;
        y1 = tmp;
    }
    for (y = y0; y <= y1; y++) {
        rm_canvas_pixel(canvas, x, y, on);
    }
}

void rm_canvas_rect(rm_canvas_t *canvas, int x0, int y0, int x1, int y1,
                    int on)
{
    rm_canvas_hline(canvas, x0, x1, y0, on);
    rm_canvas_hline(canvas, x0, x1, y1, on);
    rm_canvas_vline(canvas, x0, y0, y1, on);
    rm_canvas_vline(canvas, x1, y0, y1, on);
}

void rm_canvas_fill_rect(rm_canvas_t *canvas, int x0, int y0, int x1,
                         int y1, int on)
{
    int y;

    if (y0 > y1) {
        int tmp = y0;
        y0 = y1;
        y1 = tmp;
    }
    for (y = y0; y <= y1; y++) {
        rm_canvas_hline(canvas, x0, x1, y, on);
    }
}

void rm_canvas_invert_rect(rm_canvas_t *canvas, int x0, int y0, int x1,
                           int y1)
{
    int x;
    int y;

    if (x0 > x1) {
        int tmp = x0;
        x0 = x1;
        x1 = tmp;
    }
    if (y0 > y1) {
        int tmp = y0;
        y0 = y1;
        y1 = tmp;
    }
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            rm_canvas_invert_pixel(canvas, x, y);
        }
    }
}

/* ------------------------------------------------------------------ */
/* ASCII fonts                                                         */
/* ------------------------------------------------------------------ */

static int font_height(rm_ui_font_t font)
{
    switch (font) {
    case RM_UI_FONT_8X16:
        return 16;
    case RM_UI_FONT_6X12:
    default:
        return 12;
    }
}

static unsigned font_width(rm_ui_font_t font)
{
    return font == RM_UI_FONT_8X16 ? 8u : 6u;
}

static const uint8_t *ascii_glyph(uint8_t ch, rm_ui_font_t font,
                                  unsigned *columns, unsigned *bytes_per_col)
{
    unsigned index;

    if (ch < 0x20u || ch > 0x7eu) {
        ch = (uint8_t)'?';
    }
    index = (unsigned)(ch - 0x20u);
    if (font == RM_UI_FONT_8X16) {
        *columns = 8u;
        *bytes_per_col = 2u;
        return rm_font_8x16[index];
    }
    *columns = 6u;
    *bytes_per_col = 2u;
    return rm_font_6x12[index];
}

static void draw_glyph(rm_canvas_t *canvas, int x, int y, uint8_t ch,
                       rm_ui_font_t font, int invert, int clip_x0,
                       int clip_y0, int clip_x1, int clip_y1)
{
    const uint8_t *glyph;
    unsigned columns;
    unsigned bytes_per_col;
    unsigned visible_rows = (unsigned)font_height(font);
    unsigned col;
    unsigned page;

    if (canvas == NULL) {
        return;
    }
    glyph = ascii_glyph(ch, font, &columns, &bytes_per_col);
    for (col = 0u; col < columns; col++) {
        const uint8_t *column = glyph + col * bytes_per_col;

        for (page = 0u; page < bytes_per_col; page++) {
            uint8_t bits = column[page];
            unsigned bit;

            for (bit = 0u; bit < 8u; bit++) {
                int px = x + (int)col;
                int py = y + (int)(page * 8u + bit);
                int on;

                if (py >= y + (int)visible_rows) {
                    break;
                }
                if (px < clip_x0 || px > clip_x1 || py < clip_y0 ||
                    py > clip_y1) {
                    continue;
                }
                on = (bits & (0x80u >> bit)) ? !invert : invert;
                rm_canvas_pixel(canvas, px, py, on);
            }
        }
    }
}

int rm_canvas_char(rm_canvas_t *canvas, int x, int y, uint8_t ch,
                   rm_ui_font_t font, int invert)
{
    draw_glyph(canvas, x, y, ch, font, invert, 0, 0, RM_UI_WIDTH - 1,
               RM_UI_HEIGHT - 1);
    return x + (int)font_width(font);
}

int rm_canvas_char_box(rm_canvas_t *canvas, int x, int y, uint8_t ch,
                       rm_ui_font_t font, int invert, int clip_x0,
                       int clip_y0, int clip_x1, int clip_y1)
{
    draw_glyph(canvas, x, y, ch, font, invert, clip_x0, clip_y0, clip_x1,
               clip_y1);
    return x + (int)font_width(font);
}

/*
 * Golden oled_show_string(): the x cursor starts at x+2 and each glyph
 * advances by glyph_size/2, which is exactly the font cell width (6 px for
 * ASC2-1206, 8 px for ASC2-1608).  A line wraps to x=0 when the cursor
 * exceeds 128 - width and to the top when y exceeds 64 - font height.
 * Invert mode pads the remainder of the line with inverted spaces, using
 * the same strict < 128 - width boundary as the golden fill loop.
 */
int rm_canvas_text(rm_canvas_t *canvas, int x, int y, const char *text,
                   rm_ui_font_t font, int invert)
{
    int width = (int)font_width(font);
    int height = font_height(font);
    int cursor;

    if (canvas == NULL || text == NULL) {
        return x;
    }
    cursor = x + 2;
    while (*text != '\0') {
        uint8_t ch = (uint8_t)*text;

        if (ch < 0x20u || ch > 0x7eu) {
            break;
        }
        if (cursor > RM_UI_WIDTH - width) {
            y += height;
            cursor = 0;
        }
        if (y > RM_UI_HEIGHT - height) {
            y = 0;
            cursor = 0;
        }
        (void)rm_canvas_char(canvas, cursor, y, ch, font, invert);
        cursor += width;
        text++;
    }
    if (invert) {
        while (cursor < RM_UI_WIDTH - width) {
            (void)rm_canvas_char(canvas, cursor, y, (uint8_t)' ', font, 1);
            cursor += width;
        }
    }
    return cursor;
}

int rm_canvas_text_box(rm_canvas_t *canvas, int x, int y, const char *text,
                       rm_ui_font_t font, int invert, int clip_x0,
                       int clip_y0, int clip_x1, int clip_y1)
{
    int width = (int)font_width(font);
    int cursor = x;

    if (canvas == NULL || text == NULL) {
        return x;
    }
    while (*text != '\0') {
        uint8_t ch = (uint8_t)*text;

        if (ch < 0x20u || ch > 0x7eu) {
            break;
        }
        (void)rm_canvas_char_box(canvas, cursor, y, ch, font, invert,
                                 clip_x0, clip_y0, clip_x1, clip_y1);
        cursor += width;
        text++;
    }
    return cursor;
}

/* ------------------------------------------------------------------ */
/* GB2312 12x12 Chinese font                                           */
/* ------------------------------------------------------------------ */

static const uint8_t *gb_glyph(uint8_t lead, uint8_t trail)
{
    unsigned lead_row;
    unsigned trail_idx;
    size_t offset;

    if (lead < 0xb0u || lead > 0xf7u || trail < 0xa1u || trail > 0xfeu) {
        return NULL;
    }
    lead_row = (unsigned)((lead + 0x50u) & 0xffu);
    trail_idx = (unsigned)(trail - 0xa1u);
    offset = ((size_t)lead_row * RM_CN_LEAD_ROWS + trail_idx) *
             RM_CN_GLYPH_SIZE;
    if (offset + RM_CN_GLYPH_SIZE > RM_CN_FONT_SIZE) {
        return NULL;
    }
    return &rm_font_cn1212[offset];
}

static void draw_gb_glyph(rm_canvas_t *canvas, int x, int y, uint8_t lead,
                          uint8_t trail, int invert, int clip_x0,
                          int clip_y0, int clip_x1, int clip_y1)
{
    const uint8_t *glyph = gb_glyph(lead, trail);
    unsigned col;
    unsigned page;
    unsigned bit;

    if (canvas == NULL || glyph == NULL) {
        return;
    }
    for (col = 0u; col < 12u; col++) {
        for (page = 0u; page < 2u; page++) {
            uint8_t bits = glyph[col * 2u + page];

            for (bit = 0u; bit < 8u; bit++) {
                int px = x + (int)col;
                int py = y + (int)(page * 8u + bit);
                int on;

                if (page == 1u && bit >= 4u) {
                    break;
                }
                if (px < clip_x0 || px > clip_x1 || py < clip_y0 ||
                    py > clip_y1) {
                    continue;
                }
                on = (bits & (0x80u >> bit)) ? !invert : invert;
                rm_canvas_pixel(canvas, px, py, on);
            }
        }
    }
}

int rm_canvas_gb_char(rm_canvas_t *canvas, int x, int y, uint8_t lead,
                      uint8_t trail, int invert)
{
    draw_gb_glyph(canvas, x, y, lead, trail, invert, 0, 0, RM_UI_WIDTH - 1,
                  RM_UI_HEIGHT - 1);
    return x + 12;
}

int rm_canvas_gb_char_box(rm_canvas_t *canvas, int x, int y, uint8_t lead,
                          uint8_t trail, int invert, int clip_x0,
                          int clip_y0, int clip_x1, int clip_y1)
{
    draw_gb_glyph(canvas, x, y, lead, trail, invert, clip_x0, clip_y0,
                  clip_x1, clip_y1);
    return x + 12;
}

/*
 * A GB2312 string mixes single-byte ASCII (6 pixels wide) and double-byte
 * characters (12 pixels wide).  Bytes >= 0x80 consume a second byte.
 */
int rm_canvas_gb_text(rm_canvas_t *canvas, int x, int y, const char *text,
                      int invert)
{
    return rm_canvas_gb_text_box(canvas, x, y, text, invert, 0, 0,
                                 RM_UI_WIDTH - 1, RM_UI_HEIGHT - 1);
}

static int draw_gb_text(rm_canvas_t *canvas, int x, int y, const char *text,
                        int invert, int clip_x0, int clip_y0, int clip_x1,
                        int clip_y1, int whole_glyphs)
{
    int cursor = x;

    if (canvas == NULL || text == NULL) {
        return x;
    }
    while (*text != '\0') {
        uint8_t ch = (uint8_t)*text;
        int width = ch < 0x80u ? 6 : 12;

        if (whole_glyphs && cursor > clip_x1 + 1 - width) {
            break;
        }
        if (ch < 0x80u) {
            if (ch < 0x20u || ch > 0x7eu) {
                break;
            }
            (void)rm_canvas_char_box(canvas, cursor, y, ch, RM_UI_FONT_6X12,
                                     invert, clip_x0, clip_y0, clip_x1,
                                     clip_y1);
            text++;
        } else {
            uint8_t trail = (uint8_t)text[1];

            if (trail == 0u) {
                break;
            }
            (void)rm_canvas_gb_char_box(canvas, cursor, y, ch, trail, invert,
                                        clip_x0, clip_y0, clip_x1, clip_y1);
            text += 2;
        }
        cursor += width;
    }
    return cursor;
}

int rm_canvas_gb_text_box(rm_canvas_t *canvas, int x, int y,
                          const char *text, int invert, int clip_x0,
                          int clip_y0, int clip_x1, int clip_y1)
{
    return draw_gb_text(canvas, x, y, text, invert, clip_x0, clip_y0,
                        clip_x1, clip_y1, 0);
}

int rm_canvas_gb_line(rm_canvas_t *canvas, int x, int y, const char *text,
                      int invert, int max_x)
{
    if (max_x >= RM_UI_WIDTH) {
        max_x = RM_UI_WIDTH - 1;
    }
    if (x < 0 || x > max_x || y < 0 || y > RM_UI_HEIGHT - 12) {
        return x;
    }
    return draw_gb_text(canvas, x, y, text, invert, x, y, max_x, y + 11, 1);
}

/* ------------------------------------------------------------------ */
/* Pictures and buffered text                                          */
/* ------------------------------------------------------------------ */

int rm_canvas_bitmap(rm_canvas_t *canvas, int x, int y,
                     const rm_ui_bitmap_t *bitmap, int invert)
{
    unsigned bytes_per_col;
    unsigned col;
    unsigned page;

    if (canvas == NULL || bitmap == NULL || bitmap->data == NULL) {
        return 0;
    }
    bytes_per_col = ((unsigned)bitmap->height + 7u) / 8u;
    for (col = 0u; col < bitmap->width; col++) {
        for (page = 0u; page < bytes_per_col; page++) {
            uint8_t bits = bitmap->data[col * bytes_per_col + page];
            unsigned bit;

            for (bit = 0u; bit < 8u; bit++) {
                int py = y + (int)(page * 8u + bit);
                int on;

                if (page * 8u + bit >= bitmap->height) {
                    break;
                }
                on = (bits & 0x80u) ? !invert : invert;
                rm_canvas_pixel(canvas, x + (int)col, py, on);
                bits = (uint8_t)(bits << 1);
            }
        }
    }
    return 0;
}

int rm_canvas_printf(rm_canvas_t *canvas, int x, int page_y, int invert,
                     const char *fmt, ...)
{
    char buf[256];
    va_list args;

    if (canvas == NULL || fmt == NULL) {
        return x;
    }
    va_start(args, fmt);
    (void)vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    return rm_canvas_gb_text(canvas, x, page_y, buf, invert);
}

/*
 * Golden buffer_TextPrintf(): 12-pixel text centred on the 128-pixel
 * line whose y origin is rounded down to the nearest 12-pixel row; text
 * is drawn into the low layer and flushed immediately by the caller.
 */
int rm_canvas_printf_centered(rm_canvas_t *canvas, int page_y, int invert,
                              const char *fmt, ...)
{
    char buf[256];
    va_list args;
    size_t length;
    int width = 0;
    size_t i;
    int x;

    if (canvas == NULL || fmt == NULL) {
        return 0;
    }
    va_start(args, fmt);
    (void)vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    length = strlen(buf);
    for (i = 0u; i < length; i++) {
        uint8_t ch = (uint8_t)buf[i];

        if (ch >= 0x80u) {
            width += 12;
            i++;
        } else {
            width += 6;
        }
    }
    if (page_y < 0x0c) {
        page_y = 0;
    } else if (page_y < 0x18) {
        page_y = 0x0d;
    } else if (page_y < 0x24) {
        page_y = 0x1a;
    } else if (page_y < 0x30) {
        page_y = 0x27;
    } else {
        page_y = 0x34;
    }
    x = (RM_UI_WIDTH - width) / 2;
    if (x < 0) {
        x = 0;
    }
    (void)rm_canvas_gb_text_box(canvas, x, page_y, buf, invert, 0, 0,
                                RM_UI_WIDTH - 1, RM_UI_HEIGHT - 1);
    return x;
}

/* ------------------------------------------------------------------ */
/* Flush                                                               */
/* ------------------------------------------------------------------ */

void rm_canvas_invalidate(rm_canvas_t *canvas)
{
    if (canvas != NULL) {
        canvas->dirty = 1;
    }
}

int rm_canvas_flush(rm_canvas_t *canvas)
{
    if (canvas == NULL || !canvas->dirty || canvas->refresh_stopped) {
        return 0;
    }
    if (canvas->oled != NULL) {
        if (canvas->hal->ops->oled_write_frame(canvas->oled, canvas->fb) !=
            RM_OK) {
            return 0;
        }
    }
    canvas->dirty = 0;
    return 1;
}

const uint8_t *rm_canvas_data(const rm_canvas_t *canvas)
{
    return canvas == NULL ? NULL : canvas->fb;
}

void rm_canvas_set_refresh_stopped(rm_canvas_t *canvas, int stopped)
{
    if (canvas != NULL) {
        canvas->refresh_stopped = stopped != 0;
    }
}

int rm_canvas_refresh_stopped(const rm_canvas_t *canvas)
{
    return canvas == NULL ? 0 : canvas->refresh_stopped;
}

/* ------------------------------------------------------------------ */
/* scroll_text                                                         */
/* ------------------------------------------------------------------ */

static int scroll_text_width(const char *text)
{
    int width = 0;

    while (*text != '\0') {
        uint8_t ch = (uint8_t)*text;

        if (ch < 0x80u) {
            if (ch < 0x20u || ch > 0x7eu) {
                break;
            }
            width += 6;
            text++;
        } else if (text[1] != '\0') {
            width += 12;
            text += 2;
        } else {
            break;
        }
    }
    return width;
}

static void scroll_text_draw(rm_scroll_text_t *state, rm_canvas_t *canvas)
{
    int text_width;
    int offset;
    int x0;
    int x1;

    if (state == NULL || canvas == NULL || !state->active) {
        return;
    }
    x0 = state->x;
    x1 = state->x + state->width - 1;
    if (x1 >= RM_UI_WIDTH) {
        x1 = RM_UI_WIDTH - 1;
    }
    rm_canvas_fill_rect(canvas, x0, state->y, x1, state->y + 11, 0);
    text_width = scroll_text_width(state->text);
    if (text_width <= state->width) {
        if (state->align_mode == 2u) {
            offset = (state->width - text_width) / 2;
        } else if (state->align_mode == 1u) {
            offset = state->width - text_width;
        } else {
            offset = 0;
        }
        (void)rm_canvas_gb_text_box(canvas, x0 + offset, state->y,
                                    state->text, 0, x0, state->y, x1,
                                    state->y + 11);
        return;
    }
    offset = (int)(state->counter % (unsigned)(text_width + 6));
    (void)rm_canvas_gb_text_box(canvas, x0 - offset, state->y, state->text,
                                0, x0, state->y, x1, state->y + 11);
    (void)rm_canvas_gb_text_box(canvas, x0 - offset + text_width + 6,
                                state->y, state->text, 0, x0, state->y, x1,
                                state->y + 11);
}

void rm_scroll_text_clear(rm_scroll_text_t *state)
{
    if (state != NULL) {
        memset(state, 0, sizeof(*state));
    }
}

void rm_scroll_text_set(rm_scroll_text_t *state, rm_canvas_t *canvas,
                        int x, int y, int width, int align_mode,
                        int step_ms, const char *fmt, ...)
{
    va_list args;

    if (state == NULL || fmt == NULL) {
        return;
    }
    va_start(args, fmt);
    (void)vsnprintf(state->text, sizeof(state->text), fmt, args);
    va_end(args);
    state->x = (uint8_t)x;
    state->y = (uint8_t)y;
    state->width = (uint8_t)width;
    state->align_mode = (uint8_t)(align_mode & 0xff);
    state->step_ms = (uint16_t)(step_ms > 0 ? step_ms : 100);
    state->active = 1u;
    state->counter = 0u;
    state->last_ms = 0u;
    scroll_text_draw(state, canvas);
}

void rm_scroll_text_change(rm_scroll_text_t *state, const char *fmt, ...)
{
    char buf[sizeof(state->text)];
    va_list args;

    if (state == NULL || fmt == NULL) {
        return;
    }
    va_start(args, fmt);
    (void)vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (strcmp(buf, state->text) != 0) {
        (void)snprintf(state->text, sizeof(state->text), "%s", buf);
        state->counter = 0u;
        state->last_ms = 0u;
        state->active = 1u;
    }
}

int rm_scroll_text_refresh(rm_scroll_text_t *state, rm_canvas_t *canvas,
                           uint64_t now_ms)
{
    int text_width;

    if (state == NULL || canvas == NULL || !state->active) {
        return 0;
    }
    text_width = scroll_text_width(state->text);
    if (text_width <= state->width) {
        scroll_text_draw(state, canvas);
        return 1;
    }
    if (now_ms < state->last_ms ||
        now_ms - state->last_ms < (uint64_t)state->step_ms) {
        scroll_text_draw(state, canvas);
        return 0;
    }
    state->last_ms = now_ms;
    state->counter = (uint16_t)((state->counter + 1u) %
                                (unsigned)(text_width + 6));
    scroll_text_draw(state, canvas);
    return 1;
}
