
#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

void buzzer_init(void);

void buzzer_play_note(uint16_t frequency);

void buzzer_on(void);
void buzzer_off(void);


#endif