/* File:   pwm_test2.c
   Author: M. P. Hayes, UCECE
   Date:   15 April 2013
   Descr:  This example starts two channels simultaneously; one inverted
           with respect to the other.
*/
#include "pwm.h"
#include "pio.h"
#include "delay.h"
#include "panic.h"

// If you are using PWM to drive a motor you will need
// to choose a lower frequency!
//50khz max?
#define PWM_FREQ_HZ 10e3 

static const pwm_cfg_t pwm_left_forward_cfg =
{
    .pio = MOTOR_LEFT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 80),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW // Not for low pwm or 0 duty, purely for when you pwm_channel_stop 
};


static const pwm_cfg_t pwm_left_reverse_cfg =
{
    .pio = MOTOR_LEFT_R_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 20),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW // Not for low pwm or 0 duty, purely for when you pwm_channel_stop 
};

// static const pwm_cfg_t pwm_right_cfg =
// {
//     .pio = MOTOR_RIGHT_F_PWM_PIO,
//     .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
//     .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 50),
//     .align = PWM_ALIGN_LEFT,
//     .polarity = PWM_POLARITY_HIGH,
//     .stop_state = PIO_OUTPUT_LOW
// };


static pwm_t
left_motor_pwm_select (pwm_t pwm_left, bool reverse)
{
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

int
main (void)
{
    pwm_t pwm_left;
    // pwm_t pwm_right;
    bool reverse = false;


    pio_config_set (LED_STATUS_PIO, PIO_OUTPUT_HIGH);
    pio_config_set (LED_ERROR_PIO, PIO_OUTPUT_HIGH);

    pwm_left = pwm_init (&pwm_left_forward_cfg);
    if (! pwm_left)
        panic (LED_ERROR_PIO, 1);

    // pwm_right = pwm_init (&pwm_right_cfg);
    // if (! pwm_right)
    //     panic (LED_ERROR_PIO, 2);

    // pwm_channels_start (pwm_channel_mask (pwm_left) | pwm_channel_mask (pwm_right)); // You have to use channel mask for one channel
    pwm_channels_start (pwm_channel_mask (pwm_left));

    while (1)
    {
        delay_ms (4000);
        pio_output_toggle (LED_STATUS_PIO);
        reverse = !reverse;
        pwm_left = left_motor_pwm_select (pwm_left, reverse);

    }

    return 0;
}
