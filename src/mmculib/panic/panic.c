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
    if (level >= PANIC_LEVEL_ERROR) {
        while (1) {
            printf ("ERROR: %s\n", message);
            delay_ms(1000);
        }
    } else {
        printf ("Panic: %s\n", message);
    }
}

