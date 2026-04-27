
#include "target.h"
#include <stdio.h>
#include <ctype.h>
#include "usb_serial.h"
#include "pio.h"
#include "sys.h"
#include "pacer.h"
#include "delay.h"

#include "pwm.h"
#include "panic.h"

#include "gpio_control.h"
#include "motor_layer.h"

#define PACER_RATE 1000
#define LED_FLASH_RATE 1

/* Things to asked
- Compilier path .vscode
- Makefiles, how to use them if my utilities is good
- dynamic pwm pin swapping
- Duty cycle not changing with re init
- Ask about fflush
*/


static void prompt_command (void) {
    printf ("\r\nEnter SDXXX eg LF82> ");
    fflush (stdout);
}

static void process_command (void) {
    char buffer[10];
    char side, dir, extra;
    unsigned duty;

    if (! fgets (buffer, sizeof(buffer), stdin)) {
        return;
    }

    /* Accept compact format only: SDDDD (e.g. LF100, RR18). */
    if (sscanf (buffer, " %c%c%u %c", &side, &dir, &duty, &extra) != 3) {
        printf ("Invalid input, use compact format SDDDD (e.g. LF100, RR18)\r\n");
        prompt_command ();
        return;
    }

    side = toupper ((unsigned char) side);
    dir = toupper ((unsigned char) dir);

    if (duty > 100) { // Since duty is usigned it cant be < 0, so only check upper bound
        printf ("Duty cycle must be between 0 and 100\r\n");
        prompt_command ();
        return;
    }

    switch (side) {
    case 'L':
        switch (dir) {
        case 'F':
            uml_set_motor(true, true, duty); // Left motor forward: select forward output and apply duty to left PWM.
            break;
        case 'R':
            uml_set_motor(true, false, duty);
            // Left motor reverse: select reverse output and apply duty to left PWM.
            break;
        default:
            printf ("Invalid direction '%c' for side '%c'\r\n", dir, side);
            break;
        }
        break;

    case 'R':
        switch (dir) {
        case 'F':
            uml_set_motor(false, true, duty);
            // Right motor forward: drive right forward output and apply duty to right PWM.
            break;
        case 'R':
            uml_set_motor(false, false, duty);
            // Right motor reverse: drive right reverse output and apply duty to right PWM.
            break;
        default:
            printf ("Invalid direction '%c' for side '%c'\r\n", dir, side);
            break;
        }
        break;

    default:
        printf ("Invalid side '%c' (use L or R)\r\n", side);
        break;
    }

    prompt_command ();
}


int main (void) {

    int flash_ticks = 0;

    pio_config_set (LED_STATUS_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_STATUS_PIO, LED_ACTIVE);

    pio_config_set (LED_ERROR_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_ERROR_PIO, ! LED_ACTIVE);

    uml_motors_init();
    uml_motors_start();

    // // Redirect stdio to USB serial
    usb_serial_stdio_init ();


    pacer_init (PACER_RATE);
    ugc_led_init();
    prompt_command ();

    while (1) {
        pacer_wait ();

        flash_ticks++;
        if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2)) {
            flash_ticks = 0;

            ugc_toggle_green_led();

            process_command ();
        }
    }
}
