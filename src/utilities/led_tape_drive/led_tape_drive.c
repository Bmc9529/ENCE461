/** @file   led_tape_drive.c
    @brief  Simple LED tape driver.
*/

#include "led_tape_drive.h"
#include "ledtape.h"
#include "ledbuffer.h"
#include "target.h"

static uint8_t led_buf[LEDTAPE_NUM_LEDS * 3];
static ledbuffer_t *scroll_buf;


void ledtape_init (void)
{
    int i;

    mcu_jtag_disable ();

    for (i = 0; i < LEDTAPE_NUM_LEDS * 3; i++)
        led_buf[i] = 0;

    scroll_buf = ledbuffer_init (RGB_DATA, LEDTAPE_NUM_LEDS);
    ledbuffer_clear (scroll_buf);
    ledbuffer_set (scroll_buf, 0,                  255, 0, 0);
    ledbuffer_set (scroll_buf, LEDTAPE_NUM_LEDS / 2, 255, 0, 0);
}

void ledtape_solid (uint8_t r, uint8_t g, uint8_t b)
{
    int i;

    for (i = 0; i < LEDTAPE_NUM_LEDS; i++)
    {
        led_buf[i * 3]     = g;
        led_buf[i * 3 + 1] = r;
        led_buf[i * 3 + 2] = b;
    }
}

void ledtape_update (void)
{
    ledtape_write (RGB_DATA, led_buf, LEDTAPE_NUM_LEDS * 3);
}

void ledtape_scroll (void)
{
    ledbuffer_write (scroll_buf);
    ledbuffer_advance (scroll_buf, 1);
}

void ledtape_get_colour (uint8_t *r, uint8_t *g, uint8_t *b)
{
    *g = led_buf[0];
    *r = led_buf[1];
    *b = led_buf[2];
}