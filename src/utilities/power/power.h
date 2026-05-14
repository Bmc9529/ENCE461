/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic gpio control, such as LED control and buttons.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef POWER_H
#define POWER_H

void up_battery_detect_init(void);

void up_battery_detect_task(void);

#endif /* POWER_H  */
