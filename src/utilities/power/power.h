/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic gpio control, such as LED control and buttons.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef POWER_H
#define POWER_H

#include <stdbool.h> 

typedef enum {
    LOW_POWER_MODE_OFF = 0,
    LOW_POWER_MODE_ON
} low_power_mode_t;

void up_battery_detect_init(void);

low_power_mode_t up_battery_detect_task(void);

void up_set_high_draw(bool on);

void up_low_power_mode(bool on);



#endif /* POWER_H  */
