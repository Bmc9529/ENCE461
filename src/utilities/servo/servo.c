/** @file   servo.c
    @brief  Driver for Tower Pro SG90 servo on PWMH1 (PA1)

**/

#include "servo.h"
#include "pwm.h"
#include "target.h"
#include <stddef.h>

#define SERVO_FREQ_HZ       50      /* 50 Hz = 20ms period             */

/* Pulse widths as PPT of 20ms period (parts per thousand)
   1000us / 20000us * 1000 = 50  PPT
   1500us / 20000us * 1000 = 75  PPT
   2000us / 20000us * 1000 = 100 PPT  */
#define SERVO_PPT_MIN   20    // 1000us
#define SERVO_PPT_MAX   160      /* 180 degrees  */
#define SERVO_PPT_MID   75      /* 90 degrees   */

#define SERVO_ANGLE_MAX     180

static pwm_t servo_pwm;


void servo_init(void)
{
    pwm_cfg_t servo_cfg = {
        .pio        = PWM_H_1,
        .frequency  = SERVO_FREQ_HZ,
        .duty       = 0,
        .align      = PWM_ALIGN_LEFT,
        .polarity   = PWM_POLARITY_HIGH,
        .stop_state = PIO_OUTPUT_LOW
    };

    servo_pwm = pwm_init(&servo_cfg);
    pwm_start(servo_pwm);   // start first
    servo_centre();         // then set duty
}


void servo_angle_set(int angle_deg)
{
    if (angle_deg < 0)
        angle_deg = 0;
    if (angle_deg > SERVO_ANGLE_MAX)
        angle_deg = SERVO_ANGLE_MAX;

    /* Linear map: 0 deg -> 50 PPT, 180 deg -> 100 PPT */
    uint16_t ppt = SERVO_PPT_MIN
                   + ((unsigned int)angle_deg
                      * (SERVO_PPT_MAX - SERVO_PPT_MIN))
                   / SERVO_ANGLE_MAX;

    pwm_duty_ppt_set(servo_pwm, ppt);
}


void servo_pulse_set(unsigned int pulse_us)
{
    if (pulse_us < 1000)
        pulse_us = 1000;
    if (pulse_us > 2000)
        pulse_us = 2000;

    /* Convert pulse_us to PPT: pulse_us / 20000 * 1000 = pulse_us / 20 */
    uint16_t ppt = pulse_us / 20;
    pwm_duty_ppt_set(servo_pwm, ppt);
}


void servo_centre(void)
{
    pwm_duty_ppt_set(servo_pwm, SERVO_PPT_MID);
}


void servo_off(void)
{
    pwm_stop(servo_pwm);
}