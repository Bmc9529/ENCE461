
#include "target.h"
// #include <stdio.h>
// #include <ctype.h>
#include "usb_serial.h"
// #include "pio.h"
// #include "sys.h"
#include "pacer.h"
#include "delay.h"

// #include "pwm.h"

#include "panic.h"

#include "gpio_control.h"
#include "motor_layer.h"
// #include "hat_interface.h"

#if USB_MOTOR_CONTROL
#include "direct_motor_control.h"
#endif

#define PACER_RATE 1000
#define LED_FLASH_RATE 1


int main (void) {

    int flash_ticks = 0;

    ugc_led_init();
    // Redirect stdio to USB serial, do before other inits so panic works
    usb_serial_stdio_init ();

    uml_motors_init();
    uml_motors_start();

    pacer_init (PACER_RATE);
    
#if USB_MOTOR_CONTROL
    udmc_prompt_command ();
#endif

    while (1) {
        pacer_wait ();

        flash_ticks++;
        if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2)) {
            flash_ticks = 0;

            ugc_toggle_green_led();

#if USB_MOTOR_CONTROL
            udmc_process_command ();
#endif
        }
    }
}
