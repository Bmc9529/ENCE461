#include "pio.h"
#include "delay.h"
#include "panic.h"

#include <stdio.h>
#include "usb_serial.h"



void
panic (pio_t led_error_pio, unsigned int error_code)
{
    unsigned int i;

#ifdef LED_ACTIVE
    pio_output_set (led_error_pio, LED_ACTIVE);
#else
    pio_config_set (led_error_pio, PIO_OUTPUT_LOW);
#endif

    while (1)
    {
        for (i = 0; i < error_code; i++)
        {
            pio_output_toggle (led_error_pio);
            delay_ms (200);
            pio_output_toggle (led_error_pio);
            delay_ms (200);
        }
        delay_ms (1000);
    }
}

/* Never call this function unless usb_serial_stdio_init() has been called in main*/
/* message must be null terminated */
void panic_message (const char *message, panic_level_t level) {
    switch (level) {
    case PANIC_LEVEL_ERROR:
        while (1) {
            printf ("ERROR: %s\n", message);
            delay_ms(1000);
        }
        break;
    case PANIC_LEVEL_WARNING:
        for (int i = 0; i < 10; i++) {
            delay_ms(500);
            printf ("WARNING: %s\n", message);
        }
        break;
    case PANIC_LEVEL_INFO:
        printf ("INFO: %s\n", message);
        break;
    default:
        break;
    }
}

