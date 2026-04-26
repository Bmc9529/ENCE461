#include <pio.h>
#include "target.h"
#include "gpio_control.h"

void led_init(void)
{
    pio_config_set(LED_STATUS_PIO, PIO_OUTPUT_LOW);
    pio_config_set(LED_ERROR_PIO, PIO_OUTPUT_LOW);
}

void set_green_led(bool on)
{
    // for output_low being on
    pio_config_set(LED_STATUS_PIO, on ? PIO_OUTPUT_LOW : PIO_OUTPUT_HIGH); 
}