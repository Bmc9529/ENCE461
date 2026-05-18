/** @file   buzzer.c
    @brief  Simple piezo buzzer driver using PWM on PWM_H_0 (PA0)
*/
#include "buzzer.h"
#include "pwm.h"
#include "target.h"
#include <stddef.h>

#define BUZZER_FREQUENCY_HZ     5000    // 2kHz, audible tone for passive buzzer
#define BUZZER_DUTY_PPT         500     // 50% duty cycle (500 parts per thousand)

#define NOTE_C5   524
#define NOTE_AS4  466
#define NOTE_G4   392
#define NOTE_F5   698
#define NOTE_E5   660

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

void buzzer_play_note(uint16_t frequency)
{
    if (frequency == 0)
    {
        pwm_stop(buzzer_pwm);
        return;
    }
    pwm_frequency_set(buzzer_pwm, frequency);
    pwm_duty_ppt_set(buzzer_pwm, BUZZER_DUTY_PPT);
    pwm_stop(buzzer_pwm);
    pwm_start(buzzer_pwm);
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