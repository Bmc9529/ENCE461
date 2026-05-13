/** @file   buzzer.h
    @brief  Simple piezo buzzer driver using PWM on PWM_H_0 (PA0)
*/
#ifndef BUZZER_H
#define BUZZER_H

void buzzer_init(void);
void buzzer_on(void);
void buzzer_off(void);

#endif