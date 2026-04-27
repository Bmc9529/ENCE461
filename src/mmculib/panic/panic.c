#include "pio.h"
#include "delay.h"
#include "panic.h"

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

void panic_message (const char *message, panic_level_t level) {
    char buffer[153]; // 150 char message + null terminator /r and /n
    if (level < PANIC_LEVEL_ERROR) {
        while (1) {
            //print()
            delay_ms(1000);
        }
    } else {
        // Doesnt have a while here as not severe enough to stop the program, just want to log the error message.
        // print message to error log or similar
    }
}

