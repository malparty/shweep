// SPDX-License-Identifier: GPL-2.0-or-later
// Right-half TFT (135x240): "shweep" on top and Shweep the sheep below.
//
// 100% static: everything is drawn once at boot and pushed to the screen once.
// After that the display code does nothing at all, so the right half spends
// all its time scanning keys (the old animated screen stalled key scanning
// on every redraw and dropped or reordered fast keystrokes).

#include QMK_KEYBOARD_H

#if defined(HLC_TFT_DISPLAY)
#    include "hlc_tft_display/hlc_tft_display.h"
#    include "hlc_tft_display/graphics/fonts/Retron2000-27.qff.h"
#    include "sheep.h"

#    define TITLE_Y 12
#    define SHEEP_BOTTOM_MARGIN 6

#    define HSV_BACKGROUND 160, 150, 120 // dusk blue
#    define HSV_TITLE 0, 0, 255

static bool sheep_color(char c, hsv_t *out) {
    switch (c) {
        case 'W': *out = (hsv_t){0, 0, 255}; return true;
        case 'w': *out = (hsv_t){165, 40, 200}; return true;
        case 'O': *out = (hsv_t){165, 120, 60}; return true;
        case 'K': *out = (hsv_t){0, 0, 22}; return true;
        case 'k': *out = (hsv_t){165, 30, 70}; return true;
        case 'E': *out = (hsv_t){0, 0, 255}; return true;
        case 'e': *out = (hsv_t){165, 30, 215}; return true;
        default: return false; // background
    }
}

static void draw_sheep(int16_t x0, int16_t y0) {
    for (uint8_t y = 0; y < SHEEP_H; y++) {
        const char *row = sheep_rows[y];
        // One rectangle per run of same-colour pixels.
        for (uint8_t x = 0; x < SHEEP_W;) {
            uint8_t end = x;
            while (end < SHEEP_W && row[end] == row[x]) end++;
            hsv_t c;
            if (sheep_color(row[x], &c)) {
                qp_rect(lcd_surface, x0 + x * SHEEP_SCALE, y0 + y * SHEEP_SCALE, x0 + end * SHEEP_SCALE - 1, y0 + (y + 1) * SHEEP_SCALE - 1, c.h, c.s, c.v, true);
            }
            x = end;
        }
    }
}

// Runs once, right after splitkb's module code has initialised the LCD.
bool module_post_init_user(void) {
    qp_rect(lcd_surface, 0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1, HSV_BACKGROUND, true);

    painter_font_handle_t font = qp_load_font_mem(font_Retron2000_27);
    if (font) {
        const char *title = "shweep";
        int16_t     w     = qp_textwidth(font, title);
        qp_drawtext_recolor(lcd_surface, (LCD_WIDTH - w) / 2, TITLE_Y, font, title, HSV_TITLE, HSV_BACKGROUND);
        qp_close_font(font);
    }

    draw_sheep((LCD_WIDTH - SHEEP_W * SHEEP_SCALE) / 2, LCD_HEIGHT - SHEEP_BOTTOM_MARGIN - SHEEP_H * SHEEP_SCALE);

    qp_surface_draw(lcd_surface, lcd, 0, 0, 0);
    qp_flush(lcd);
    return true;
}

// Called every loop by splitkb's module code: skip its layer screen and redraws.
bool display_module_housekeeping_task_user(bool second_display) {
    return false;
}
#endif
