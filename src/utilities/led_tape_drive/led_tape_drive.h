/** @file   led_tape_drive.h
    @brief  Simple LED tape driver.
*/

#ifndef LED_TAPE_DRIVE_H
#define LED_TAPE_DRIVE_H

#include <stdint.h>

#define LEDTAPE_NUM_LEDS 22

/* Call once before using any other function */
void ledtape_init (void);

/* Set all LEDs to a solid colour. Call ledtape_update() to push to tape. */
void ledtape_solid (uint8_t r, uint8_t g, uint8_t b);

/* Write the current buffer to the tape */
void ledtape_update (void);

/* Scroll two dots around the tape — call once per LED tick */
void ledtape_scroll (void);

void ledtape_get_colour (uint8_t *r, uint8_t *g, uint8_t *b);

#endif /* LED_TAPE_DRIVE_H */