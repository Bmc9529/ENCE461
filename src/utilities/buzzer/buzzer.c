/** @file   buzzer.c
    @brief  Simple piezo buzzer driver using PWM on PWM_H_0 (PA0)
*/
#include "buzzer.h"
#include "pwm.h"
#include "target.h"
#include <stddef.h>

#define BUZZER_FREQUENCY_HZ     5000    // 2kHz, audible tone for passive buzzer
#define BUZZER_DUTY_PPT         500     // 50% duty cycle (500 parts per thousand)


static pwm_t buzzer_pwm;

void buzzer_init(void)
{
    pwm_cfg_t buzzer_cfg = {
        .pio        = PWM_H_0,
        .frequency  = BUZZER_FREQUENCY_HZ,
        .duty       = 0,
        .align      = PWM_ALIGN_LEFT,
        .polarity   = PWM_POLARITY_HIGH,
        .stop_state = PIO_OUTPUT_LOW
    };

    buzzer_pwm = pwm_init(&buzzer_cfg);
}


void buzzer_on(void)
{
    pwm_duty_ppt_set(buzzer_pwm, BUZZER_DUTY_PPT);
    pwm_start(buzzer_pwm);
}

void buzzer_off(void)
{
    
    pwm_stop(buzzer_pwm);
}