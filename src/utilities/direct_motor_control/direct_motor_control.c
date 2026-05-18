/** @file   direct_motor_control.c
    @author Ben McKeown
    @date   5/5/2026
    @brief  Functions for direct motor control from usb input.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. udmc for utilities direct motor control) followed by the function name. 
*/

#include "direct_motor_control.h"
#include <stdio.h>
#include <ctype.h>
#include "usb_serial.h"
#include "motor_layer.h"

void udmc_prompt_command (void) {
    printf ("\r\nEnter SDXXX eg LF82> ");
    // uses fflush as there is no newline at the end of the prompt, so forces transmission.
    fflush (stdout);
}

void udmc_process_command (void) {
    char buffer[10];
    char side, dir, extra;
    unsigned duty;

    if (! fgets (buffer, sizeof(buffer), stdin)) {
        return;
    }

    /* Accept compact format only: SDDDD (e.g. LF100, RR18). */
    if (sscanf (buffer, " %c%c%u %c", &side, &dir, &duty, &extra) != 3) {
        printf ("Invalid input, use compact format SDDDD (e.g. LF100, RR18)\r\n");
        udmc_prompt_command ();
        return;
    }

    side = toupper ((unsigned char) side);
    dir = toupper ((unsigned char) dir);

    if (duty > 100) { // Since duty is usigned it cant be < 0, so only check upper bound
        printf ("Duty cycle must be between 0 and 100\r\n");
        udmc_prompt_command ();
        return;
    }

    switch (side) {
    case 'L':
        switch (dir) {
        case 'F':
            uml_set_motor_target(true, duty); // Left motor forward: select forward output and apply duty to left PWM.
            break;
        case 'R':
            uml_set_motor_target(true, -duty);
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
            uml_set_motor_target(false, duty);
            // Right motor forward: drive right forward output and apply duty to right PWM.
            break;
        case 'R':
            uml_set_motor_target(false, -duty);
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

    udmc_prompt_command ();
}
