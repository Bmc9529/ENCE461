
#include "target.h"
#include <stdio.h>
#include "usb_serial.h"
#include "pio.h"
#include "sys.h"
#include "pacer.h"
#include "delay.h"

#include "pwm.h"
#include "panic.h"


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

static const pwm_cfg_t pwm_right = {
    .pio = MOTOR_RIGHT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 50),
    .align = PWM_ALIGN_LEFT,
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW
};

static void prompt_command (void) {
    printf ("Enter SDXXX eg LF82> ");
    fflush (stdout);
}

static void process_command (void) {
    
    char buffer[10];

    if (fgets(buffer, sizeof(buffer), stdin)) {
        char side, dir;
        unsigned duty;
        // sscanf returns the number of input items successfully matched
        if (sscanf(buf, "%d %c %d",&op1, &operator, &op2) == 3) {

            switch (side) {
                case 'L' || 'l':
                    switch (dir) {
                        case 'F' || 'f':
                            // Set left motor forward with duty
                            if (duty > 100) {
                                printf("Duty cycle must be between 0 and 100\n");
                            } else {
                                pwm_left = left_motor_pwm_select(pwm_left, false);
                                pwm_duty_ppt_set(pwm_left, duty * 10); // Convert percentage to parts per thousand
                            }
                            break;
                        case 'R' || 'r':
                            // Set left motor reverse with duty
                            break;
                        default:
                            printf("Invalid direction: %c\n", dir);
                    }
                    break;
                case 'R' || 'r':
                    // Set right motor
                    break;
                default:
                    printf("Invalid side: %c\n", side);
            }
        } else {
            printf("Invalid input, expect three variables\n");
        }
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
    pwm_t pwm_left;
    pwm_t pwm_right;
    bool reverse = false;

    int flash_ticks = 0;
    int i;

    pio_config_set (LED_STATUS_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_STATUS_PIO, LED_ACTIVE);

    pio_config_set (LED_ERROR_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_ERROR_PIO, ! LED_ACTIVE);

    pwm_left = pwm_init (&pwm_left_forward_cfg);
    if (! pwm_left)
        panic (LED_ERROR_PIO, 1);

    pwm_right = pwm_init (&pwm_right);
    if (! pwm_right)
        panic (LED_ERROR_PIO, 2);

    pwm_channels_start (pwm_channel_mask (pwm_left) | pwm_channel_mask (pwm_right)); // You have to use channel mask for one channel

    // Redirect stdio to USB serial
    usb_serial_stdio_init ();

    prompt_command ();

    pacer_init (PACER_RATE);

    while (1) {
        pacer_wait ();

        flash_ticks++;
        if (flash_ticks >= PACER_RATE / (LED_FLASH_RATE * 2)) {
            flash_ticks = 0;

            pio_output_toggle (LED_STATUS_PIO);

            process_command ();
        }
    }
}
