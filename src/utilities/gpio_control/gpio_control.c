#include <pio.h>
#include "target.h"
#include "gpio_control.h"

/* Configures LED pios to outputs and turns LEDs off*/
void ugc_led_init(void) {
    pio_config_set(LED_STATUS_PIO, PIO_OUTPUT_HIGH);
    pio_config_set(LED_ERROR_PIO, PIO_OUTPUT_HIGH);
}

void ugc_set_green_led(bool on) {
    // for output_low being on
    pio_config_set(LED_STATUS_PIO, on ? PIO_OUTPUT_LOW : PIO_OUTPUT_HIGH); 
}

void ugc_toggle_green_led(void) {
    pio_output_toggle(LED_STATUS_PIO);
}

void ugc_set_red_led(bool on) {
    // for output_low being on
    pio_config_set(LED_ERROR_PIO, on ? PIO_OUTPUT_LOW : PIO_OUTPUT_HIGH); 
}

void ugc_toggle_red_led(void) {
    pio_output_toggle(LED_ERROR_PIO);
}