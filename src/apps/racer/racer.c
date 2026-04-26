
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

#define PACER_RATE 1000
#define LED_FLASH_RATE 1

// If you are using PWM to drive a motor you will need
// to choose a lower frequency!
#define PWM_FREQ_HZ 10e3  //50khz max?


static const pwm_cfg_t pwm_left_forward_cfg = {
    .pio = MOTOR_LEFT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 80),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW // Not for low pwm or 0 duty, purely for when you pwm_channel_stop 
};

static const pwm_cfg_t pwm_left_reverse_cfg = {
    .pio = MOTOR_LEFT_R_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 20),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW // Not for low pwm or 0 duty, purely for when you pwm_channel_stop 
};

static const pwm_cfg_t pwm_right_cfg = {
    .pio = MOTOR_RIGHT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 50),
    .align = PWM_ALIGN_LEFT,
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW
};

static pwm_t pwm_left, pwm_right;

static pwm_t left_motor_pwm_select (pwm_t pwm_left, bool reverse);

static void prompt_command (void) {
    printf ("Enter SDXXX eg LF82> ");
    fflush (stdout);
}

static void process_command (void) {
    char buffer[10];
    char side, dir, extra;
    unsigned duty;

    if (! fgets (buffer, sizeof(buffer), stdin)) {
        prompt_command ();
        return;
    }

    /* Accept compact format only: SDDDD (e.g. LF100, RR18). */
    if (sscanf (buffer, " %c%c%u %c", &side, &dir, &duty, &extra) != 3) {
        printf ("Invalid input, use compact format SDDDD (e.g. LF100, RR18)\n");
        prompt_command ();
        return;
    }

    side = toupper ((unsigned char) side);
    dir = toupper ((unsigned char) dir);

    if (duty > 100) { // Since duty is usigned it cant be < 0, so only check upper bound
        printf ("Duty cycle must be between 0 and 100\n");
        prompt_command ();
        return;
    }

    switch (side) {
    case 'L':
        switch (dir) {
        case 'F':
            // Left motor forward: select forward output and apply duty to left PWM.
            break;
        case 'R':
            // Left motor reverse: select reverse output and apply duty to left PWM.
            break;
        default:
            printf ("Invalid direction '%c' for side '%c'\n", dir, side);
            break;
        }
        break;

    case 'R':
        switch (dir) {
        case 'F':
            // Right motor forward: drive right forward output and apply duty to right PWM.
            break;
        case 'R':
            // Right motor reverse: drive right reverse output and apply duty to right PWM.
            break;
        default:
            printf ("Invalid direction '%c' for side '%c'\n", dir, side);
            break;
        }
        break;

    default:
        printf ("Invalid side '%c' (use L or R)\n", side);
        break;
    }

    prompt_command ();
}

static pwm_t left_motor_pwm_select (pwm_t pwm_left, bool reverse) {
    const pwm_cfg_t *cfg;

    /* Stop PWM first so old pin goes to stop_state before rebind.  */
    pwm_stop (pwm_left);

    if (reverse)
    {
        pio_config_set (MOTOR_LEFT_F_PWM_PIO, PIO_OUTPUT_LOW);
        cfg = &pwm_left_reverse_cfg;
    }
    else
    {
        pio_config_set (MOTOR_LEFT_R_PWM_PIO, PIO_OUTPUT_LOW);
        cfg = &pwm_left_forward_cfg;
    }

    pwm_left = pwm_init (cfg);
    if (! pwm_left)
        panic (LED_ERROR_PIO, 10 + reverse);

    pwm_start (pwm_left);

    return pwm_left;
}


int main (void) {
    // bool reverse = false;

    // int flash_ticks = 0;
    // int i;

    // pio_config_set (LED_STATUS_PIO, PIO_OUTPUT_LOW);
    // pio_output_set (LED_STATUS_PIO, LED_ACTIVE);

    // pio_config_set (LED_ERROR_PIO, PIO_OUTPUT_LOW);
    // pio_output_set (LED_ERROR_PIO, ! LED_ACTIVE);

    // pwm_left = pwm_init (&pwm_left_forward_cfg);
    // if (! pwm_left)
    //     panic (LED_ERROR_PIO, 1);

    // pwm_right = pwm_init (&pwm_right_cfg);
    // if (! pwm_right)
    //     panic (LED_ERROR_PIO, 2);

    // pwm_channels_start (pwm_channel_mask (pwm_left) | pwm_channel_mask (pwm_right)); // You have to use channel mask for one channel

    // // Redirect stdio to USB serial
    // usb_serial_stdio_init ();

    // prompt_command ();

    // pacer_init (PACER_RATE);
    led_init();

    while (1) {
        set_green_led(true);
        delay_ms(1000);
        set_green_led(false);
        delay_ms(3000);
        // pacer_wait ();

        // flash_ticks++;
        // if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2)) {
        //     flash_ticks = 0;

        //     pio_output_toggle (LED_STATUS_PIO);

        //     process_command ();
        // }
    }
}
