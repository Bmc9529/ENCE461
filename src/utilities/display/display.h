/** @file   display.h
    @author Ben McKeown
    @date   5/5/2026
    @brief  Functions for displaying information on the OLED screen.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "display_bitmaps.h"

#define DISPLAY_WIDTH 128U
#define DISPLAY_HEIGHT 64U
#define DISPLAY_BUFFER_SIZE (DISPLAY_WIDTH * (DISPLAY_HEIGHT / 8U))

typedef enum
{
    UD_DISPLAY_BLACK = 0,
    UD_DISPLAY_WHITE = 1
} ud_display_color_t;

void ud_display_init(void);
void ud_display_update(void);

void ud_display_fill_color(ud_display_color_t color);
void ud_display_draw_pixel(uint8_t x, uint8_t y, ud_display_color_t color);
void ud_display_draw_bitmap(uint8_t x, uint8_t y, const uint8_t *bitmap,
                            uint8_t w, uint8_t h, ud_display_color_t color);


void ud_display_garfield(void);
void ud_rotate_fish(void);
void ud_step_fish_frame(void);

void ud_profile_display(void);

#endif /* DISPLAY_H  */
